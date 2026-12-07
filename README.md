# vMAR.ADTR — Scientific infrastructure for heterogeneous knowledge

**Source distribution 1.0.0 · native kernel 0.3.0 · FFI ABI 1.0 · MIT**

vMAR.ADTR identifies, observes, preserves, relates and interprets knowledge produced by heterogeneous systems. It is not an additional learning or control engine. C23 is the single scientific implementation; Python and R consume it, while separate R/Python references independently check its experimental mathematics.

[Español](README.es.md) · [Scientific specification](docs/SCIENTIFIC_SPECIFICATION.md) · [Architecture](docs/ARCHITECTURE.md) · [C23](docs/API_C23.md) · [Python](docs/API_PYTHON.md) · [R](docs/API_R.md) · [Evidence](docs/EXPERIMENTAL_EVIDENCE.md) · [Engine integration](docs/ENGINE_INTEGRATION.md) · [Validation](docs/VALIDATION_REPORT.md) · [Publication](docs/PUBLISHING.md)

### Quick start (Linux/macOS)

Use CMake >=3.25 (recommended), Clang supporting C23/C2x and Python >=3.10. On macOS set `MACOSX_DEPLOYMENT_TARGET` to the supported target before configuration (15.7 was validated locally); use the same target in CMake.

```sh
cmake -S . -B build-release -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release -DVMAR_ADTR_BUILD_SHARED=ON -DVMAR_ADTR_BUILD_TESTS=ON
cmake --build build-release -j 4
ctest --test-dir build-release --output-on-failure
./build-release/adtr_inspect network-summary evidencia/F9_Final/extended/linux-final/ecosystem.adtrnw
python3 scripts/validate_release.py build-release my-release
cmake --install build-release --prefix "$HOME/.local/vmar-adtr"
```

On macOS add `-DCMAKE_OSX_DEPLOYMENT_TARGET=15.7` (or the explicit target of your environment). Use a new run ID for each validation. The archive contains source, not a universal binary, and has not been uploaded to GitHub or PyPI by this delivery. Optional Python ML/RL integration and native Image integration are not prerequisites for the ADTR core; see validation scope. Release metadata and native compatibility versions are intentionally distinct.

## Historical development record (F2–F10)

The dated candidate statuses below describe earlier milestones, not outstanding failures of the current distribution. The release validation report supersedes those statuses.

**ADTR-F2–F5 independently validated on the researcher's macOS C23/RStudio environment · C23 kernel 0.3.0 · stable FFI ABI 1.0 · MIT**

`vMAR.ADTR` is a standalone, observational and interpretive C23 library. It implements referential projections **M(p)**, directed transformations **K(p)**, referential/transformation metrics, a context-dependent exploratory complexity index, and a typed, weighted transform network **G_ADTR**.

It does **not** train models, predict outputs, automatically change control policies, or establish causality. The historical `legacy_r_0_1_0` profile reproduces classification and metric rules from the original `ADTR.DSNeuralRNAS` R source.

## Start here: public API and examples

| Consumer | Entry point | Run an example |
| --- | --- | --- |
| C23 referential/transformation/network API | `include/vmar_adtr/adtr.h` | `make build/example_adtr_f2 && ./build/example_adtr_f2` |
| C23 observational dynamics | `include/vmar_adtr/dynamics.h` | `make build/example_adtr_f3 && ./build/example_adtr_f3` |
| Stable ABI for C/C++ and other languages | `include/vmar_adtr/ffi.h` | `make build/example_adtr_ffi && ./build/example_adtr_ffi` |
| Python (`ctypes` calling C23) | `python/src/vmar_adtr/` | `python examples/python/01_direct_dynamics.py` |
| Optional `vMAR.ML` M01 consumer | `from_vmar_ml_trace` | `python examples/python/02_vmar_ml_real_learning.py --out-dir evidencia/F4` |
| Optional `vMAR.MLP.RL` observer | `FrozenBellmanProbe` | `python examples/python/03_fitted_q_adtr_f5.py --out-dir evidencia/F5` |

**Integration guides:** [English API guide](docs/API_USAGE.md) ·
[guía de API en español](docs/API_USAGE.es.md) ·
[README en español](README.es.md) ·
[publication checklist](docs/PUBLISHING.md).

To get started from the source folder on macOS:

