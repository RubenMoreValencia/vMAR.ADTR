# Release 1.0.0 — F10-Final (source distribution)

- Freeze F10-HF1 approved on macOS, Python and RStudio; preserve all C23 source files, headers, tests, mathematical oracles and engine adapters.
- Product/Python distribution 1.0.0; native kernel and CMake package remain 0.3.0, SONAME/compatibility major 0, FFI ABI 1.0. No new native symbols.
- Unify the legacy Make source list with the complete native CMake library; add release documentation, installation materials, public examples and reproducibility gates.
- Include frozen evidence and original MIT-licensed engine snapshots. Ignore new experiment outputs and build artifacts in Git.
- Native Image integration and unavailable optional Python ML/RL tests remain explicitly outside the tested release scope. Remote publication is a separate action.

## Historical changelog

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

## ADTR-F6 candidate (unreleased)
- Additive C maturity and evidence contracts; no FFI change. See docs/F6_SCIENTIFIC_CONTRACT.md.

## ADTR-F7 integrated candidate (unpublished)

- Add native generalized trajectory ledger, SHA-256 byte checks and TSV export.
- Add independent R/Python fixture references and native static/shared tests.
- Preserve F6 source/header/test files and historical output; no FFI changes.

## ADTR-F7-Final candidate (2026-12-06)

- Add native `trajectory_archive_v1` persistence and replayable, append-only verification events (including mismatch bytes), explicit coordinate units and artifact applicability.
- Add exploratory `traceability_interval_v1`, canonical recovery comparison and interval bridge to F6.
- Preserve historical source, headers, tests and FFI ABI 1.0; no published version change.
- Add independent Python binary fixture/trace oracle, R trace oracle, malformed-input tests and combined regression runner.

## ADTR-F8 candidate
- Typed multirelational network, F7 evidence snapshots, point-projected graph metrics, independent Python/R references.

## ADTR-F8-Final candidate (native C23 0.3.0, FFI 1.0)
- Additive network bundle recovery with nested F7 archives, replay and integrity checks.
- Explicit contextual claim comparison and fixed-universe interval metrics, bridge to F6/F7.
- Independent Python and R references; R pending local execution.

### F9 candidato (aditivo)
- Captura observacional escalar mediante archivo F7 y consumidores externos de seis motores; puente funcional MLP–ML y madurez acotada F6–F8.
- Regresión histórica preservada. Sin cambios a ABI FFI 1.0. Integración visual y ampliaciones experimentales pendientes.

### F9-Final consolidation candidate
- Add native `engine_observation_v2` without changing existing ABI FFI 1.0.
- Add optional audited sources, isolated version-aware receipts and native EQUDIF–RL, MLP–ML meta-control and Prototypes recalibration experiments.
- Add independent Python references, scoped multi-archive ecosystem projection and R reference (R execution pending).
- Preserve all historical source/header/test files and F9 regression results; native Image and complete compatibility gate remain open.

## F10 Candidato (núcleo 0.3.0, ABI 1.0)
- API pública aditiva `scientific_consumer_v1`, CLI instalable y consumidores Python/base R.
- Dos nuevas pruebas nativas, auditoría de símbolos históricos y validación reproducible con deployment target de CMake en macOS.
- Documentación científica consolidada y ejemplo CMake externo. Sin cambios de contratos matemáticos ni formatos de persistencia.
