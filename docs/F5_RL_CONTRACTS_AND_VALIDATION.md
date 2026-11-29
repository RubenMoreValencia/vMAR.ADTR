# ADTR-F5 — Actual native fitted-Q learning and transformational comparison

Status: **independently validated in macOS C23/Python/RStudio, reported by the
researcher**. Python **11/11 PASS** including genuine RL/M01 integration;
original R–C23 oracle **PASS** (312 records, 150 states, six runs); continuous
figure produced; 21 SHA-256 entries generated. F2–F4 remain unchanged.
The C23 ADTR ABI is still 1.0; F5 introduces a Python observer and independent
R oracle, not a replacement for the original R mathematics.

## Scientific question and sole main contrast

> Which learning-trajectory differences under two target-network synchronization
> schedules can be described using ADTR Level 4–5 relationships, and how do
> these observations correspond to held-out temporal error and Q preferences?

One controlled factor is `target_period` **2 versus 8**. Three initial seeds
`21,37,51`, 24 native C23 `FittedQAgent.update()` calls per arm, and the
native `factory` example scenario define **six paired runs**. Within each
seed, both schedules share the same training replay, held-out validation
replay, initial online parameters, architecture `(4,8,3)`, `gamma=0.9`,
`eta=0.2`, `step=0.1`, and RK4. Cross-seed trajectories remain distinct.
The test does **not** select a winning regime in advance.

## Two distinct diagnostic objectives

1. **Native training statistics** (`train_td_rmse`, returned by
   `FittedQAgent.update()`) describe the last update's pre-step TD error.
   They are **not** a gradient norm, and can change when the target network
   synchronizes.
2. **Fixed VAL probe** is constructed *before* either arm learns, with
   transitions excluded from training. Freeze initial Bellman values
   \(b_i=r_i+\gamma(1-d_i)\max_a Q_{\theta^-_0}(s'_i,a)\).
   Construct the frozen full-vector targets by copying initial online
   Q-values and replacing the experienced action with \(b_i\).
   At each observed checkpoint evaluate
   \(L_{probe}[k]=L_{C23}(\theta_k;X_{VAL},Y_{fixed})\) and
   \(g_{probe}[k]=\|\nabla_\theta L_{C23}(\theta_k;X_{VAL},Y_{fixed})\|_2\)
   using the *real* C23 `Network.loss_gradient` API.
   Separately compute fixed-bank `heldout_td_rmse`; no gradients are inferred
   from TD-RMSE or parameter norm.

`vMAR.ML` M01 records every actual post-update parameter vector, the real
fixed-probe loss/gradient, constant configured eta and native update time.
ADTR reads sealed M01 states with the F4 `from_vmar_ml_trace` bridge and
uses its existing C23 F3 observational analysis. M01 traces are not modified
by ADTR. C23 internal training statistics remain in separate monitors.

Constant eta means ADTR's **historical** `estable` convention affects some
pairwise directional labels. Report this explicitly: a strong Level 4–5 label
is a classified relationship under the historical contract, not proof of
changing eta, improved reward, or causal control.

## Continuous observables and reproducibility

| Export | Meaning | Validated full study |
| --- | --- | ---: |
| `learning_f5.csv` | Native RL states copied from M01 into four ADTR variables | 150 data rows |
| `monitor_f5.csv` | Loss, true gradient, fixed TD, greedy/Q-gap and target sync over k | 150 data rows |
| `summary_f5.csv` | Paired-arm descriptions and ADTR classifications | 6 data rows |
| `native_f5.csv` | C23 ADTR scalar and categorical results | 312 data rows |
| `manifest_f5.json` | Seed/configuration contract and observed native binary SHA | 1 file |
| `11-dinamica-adtr-rl.png` | Base R continuous trajectories, seeds and means | 1 figure |

The source revision read from the RL checkout is recorded when possible;
`unverified-local` is stated otherwise. The actual RL native shared-binary
SHA-256 is always recorded in the manifest. The reviewed upstream repository
revision was `8c1779ebaea77df594afd76be580c88c3346c47a`.

An existing engine can produce different learning outcomes; F5 records them
without tuning rewards, seeds, thresholds, or labels in response to results.
Further exploratory runs are welcome with **new identified protocols**.

## Validation gates (never infer a PASS from expected output)

1. From the ADTR folder: `make check`, `make shared`, CTest (6/6 F2–F4).
2. Build/check native RL separately with its own CMake, install editable
   `vmar_mlp_rl`, `vmar_ml`, `vmar_adtr`; set all three `.dylib` paths.
3. `python -m unittest discover -s python/tests -v` must pass the optional
   *genuine RL/M01* smoke **without skip** on the Mac. This verifies the
   imported published RL signatures.
4. Run `examples/python/03_fitted_q_adtr_f5.py` once to export six native
   trajectories and all intermediate diagnostics.
5. In RStudio select the original external
   `ADTR.DSNeuralRNAS/R/01_validacion_adtr.R`; run
   `reference/run_in_RStudio_F5.R`, which executes original R/01–09 in a
   separate Rscript process and checks all **312** C23 values and labels.
6. Generate `reference/plot_in_RStudio_F5.R` and the SHA-256 manifest.

The 312-record R–C23 parity gate **passed** for these six trajectories. It
proves implementation correspondence in this protocol, not efficacy or
equivalence across all possible learning problems. The fixed held-out TD-RMSE
decreased in all six runs, while their observed greedy preferences did not
change. Both are recorded observations; evaluation remains open to
intermediate-state and contextual analyses. No intervention is authorized.