```sh
make check
make shared
python3 -m venv .venv-adtr
source .venv-adtr/bin/activate
python -m pip install -e ./python
export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
python examples/python/01_direct_dynamics.py
```

On Linux use `build/libvmar_adtr.so` in the environment variable. For a
**separately installed** CMake library, follow the external-consumer example
in `examples/consumer_cmake/`. Only the F4/F5 integration examples need the
separately installed `vMAR.ML` / `vMAR.MLP.RL` projects. **The original R
project is an external validation oracle, not a runtime dependency.**

## Build and test

```sh
cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Debug -DVMAR_ADTR_BUILD_SHARED=ON
cmake --build build-vmar-adtr
ctest --test-dir build-vmar-adtr --output-on-failure
make check
make shared
make build/example_adtr_f2
./build/example_adtr_f2
make emit
```

The last command creates `build/adtr_f2_c.csv`. CMake installs static/shared libraries, the public header and `find_package(vmar_adtr CONFIG REQUIRED)` targets `vmar_adtr::static` and `vmar_adtr::shared` (if enabled).

## Independent R–C23 oracle

The original R package must be available **outside** this C23 project. In RStudio set the working directory to the C project root and execute:

```r
source("reference/run_in_RStudio_F2.R", encoding = "UTF-8")
```

Select the ORIGINAL file `ADTR.DSNeuralRNAS/R/01_validacion_adtr.R`. The launcher resolves its sibling modules `02`–`08`. It runs a separate Rscript process, builds the reference matrices and network with original R functions, then checks structural, categorical, textual and numeric parity against the C-generated CSV.

For noninteractive CI use:

```sh
Rscript reference/oracle_adtr_f2.R /absolute/path/ADTR.DSNeuralRNAS build/adtr_f2_c.csv
```

Historical fixture: 14 M(P) rows, four points, K(y) with 20 transformations, 12 directed network edges. **Fixture agreement is not domain-wide empirical generalization.**

## Scope and deferred work

F2 implements the public **referential / transformational / metric / network core**. F3 adds a **Level 4 observational dynamic analysis** and **Level 5 exploratory interpreted coupling** following original R/09. F4 adds stable native FFI ABI 1.0 and a Python consumer capable of reading confirmed vMAR.ML M01 states. Full original R package translation is not claimed.

Input strings are deep-copied, models are sealed before observation, results never mutate model state, and numeric/argument errors are explicit. No R runtime is required for the C library. The independent oracle needs an external R installation for validation only.

See [README.es.md](README.es.md) for a full Mac CLion/RStudio execution sequence and [F2 contracts](docs/F2_CONTRACTS_AND_VALIDATION.md) for exact boundaries.

**Researcher-reported validation:** **F2:** AppleClang/CMake, CTest, Make,
independent R–C23 oracle PASS (345 records). **F3:** CTest 4/4, Make, R–C23
PASS (255 records), figure and hashes. **F4:** CTest 6/6, Python 8/8, R–C23
PASS (104 records), 20 SHA-256 entries. **F5:** genuine `vMAR.MLP.RL` native
integration, Python 11/11 PASS, independent R–C23 **PASS (312 records,
150 states, six runs)**, RStudio figure generated, **21 SHA-256 entries**.
These are fixed recorded test scenarios, not claims of domain-wide or causal
validity. MIT License, © 2026 Rubén Alexander More Valencia.

## F3: Dynamic observations and interpreted coupling

Public C23 header: `include/vmar_adtr/dynamics.h`. External engines (including vMAR.ML and RL) can provide a time-ordered, borrowed array of `(iteration, loss, gradient_norm, eta)` and context fields without linking their internals into ADTR. Analysis computes three directional agreements, delta correlations, stabilization, a lagged `eta * grad_norm` vs. loss-improvement rule, joint consistency, exploratory regression, and Level 4/5 classifications. No training, intervention or causal claim is performed.

```sh
cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Debug -DVMAR_ADTR_BUILD_SHARED=ON
cmake --build build-vmar-adtr
ctest --test-dir build-vmar-adtr --output-on-failure
make check
make shared
make emit-f3
wc -l build/adtr_f3_c.csv
make build/example_adtr_f3
./build/example_adtr_f3
```

The F3 emitter produces **255 reference records / 256 CSV lines** across three trajectories: the original R demonstrator, an oscillating trace, and a short constant trace with unavailable regression. In RStudio (working directory at this project root):

