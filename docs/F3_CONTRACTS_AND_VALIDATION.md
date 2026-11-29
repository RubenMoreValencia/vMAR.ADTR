# ADTR-F3 — Dynamic and Contextual Coupling Contracts (C23)

Status: C23 local implementation tested; independent R parity on macOS **pending**.
Historical source: `ADTR.DSNeuralRNAS/R/09_dinamica_acoplamiento_adtr.R`, profile `legacy_r_0_1_0`.
The F2 core (M(p), K(p), indices and graph) remains available and unchanged.

## Scientific domain and model

F3 analyses a previously produced sequence `iter`, `loss`, `grad_norm`, `eta`.
For transition `i-1 → i` it observes

\[
  \Delta L_i=L_i-L_{i-1},\quad
  \Delta g_i=g_i-g_{i-1},\quad
  \Delta\eta_i=\eta_i-\eta_{i-1},\quad
  I_i=L_{i-1}-L_i,\quad
  P_i=\eta_{i-1}g_{i-1}.
\]

Level 4 uses agreement of directions (decrease/increase/stable), the Pearson
correlation of changes and a terminal relative-reduction pattern. Thresholds
are inherited from R: direction agreement 0.75 / 0.50, absolute correlation
0.70 / 0.40, terminal reduction 0.50 / 0.30. Zero-variance change arrays
yield a missing correlation and `no_calculable_por_varianza_cero`.

Level 5 uses three R criteria: (i) absolute Pearson correlation of `P` and `I`
at least 0.40, (ii) fraction of transitions with `I>0`, `Δg<0`, `Δeta<=0`
at least 0.50, and (iii) exploratory linear model `I = a + bP` with `R²>=0.40`.
One/two/three criteria identify weak/moderate/strong interpreted coupling.
Four or more transitions are required for the R exploratory regression; with
three transitions the result explicitly remains unavailable.

**Do not infer causation.** These criteria support hypotheses and observational
comparisons. They are not intervention triggers or claims of predictive quality.

## Public C23 interface

`include/vmar_adtr/dynamics.h` exposes:

- `vmar_adtr_sample` — one time-ordered observed quadruple.
- `vmar_adtr_trajectory` — borrowed samples plus run/variable/dataset/engine
  provenance strings. This works with a vMAR.ML or RL trace exported by its
  owner; it adds no link-time dependency on other libraries.
- `vmar_adtr_transition_get()` — observable signed increments, improvement and
  lagged product, plus labels. Index zero refers to the transition into row 1.
- `vmar_adtr_dynamics_analyze()` — paired coordination/correlation, stability,
  Level 4, functional rule, joint consistency, exploratory regression and Level 5.

No allocation, I/O, global mutable state, random seeds, training or control
actions are performed by the analysis functions. On errors the output remains
untouched. Arrays and strings are borrowed only during the call. No actual
contextual engine is loaded or imported: provenance labels document origins.

## Boundary conditions

- At least four observed samples; finite `iteration`, `loss`, `gradient_norm`,
  `eta`; all four provenance labels must be provided. Samples remain in the
  caller-supplied order. The C contract rejects non-finite numeric observations.
- With a zero initial denominator the corresponding relative reduction is
  `NAN` (missing), not silently assumed zero.
- With >=4 transitions and a zero-variance lagged product, C returns
  `ERR_NUMERIC` because the original regression is unidentifiable and the
  R legacy path may itself fail during categorical classification.
- **Legacy semantic warning:** two unchanged signals both produce direction
  `estable`; R counts their equality as coordination. A wholly constant trace
  can therefore be labelled Level 4. This label reflects the historical
  direction-agreement rule, **not proof of actual dynamical movement**.
  Retain this behavior for oracle parity; study refined semantics as an
  explicitly separate profile if later warranted.
- R and C analyze nominal time order, not unequal physical time-step sizes.
  `iteration` is provenance and not a differential equation clock.

## Independent validation

Three deliberately different trajectories:

1. `original` — `iter=1:5` from the supplied R demonstrator.
2. `oscilacion` — a non-monotone scenario spanning five transitions.
3. `corto_constante` — three zero-change transitions and unavailable regression.

The test emitter produces **255 records** (256 CSV lines). RStudio launches
`reference/oracle_adtr_f3.R` in a separate Rscript process, sourcing original
R/01–09 from an external R installation. The oracle compares all keys,
categorical labels and numeric values. It is not a C-translated reference.

Running that R oracle is required before declaring parity or closing F3.

## Compatibility and next work

F3 is an observational API extension to F2; v0.2.0 adds the independent public
header without changing F2 calculations. Full ABI-stable foreign-language
adapters, intervention meta-control and generic dynamical coupling across
multiple independently sampled engines are **not** claimed by this milestone.
