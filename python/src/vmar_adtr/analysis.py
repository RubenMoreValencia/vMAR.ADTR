"""Python ownership and contextual trace adapters for native ADTR-F4."""

from __future__ import annotations

import ctypes as C
import math
from dataclasses import dataclass
from typing import Iterable

from ._native import NativeLibrary, _utf8


@dataclass(frozen=True)
class Sample:
    iteration: float
    loss: float
    gradient_norm: float
    eta: float


SCALARS = (
    "transitions", "level4_present", "level4_relation_count", "level5_present",
    "criteria_met", "criteria_score", "relative_loss_reduction",
    "relative_gradient_reduction", "relative_eta_change", "rule_correlation",
    "improvement_fraction", "improved_gradient_decreased_fraction",
    "eta_nonincreasing_fraction", "complete_pattern_fraction", "regression_r2",
    "regression_slope", "regression_intercept",
)
LABELS = (
    "run_id", "variable_id", "dataset_id", "source_engine",
    "stabilization_pattern", "level4_decision", "level5_decision",
    "rule_class", "consistency_class", "dependence_class", "coupling_class",
)


class Analysis:
    """One native report. Use a context manager or close explicitly."""

    def __init__(self, native: NativeLibrary, handle: int):
        self._native = native
        self._handle = handle

    def __enter__(self):
        self._alive()
        return self

    def __exit__(self, *_):
        self.close()

    def _alive(self):
        if not self._handle:
            raise RuntimeError("ADTR report already closed")
        return self._handle

    @property
    def closed(self):
        return not bool(self._handle)

    def close(self):
        if self._handle:
            self._native.check(self._native.lib.vmar_adtr_ffi_release(self._handle))
            self._handle = 0

    def __del__(self):
        if getattr(self, "_handle", 0):
            try:
                self._native.lib.vmar_adtr_ffi_release(self._handle)
            except Exception:
                pass
            self._handle = 0

    def metric(self, key: str) -> float:
        result = C.c_double()
        self._native.check(self._native.lib.vmar_adtr_ffi_metric(
            self._alive(), _utf8(key, "metric key"), C.byref(result)))
        return result.value

    def text(self, key: str) -> str:
        return self._native.copy_text(self._alive(), key)

    def snapshot(self) -> dict:
        """Materialize scalar and classification copies, independent of handle lifetime."""
        values = {key: self.metric(key) for key in SCALARS}
        labels = {key: self.text(key) for key in LABELS}
        pairs = [dict(
            first=self.text(f"pair{i}.first"),
            second=self.text(f"pair{i}.second"),
            coincidences=self.metric(f"pair{i}.coincidences"),
            agreement=self.metric(f"pair{i}.agreement"),
            correlation=self.metric(f"pair{i}.correlation"),
            coordination_class=self.text(f"pair{i}.coordination_class"),
            correlation_class=self.text(f"pair{i}.correlation_class"),
            level4_relation=self.text(f"pair{i}.level4_relation"),
        ) for i in range(3)]
        return {"metrics": values, "labels": labels, "pairs": pairs}


def analyze(samples: Iterable[Sample], *, run_id: str, variable_id: str,
            dataset_id: str, source_engine: str,
            library_path=None, native: NativeLibrary | None = None) -> Analysis:
    """Analyze observational rows using the compiled C23 kernel only."""
    collected = []
    for i, s in enumerate(samples):
        try:
            row = (s.iteration, s.loss, s.gradient_norm, s.eta) if isinstance(s, Sample) else tuple(s)
        except (TypeError, AttributeError) as exc:
            raise ValueError(f"sample {i} must be Sample or 4 numeric values") from exc
        if len(row) != 4:
            raise ValueError(f"sample {i} must have exactly four values")
        if any(not math.isfinite(float(x)) for x in row):
            raise ValueError(f"sample {i} contains a missing/nonfinite numeric value")
        collected.extend(float(x) for x in row)
    if len(collected) < 4 * 4:
        raise ValueError("ADTR requires at least four confirmed states")
    lib = native or NativeLibrary(library_path)
    buffer = (C.c_double * len(collected))(*collected)
    handle = C.c_uint64()
    lib.check(lib.lib.vmar_adtr_ffi_analyze(
        buffer, len(collected) // 4, _utf8(run_id, "run_id"),
        _utf8(variable_id, "variable_id"), _utf8(dataset_id, "dataset_id"),
        _utf8(source_engine, "source_engine"), C.byref(handle)))
    return Analysis(lib, handle.value)


def from_vmar_ml_trace(trace, *, clock: str = "learning_time", library_path=None,
                       native: NativeLibrary | None = None) -> Analysis:
    """Read confirmed M01 StateView records without guessing missing fields.

    The source object must supply `counts()`, `state(i)`, `metadata(key)`,
    and `sealed`. vmar_ml.Trace satisfies this protocol. TD-RMSE is NOT
    silently relabeled as gradient_norm.
    """
    if not trace.sealed:
        raise ValueError("vMAR.ML trajectory must be sealed before ADTR analysis")
    n = trace.counts()[0]
    states = []
    for index in range(n):
        state = trace.state(index)
        for key in ("loss", "gradient_norm", "eta"):
            if getattr(state, key, None) is None:
                raise ValueError(f"M01 state {index}: missing {key}; no imputation permitted")
        if clock == "learning_time":
            if state.learning_time is None:
                raise ValueError(f"M01 state {index}: missing learning_time")
            iteration = state.learning_time
        elif clock == "k":
            iteration = state.k
        else:
            raise ValueError("clock must be 'learning_time' or 'k'")
        states.append(Sample(iteration, state.loss, state.gradient_norm, state.eta))
    context = {key: trace.metadata(key) for key in
               ("run_id", "variable_id", "dataset_id", "source_engine")}
    if any(not value for value in context.values()):
        raise ValueError("M01 trace must contain run/variable/dataset/engine provenance")
    return analyze(states, **context, library_path=library_path, native=native)