```r
source("reference/run_in_RStudio_F3.R", encoding = "UTF-8")
source("reference/plot_in_RStudio_F3.R", encoding = "UTF-8")
```

Select the **original external** `ADTR.DSNeuralRNAS/R/01_validacion_adtr.R`. The oracle sources original R/01–09 and checks all keys, labels and numbers against C. The separate plotting command writes `evidencia/F3/08-dinamica-adtr.png` using only base R. Once parity passes, archive hashes with `sh scripts/sha256_f3.sh /absolute/path/ADTR.DSNeuralRNAS`.

**Historical semantic caveat:** original R counts two simultaneously unchanged (`estable`) directions as agreement. Therefore Level 4 can be labelled on a stationary trace. Preserve this fact for parity; do not treat the label as independent evidence of movement. See [F3 contracts](docs/F3_CONTRACTS_AND_VALIDATION.md).

## F4: Stable C23 API, Python and real M01 learning traces

F4 extends the C23 kernel with `include/vmar_adtr/ffi.h` and `src/ffi.c`. ABI 1.0 uses opaque 64-bit tokens, copied provenance, explicit error codes, keyed scalar/text reads, and no exported C struct layouts. The portable Python consumer under `python/` dynamically loads the separately built native library and requires no numerical packages.

```sh
cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Debug -DVMAR_ADTR_BUILD_SHARED=ON
cmake --build build-vmar-adtr
ctest --test-dir build-vmar-adtr --output-on-failure
make check
make shared

python3 -m venv .venv-f4
source .venv-f4/bin/activate
export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
export VMAR_ML_LIBRARY_PATH="$(cd ../vMAR.ML && pwd)/build/libvmar_ml.dylib"
python -m pip install -e ./python
python -m pip install -e ../vMAR.ML/python
python -m unittest discover -s python/tests -v
python examples/python/02_vmar_ml_real_learning.py --out-dir evidencia/F4
```

The integration example **executes** two gradient-descent learning processes over four synthetic observations, stores nine confirmed states per run in the public vMAR.ML M01 C23 API, and then applies native ADTR through the Python adapter. It exports 18 observations in `learning_f4.csv` and 104 metrics/labels in `native_f4.csv`.

RStudio, with the `vMAR.ADTR` project root as its working directory:

```r
source("reference/run_in_RStudio_F4.R", encoding = "UTF-8")
```

Select the original external ADTR `R/01_validacion_adtr.R`; the independent oracle calls original R/09 on the exported learning traces and checks 104 native records. After PASS, use `sh scripts/sha256_f4.sh /path/ADTR.DSNeuralRNAS /path/vMAR.ML`. See [F4 contracts](docs/F4_CONTRACTS_AND_VALIDATION.md), [Python README](python/README.md), and [changelog](CHANGELOG.md).

This folder is prepared for the researcher's **GitHub source publication**.
The researcher will choose the repository, tag, and upload; no remote
repository, release, or Python package index entry was created here.

## F5: Observing genuine native fitted-Q learning with ADTR

`FrozenBellmanProbe` is a public Python observer that reads the **actual**
`vMAR.MLP.RL` C23 `Network.loss_gradient()` on an immutable, held-out full
Bellman-target dataset. It records actual supervised loss/gradient alongside
separate TD-RMSE, greedy choices, Q-gap, parameter snapshots and target sync.
It never trains or intervenes. ADTR reads the genuine full-parameter M01
trace through the existing F4 API and applies original historical Level 4/5
rules without changing their meanings.

The single-factor paired study compares target synchronization period **2 vs
8**, with three seeds, the same `factory` native replay and frozen probe
within each seed. **Validated exports:** 150 M01 states, 150 continuous
monitor records, six summaries, 312 native ADTR values/labels. The independent
R/09 oracle returned PASS; the six runs reduced the fixed-bank TD-RMSE without
changing their measured greedy action preferences. Both observations remain
available for scientific interpretation without retrospective tuning.

Place the original source folders `vMAR.MLP`, `vMAR.MLP.RL`, and `vMAR.ML`
beside `vMAR.ADTR`, build the actual `vMAR.MLP.RL/C23` shared library according
to its README, then from the ADTR root:

