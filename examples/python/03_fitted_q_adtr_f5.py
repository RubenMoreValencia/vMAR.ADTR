"""ADTR-F5: actual native fitted-Q learning -> vMAR.ML M01 -> ADTR C23.

One paired factor (target synchronization every 2 vs 8 updates), three seeds,
one native vMAR.MLP.RL 'factory' scenario. No intervention by the auditor.
The fixed supervised probe supplies genuine gradients, not TD-RMSE aliases.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import math
import random
import subprocess
from pathlib import Path

from vmar_adtr import FrozenBellmanProbe, from_vmar_ml_trace
from vmar_ml import Trace
from vmar_mlp_rl import FittedQAgent, NativeLibrary, Network, ReplayBuffer, Scenario, Transition


SEEDS = (21, 37, 51)
TARGET_PERIODS = (2, 8)
UPDATES = 24
STEP = 0.1
ETA = 0.2
GAMMA = 0.9
SOURCE_REVISION = "8c1779ebaea77df594afd76be580c88c3346c47a"


def actual_rl_revision():
    """Report installed RL source revision; never claim the reviewed SHA by default."""
    import vmar_mlp_rl
    root = Path(vmar_mlp_rl.__file__).resolve().parents[3]
    try:
        found = subprocess.run(["git", "-C", str(root), "rev-parse", "HEAD"],
                               capture_output=True, text=True, check=False)
    except FileNotFoundError:
        return "unverified-local"
    revision = found.stdout.strip()
    return revision if found.returncode == 0 and len(revision) == 40 else "unverified-local"


def sha256_file(path):
    h = hashlib.sha256()
    with Path(path).open("rb") as fh:
        for block in iter(lambda: fh.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()


def make_experiences(native, *, seed: int, episodes: int, horizon: int):
    """Generate independent replay experiences from the native C23 scenario."""
    rng = random.Random(seed)
    replay = ReplayBuffer(episodes * horizon, observation_width=4, action_count=3)
    for _ in range(episodes):
        env = Scenario(native, "factory")
        obs = tuple(env.reset())
        actions = list(range(3))
        rng.shuffle(actions)
        for k in range(horizon):
            action = actions[k % 3]
            following, reward, terminated = env.step(action)
            next_obs = tuple(following)
            truncated = bool(k + 1 == horizon and not terminated)
            replay.append(Transition(obs, action, float(reward), next_obs,
                                     bool(terminated), truncated))
            if terminated:
                break
            obs = next_obs
    if len(replay) < 4:
        raise RuntimeError("Native RL scenario produced insufficient experience")
    return replay


def write_csv(out_dir: Path, name: str, columns, rows):
    with (out_dir / name).open("w", newline="", encoding="utf-8") as fh:
        writer = csv.DictWriter(fh, fieldnames=columns)
        writer.writeheader()
        writer.writerows(rows)


def run_study(output_dir: Path, *, seeds=SEEDS, updates=UPDATES):
    output_dir.mkdir(parents=True, exist_ok=True)
    native_rl = NativeLibrary()
    rl_revision = actual_rl_revision()
    learning_rows, native_rows, monitor_rows, summary_rows = [], [], [], []
    for seed in seeds:
        # Paired arms share the exact TRAIN replay and the exact TEST probe.
        train = make_experiences(native_rl, seed=seed, episodes=12, horizon=12)
        holdout = make_experiences(native_rl, seed=100000 + seed, episodes=6, horizon=12)
        for period in TARGET_PERIODS:
            run_id = f"factory_seed{seed}_tp{period}"
            with Network(native_rl, (4, 8, 3), ("tanh", "identity"), seed=seed) as online:
                with online.copy() as target:
                    probe = FrozenBellmanProbe(native_rl, online, target,
                                               holdout.transitions, gamma=GAMMA)
                    learner = FittedQAgent(online, target, gamma=GAMMA,
                                           target_period=period, integrator="rk4",
                                           step=STEP, eta=ETA)
                    preference_previous = None
                    preference_changes = 0
                    with Trace.create(
                        run_id=run_id, variable_id="q-network-parameters",
                        dataset_id="factory-frozen-bellman-probe-v1",
                        source_engine="vmar-mlp-rl", source_revision=rl_revision,
                        loss_definition="fixed-probe-supervised-mse-C23",
                        parameter_count=online.parameter_count,
                        state_capacity=updates + 1, attempt_capacity=updates,
                        theta_capture="full",
                    ) as trace:
                        for k in range(updates + 1):
                            stats = learner.update(train) if k else None
                            m = probe.measure(online)
                            params = tuple(online.parameters)
                            if not all(math.isfinite(v) for v in params):
                                raise ValueError(f"F5 nonfinite C23 parameters: run={run_id}, k={k}")
                            if k:
                                trace.append_attempt(
                                    proposal_id=k, base_k=k - 1, attempts=1,
                                    rejected=0, accepted=True, field_evaluations=1,
                                    requested_step=STEP, effective_step=STEP,
                                )
                            try:
                                trace.append_state(
                                    k=k, loss=m["probe_loss"],
                                    gradient_norm=m["gradient_norm"], eta=ETA,
                                    integrator_step=0.0 if k == 0 else STEP,
                                    learning_time=k * STEP,
                                    theta=params,
                                )
                            except Exception as exc:
                                raise RuntimeError(
                                    f"F5 M01 append_state failed: run={run_id}, k={k}, "
                                    f"integrator_step={0.0 if k == 0 else STEP}"
                                ) from exc
                            if preference_previous is not None and m["greedy_actions"] != preference_previous:
                                preference_changes += 1
                            preference_previous = m["greedy_actions"]
                            learning_rows.append(dict(
                                scenario=run_id, iter=k * STEP,
                                loss=m["probe_loss"], grad_norm=m["gradient_norm"], eta=ETA,
                            ))
                            monitor_rows.append(dict(
                                scenario=run_id, seed=seed, target_period=period,
                                k=k, time=k * STEP, probe_loss=m["probe_loss"],
                                grad_norm=m["gradient_norm"],
                                heldout_td_rmse=m["heldout_td_rmse"],
                                greedy_action0_fraction=m["greedy_action0_fraction"],
                                q_gap_mean=m["q_gap_mean"],
                                train_td_rmse="" if stats is None else stats["td_rmse"],
                                target_synced="" if stats is None else int(stats["target_synced"]),
                                parameter_norm=math.sqrt(sum(v*v for v in params)),
                            ))
                        trace.seal()
                        with from_vmar_ml_trace(trace) as report:
                            snapshot = report.snapshot()
                    for key, value in snapshot["metrics"].items():
                        native_rows.append(dict(scenario=run_id, metric=key,
                                                value="" if not math.isfinite(value) else repr(value), label=""))
                    for key, value in snapshot["labels"].items():
                        native_rows.append(dict(scenario=run_id, metric=key,
                                                value="", label=value))
                    for idx, pair in enumerate(snapshot["pairs"]):
                        for key, value in pair.items():
                            native_rows.append(dict(
                                scenario=run_id, metric=f"pair{idx}.{key}",
                                value="" if isinstance(value, str) or not math.isfinite(value) else repr(value),
                                label=value if isinstance(value, str) else "",
                            ))
                    rows_run = [r for r in monitor_rows if r["scenario"] == run_id]
                    summary_rows.append(dict(
                        scenario=run_id, seed=seed, target_period=period,
                        heldout_td_first=rows_run[0]["heldout_td_rmse"],
                        heldout_td_last=rows_run[-1]["heldout_td_rmse"],
                        delta_heldout_td=rows_run[-1]["heldout_td_rmse"] - rows_run[0]["heldout_td_rmse"],
                        probe_loss_first=rows_run[0]["probe_loss"],
                        probe_loss_last=rows_run[-1]["probe_loss"],
                        preference_changes=preference_changes,
                        level4_present=int(snapshot["metrics"]["level4_present"]),
                        level5_present=int(snapshot["metrics"]["level5_present"]),
                        regression_r2=snapshot["metrics"]["regression_r2"],
                        coupling_class=snapshot["labels"]["coupling_class"],
                    ))
                    print(f"{run_id}: TD_fijo {rows_run[0]['heldout_td_rmse']:.5g} "
                          f"-> {rows_run[-1]['heldout_td_rmse']:.5g}; "
                          f"cambios_greedy={preference_changes}, "
                          f"ADTR_L4={int(snapshot['metrics']['level4_present'])}, "
                          f"ADTR_L5={int(snapshot['metrics']['level5_present'])}")

    write_csv(output_dir, "learning_f5.csv",
              ("scenario", "iter", "loss", "grad_norm", "eta"), learning_rows)
    write_csv(output_dir, "native_f5.csv",
              ("scenario", "metric", "value", "label"), native_rows)
    write_csv(output_dir, "monitor_f5.csv",
              ("scenario", "seed", "target_period", "k", "time", "probe_loss",
               "grad_norm", "heldout_td_rmse", "greedy_action0_fraction",
               "q_gap_mean", "train_td_rmse", "target_synced", "parameter_norm"), monitor_rows)
    write_csv(output_dir, "summary_f5.csv",
              ("scenario", "seed", "target_period", "heldout_td_first",
               "heldout_td_last", "delta_heldout_td", "probe_loss_first",
               "probe_loss_last", "preference_changes", "level4_present",
               "level5_present", "regression_r2", "coupling_class"), summary_rows)
    manifest = dict(
        protocol="ADTR-F5-v1", source_engine="vmar-mlp-rl",
        reviewed_upstream_revision=SOURCE_REVISION,
        observed_source_revision=rl_revision, seeds=list(seeds),
        rl_binary_sha256=sha256_file(native_rl.path),
        target_periods=list(TARGET_PERIODS), updates=updates,
        controlled_factor="target_period", environment="factory-C23",
        training_replay="native factory; paired per seed",
        heldout_probe="native factory; disjoint seed and fixed Bellman targets",
        probe_loss="native Network.loss_gradient on fixed full-vector Bellman targets",
        gradient_norm="L2 norm of native C23 gradient for this fixed probe",
        td_rmse="separate fixed-bank Bellman diagnostic; not a gradient",
        total_observations=len(learning_rows), native_results=len(native_rows),
        observational_only=True,
    )
    (output_dir / "manifest_f5.json").write_text(
        json.dumps(manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"ADTR-F5 exports: {len(learning_rows)} states, "
          f"{len(native_rows)} native results, {len(summary_rows)} paired-arm runs")
    return manifest


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--out-dir", default="evidencia/F5")
    args = parser.parse_args()
    run_study(Path(args.out_dir))
