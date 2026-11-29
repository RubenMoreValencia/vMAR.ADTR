# Change log — vMAR.ADTR

## Python 0.3.0.dev2 — ADTR-F5 RL integration validated; source publication

- Public `FrozenBellmanProbe` measures a true C23 loss/gradient over frozen
  held-out full-vector Bellman targets without updating the learner.
- Native `vMAR.MLP.RL` `FittedQAgent` paired-schedule example records full
  parameter trajectories via M01 before ADTR's observational Level 4/5 analysis.
- Separate TD-RMSE, greedy preference, Q gap, target-sync, and parameter
  monitors; six runs for an independent 312-record original R–C23 oracle.
- Native macOS validation reported by the researcher: Python **11/11 PASS**;
  independent original R–C23 F5 oracle **PASS** (312 records, 150 states,
  six runs), continuous figure and 21 SHA-256 entries archived.
- Added bilingual public API guides, installed-package CMake consumer example,
  and source-publication checklist. C23 kernel **remains 0.3.0** and its
  FFI ABI **remains 1.0**; no scientific classification rules were changed.
- Corrected the native test harness so that C `assert` checks execute under
  CMake `Release` as well as `Debug`, without modifying the kernel. The
  researcher confirmed macOS AppleClang `Release` build and CTest **6/6 PASS**.

## 0.3.0 — ADTR-F4 (experimental)

- Native C23 ABI 1.0 with opaque, generation-monotone tokens, metadata copies
  and keyed metrics/labels; shared-library consumers need no C struct layout.
- Pure-Python `vmar-adtr` ctypes package (editable install, no Python scientific
  dependencies) and adapter for sealed `vmar_ml.Trace` M01 state sequences.
- Executed gradient-descent learning case exported through M01 to ADTR;
  independent original R/09 oracle for 104 reported fields.
- New C and Python tests; F2/F3 source and oracles are preserved.

## 0.2.0 — ADTR-F3

- Temporal changes of loss, gradient norm and learning rate; Levels 4/5
  observational classification, independent R/09 oracle for 255 records.

## 0.1.0 — ADTR-F2

- Referential M(p), transformations K(p), complexity and network core, static
  and shared libraries, 345-record independent R/C23 oracle.
