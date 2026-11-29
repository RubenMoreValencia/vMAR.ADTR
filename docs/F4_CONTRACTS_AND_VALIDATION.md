# ADTR-F4 — Stable FFI, Python Consumers, and M01 Trace Interoperability

**Version:** C23 kernel 0.3.0; FFI ABI 1.0; Python package `vmar-adtr` 0.3.0.dev1.
**Status:** researcher-reported Mac AppleClang/CMake CTest 6/6, Make 3/3,
Python 8/8, actual M01 integration and independent original R oracle
`PASS records=104 runs=2`. Twenty SHA-256 entries were recorded at F4 closure.

## Scientific contract

F4 consumes **actual confirmed states** from an external learning engine, not
invented proxy values. Its input is an ordered sequence
`(iteration, loss, gradient_norm, eta)` with run/variable/dataset/engine
provenance. This is the same observational domain validated for ADTR-F3 using
the original ADTR R/09 module. F4 adds a stable foreign-language API and a
verified adapter from `vmar_ml.Trace` M01 `StateView` records to ADTR C23.

**No treatment, optimization, intervention, or scheduling decision** is made
by the ADTR kernel. Level 4/5 remain interpretive classifications.

## Stable native ABI

`include/vmar_adtr/ffi.h` declares ABI 1.0:

| Function | Contract |
|---|---|
| `vmar_adtr_ffi_abi_version` | `0x00010000` |
| `vmar_adtr_ffi_kernel_version` | C kernel 0.3.0 as `(major<<16)|(minor<<8)|patch` |
| `vmar_adtr_ffi_features` | Feature bits: dynamics, provenance, pair metrics |
| `vmar_adtr_ffi_analyze` | Flat 4-column double buffer; creates one independent result |
| `vmar_adtr_ffi_metric` | Keyed numeric getter; NAN possible for unavailable indicators |
| `vmar_adtr_ffi_copy_text` | UTF-8 labels/provenance with size-query then explicit copy |
| `vmar_adtr_ffi_release` | Reclaims result; repeated/invalid tokens return 1001 |
| `vmar_adtr_ffi_status_message` | Copies an English message for an error code |

The handle is a monotone 64-bit token in an atomic-lock-protected registry,
not a pointer or struct exposed to Python. Two calls can be independently
owned, read and released. Inputs are borrowed only during `analyze`; the
report and provenance strings are detached/copied before return. Caller
input buffers may then be reused or freed. No output is modified on error.

Error codes retain the original ADTR status values; 1001 means invalid or
released token; 1002 means insufficient text-buffer capacity. All C FFI
functions return integer status; a successful query of an unavailable
regression may return IEEE NAN rather than asserting an invented result.

No ABI record-size guess is required: only pointer-width/feature/version
handshakes and scalar/text getters cross the language boundary.

## Python API and M01 integration

The pure-Python package under `python/` uses only the standard library, and
loads the separately compiled `.dylib` or `.so` via `VMAR_ADTR_LIBRARY_PATH`.
Public API:

```python
from vmar_adtr import Sample, analyze, from_vmar_ml_trace
with analyze(samples, run_id="...", variable_id="...",
             dataset_id="...", source_engine="...") as result:
    print(result.metric("regression_r2"), result.text("coupling_class"))

with from_vmar_ml_trace(sealed_m01_trace) as result:
    report = result.snapshot()
```

For M01 integration, the adapter uses only the **public** `Trace` methods:
`sealed`, `counts()`, `state(i)`, and `metadata(key)`. Every state must expose
finite actual `loss`, `gradient_norm`, and `eta`; `learning_time` is required
for that clock, or callers may explicitly select `clock="k"`. A missing
state, metric or provenance is rejected. In particular, TD-RMSE from an RL
agent is **not** silently relabeled as a true gradient norm.

The Python wrapper owns only the resulting ADTR token; it never assumes
ownership of the original M01 trace or changes its contents.

## Executed learning study

`examples/python/02_vmar_ml_real_learning.py` executes two deterministic
gradient-descent schedules over four synthetic observations, recording nine
confirmed M01 states and eight attempts per run. `loss` and `grad_norm` are
computed directly from the least-squares objective and its analytic derivative;
the learning rates are the rates used in the actual weight updates.

This is **real algorithmic learning**, on a **synthetic instructional dataset**.
The two runs are contrasts in schedules, not a clinical cohort and not a claim
about one schedule's general superiority.

It exports:

- `evidencia/F4/learning_f4.csv`: 18 original observed M01 states.
- `evidencia/F4/native_f4.csv`: 104 independently read C23 report fields.

`reference/oracle_adtr_f4.R` sources the external original `R/01–09` and
reanalyzes the **actual CSV trajectory** with `analizar_dinamica_acoplamiento_adtr`.
It compares 104 keys, numeric values and classes against the C23 report;
reimplementing the R rules inside Python is expressly excluded.

## Validation gate and publication

1. AppleClang 17: `cmake` build, CTest static/shared (expected 6/6),
   `make check`, `make shared`.
2. Python editable install and tests (expected 8 unittest PASS, including
   an actual vMAR.ML M01 integration; a skipped test is not a full gate).
3. Execute the real M01 learning example; retain CSV outputs and logs.
4. RStudio independent oracle `PASS records=104 runs=2`.
5. SHA-256 ledger of kernel, FFI, Python source, exported observations,
   original R/09 and external vMAR.ML public adapter source.

Preserve all F2 and F3 verification results. No GitHub publication, release
tag, PyPI upload, or claim of cross-platform ABI support is implied by an
editable installation. Those acts are separate publication decisions.