```sh
python3 -m venv .venv-f5
source .venv-f5/bin/activate
export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
export VMAR_ML_LIBRARY_PATH="$(cd ../vMAR.ML && pwd)/build/libvmar_ml.dylib"
export VMAR_MLP_RL_LIBRARY="$(cd ../vMAR.MLP.RL && pwd)/build-vmar-mlp-rl/libvmar_mlp_rl.dylib"
python -m pip install -e ./python
python -m pip install -e ../vMAR.ML/python
python -m pip install -e ../vMAR.MLP.RL/python
python -m unittest discover -s python/tests -v
python examples/python/03_fitted_q_adtr_f5.py --out-dir evidencia/F5
```

In RStudio, run `source("reference/run_in_RStudio_F5.R", encoding="UTF-8")`
and select the **external** `ADTR.DSNeuralRNAS/R/01_validacion_adtr.R`.
Then generate continuous dynamics with `source("reference/plot_in_RStudio_F5.R")`
and run `scripts/sha256_f5.sh` with original ADTR R, vMAR.ML, and
vMAR.MLP.RL paths. See [F5 contracts](docs/F5_RL_CONTRACTS_AND_VALIDATION.md)
and the complete Spanish CLion/RStudio sequence in [README.es.md](README.es.md).

## ADTR-F6 candidate
See [scientific contract and validation](docs/F6_SCIENTIFIC_CONTRACT.md). Native maturity API is additive; R oracle pending.

## ADTR-F6-Final candidate
Additive C23 interval maturity API `evidence_interval_v1`; historical contracts remain intact. See [scientific contract and validation](docs/F6_FINAL.md) (Spanish). Run CTest and `reference/run_in_RStudio_F6_Final.R` from the root. Archived F2–F5 replay passed; extended R oracle and macOS validation remain pending. Not a published release.

### ADTR-F7 integrated candidate

Additive native `trajectory.h` API: persistent point identity, generalized coordinates, vector states, explicit precedence, artifact digest checks and TSV snapshots. See [F7 contract](docs/F7_CONTRACT.md), native example and independent R oracle. Historical F6 API/FFI preserved; candidate not a published release. R/macOS and full persistence review pending.

## ADTR-F7-Final — integrated candidate

The initial F7 candidate was approved on macOS and RStudio. Additive native `trajectory_archive.h`: bounded canonical persistence, append-only verification records with retained bytes, traceability intervals and F6 bridge. See [scientific contract and reproducible gates](docs/F7_FINAL.md) (Spanish). Build `build-f7-final`, run CTest, `python3 scripts/validate_f7_final.py build-f7-final`, and `source('reference/run_in_RStudio_F7_Final.R', encoding='UTF-8')`. Linux validation complete within the tested scope; final macOS/RStudio gates pending. Archive is not signed or encrypted; SHA-256 does not establish authenticity.

## ADTR-F8 candidate
Additive `relational_network_v1` native API. See [F8 contract](docs/F8_CONTRACT.md). Run `python3 scripts/validate_f8.py build-f8` after building.

## ADTR-F8-Final candidate
Additive native `network_bundle_v1` and `contextual_network_interval_v1`; see [contract](docs/F8_FINAL.md). Validate with `python3 scripts/validate_f8_final.py build-f8-final` after building. FFI ABI 1.0 unchanged.

## F9 candidate

Optional observational consumers of audited vMAR engine source snapshots, independent of the ADTR core. See [F9 contract](docs/F9_CONTRACT.md). `python3 scripts/validate_f9.py build-f9` replays archived native outputs; `scripts/run_f9_engines.py` runs the producers afresh. Image and full intermotor coverage are not yet complete.

## F9-Final consolidation candidate

See [docs/F9_FINAL.md](docs/F9_FINAL.md). Additive generalized engine observation API, optional pinned engine source subset (MIT licenses included), isolated version-aware scalar execution, extended native experiments and scoped F6–F7–F8 integration. Linux validation completed for strict protocol and extended experiments; full version gate, macOS/R and native Image integration remain open. `python3 scripts/validate_f9_final.py build-f9-final mac-final` (after CMake build) runs the historical regression and fresh engine experiments; no external ZIPs required.

### F10 candidate — scientific consumer

Additive read-only archive/network inspection and native maturity evaluation: see [F10 science](docs/F10_SCIENCE.md) and [F10 usage](docs/F10_USAGE.md). C23, Python subprocess consumer and base R interface. Historical ABI 1.0 retained; no new motor dependency. Image native integration remains pending.
