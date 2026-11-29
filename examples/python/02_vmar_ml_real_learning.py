"""F4 integration study: executed gradient-descent learning -> M01 -> ADTR.

Requires separately installed vmar-ml (its C23 dylib/so is independent).
No TD-RMSE is misidentified as a true gradient norm.
"""

from __future__ import annotations

import csv
import math
from pathlib import Path

from vmar_adtr import from_vmar_ml_trace
from vmar_ml import Trace


def observed_loss_and_gradient(theta: float):
    """Actual one-parameter least-squares gradient over four observations."""
    data = ((0.5, 1.0), (1.0, 2.0), (1.5, 3.0), (2.0, 4.0))
    residuals = [(theta * x - y, x) for x, y in data]
    loss = sum(residual * residual for residual, _ in residuals) / (2 * len(data))
    gradient = sum(residual * x for residual, x in residuals) / len(data)
    return loss, gradient


def run_experiment(name: str, initial: float, rates, dataset_id="linear-fit-4obs"):
    """Run real parameter updates while recording each confirmed M01 state."""
    theta = initial
    observations = []
    with Trace.create(
        run_id=name, variable_id="linear-weight", dataset_id=dataset_id,
        source_engine="gradient-descent-python", source_revision="F4-study-v1",
        loss_definition="half-mean-squared-error", parameter_count=1,
        state_capacity=len(rates) + 1, attempt_capacity=len(rates),
        theta_capture="full",
    ) as tr:
        for k, eta in enumerate(list(rates) + [rates[-1]]):
            loss, gradient = observed_loss_and_gradient(theta)
            tr.append_state(k=k, loss=loss, gradient_norm=abs(gradient), eta=eta,
                            learning_time=float(k), theta=[theta])
            if k < len(rates):
                tr.append_attempt(proposal_id=k+1, base_k=k, attempts=1,
                                  rejected=0, accepted=True, field_evaluations=1,
                                  requested_step=eta, effective_step=eta)
                theta -= eta * gradient
        tr.seal()
        for i in range(tr.counts()[0]):
            state = tr.state(i)
            observations.append(dict(
                scenario=name, iter=state.learning_time,
                loss=state.loss, grad_norm=state.gradient_norm, eta=state.eta,
            ))
        with from_vmar_ml_trace(tr) as report:
            snapshot = report.snapshot()
    return observations, snapshot


def write_outputs(directory: Path):
    directory.mkdir(parents=True, exist_ok=True)
    schedules = {
        "real_gd_decreasing": (.25, (.26, .26, .20, .20, .14, .14, .10, .10)),
        "real_gd_alternating": (3.25, (.13, .21, .13, .21, .13, .21, .13, .21)),
    }
    states, results = [], []
    for name, (initial, rates) in schedules.items():
        obs, snap = run_experiment(name, initial, rates)
        states.extend(obs)
        for metric, number in snap["metrics"].items():
            results.append(dict(scenario=name, metric=metric,
                                value="" if not math.isfinite(number) else repr(number), label=""))
        for key, label in snap["labels"].items():
            results.append(dict(scenario=name, metric=key, value="", label=label))
        for i, pair in enumerate(snap["pairs"]):
            for key, number in pair.items():
                metric = f"pair{i}.{key}"
                if isinstance(number, str):
                    results.append(dict(scenario=name, metric=metric, value="", label=number))
                else:
                    results.append(dict(scenario=name, metric=metric,
                                        value="" if not math.isfinite(number) else repr(number), label=""))

        print(f"{name}: L4={int(snap['metrics']['level4_present'])} "
              f"L5={int(snap['metrics']['level5_present'])} "
              f"regression_R2={snap['metrics']['regression_r2']:.5f} "
              f"coupling={snap['labels']['coupling_class']}")
    for name, columns, data in (
        ("learning_f4.csv", ("scenario", "iter", "loss", "grad_norm", "eta"), states),
        ("native_f4.csv", ("scenario", "metric", "value", "label"), results),
    ):
        with (directory / name).open("w", newline="", encoding="utf-8") as fh:
            writer = csv.DictWriter(fh, fieldnames=columns)
            writer.writeheader()
            writer.writerows(data)
    print(f"F4 evidence: {len(states)} observed states, {len(results)} native results")


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument("--out-dir", default="evidencia/F4")
    args = parser.parse_args()
    write_outputs(Path(args.out_dir))
