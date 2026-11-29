# vMAR.ADTR API — installation and integration (English)

This guide applies to the **C23 kernel 0.3.0 / stable FFI ABI 1.0** and the
**Python `vmar-adtr` 0.3.0.dev2** wrapper. The latter is a source-package
pre-release; the native shared binary is **not** bundled in its wheel.

The library is observational: consumers provide confirmed learning states;
ADTR analyzes them without training, predicting, or changing their controller.
Historical labels follow the original R `legacy_r_0_1_0` profile.

## 1. Build the library

From the root of the downloaded `vMAR.ADTR` source tree:

```sh
cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Release -DVMAR_ADTR_BUILD_SHARED=ON
cmake --build build-vmar-adtr
ctest --test-dir build-vmar-adtr --output-on-failure
cmake --install build-vmar-adtr --prefix "$PWD/build-vmar-adtr/stage"
```

Alternatively, `make check && make shared` builds/tests using C23 `cc` and
places the shared library in `build/`. macOS uses `.dylib`, Linux uses `.so`.
The installed CMake package provides `vmar_adtr::static` and, if enabled,
`vmar_adtr::shared`. These names are *CMake target names*, not Python modules.

## 2. Use it from an independent C/C++ CMake project

The example in `examples/consumer_cmake/` includes only the installed public
header `vmar_adtr/ffi.h`. It links the installed static target and needs no
reference to `src/`, Python, or R.

```sh
cmake -S examples/consumer_cmake -B build-vmar-adtr/consumer \
  -DCMAKE_PREFIX_PATH="$PWD/build-vmar-adtr/stage"
cmake --build build-vmar-adtr/consumer
./build-vmar-adtr/consumer/adtr_external_consumer
```

The equivalent consumer CMake contract is:

```cmake
find_package(vmar_adtr 0.3 CONFIG REQUIRED)
target_link_libraries(your_executable PRIVATE vmar_adtr::static)
```

The example checks the ABI, submits five ordered states, reads a numeric
metric, performs a two-call UTF-8 buffer query, and releases its result.
You can also run its source directly with `make build/example_adtr_ffi` and
`./build/example_adtr_ffi` from the project root.

## 3. Use it from Python (macOS or Linux)

```sh
python3 -m venv .venv-adtr
source .venv-adtr/bin/activate
python -m pip install -e ./python
export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
python examples/python/01_direct_dynamics.py
python -m unittest discover -s python/tests -v
```

The environment-variable example above is for **macOS**. On Linux set
`VMAR_ADTR_LIBRARY_PATH` to the `.so` file instead.

Python API (`import vmar_adtr`):

```python
from vmar_adtr import Sample, analyze

observations = [
    Sample(1, 0.12, 0.90, 0.10),
    Sample(2, 0.08, 0.65, 0.10),
    Sample(3, 0.05, 0.40, 0.08),
    Sample(4, 0.03, 0.22, 0.08),
    Sample(5, 0.02, 0.10, 0.05),
]

with analyze(
    observations,
    run_id="external-run",
    variable_id="loss",
    dataset_id="my-dataset",
    source_engine="my-engine",
) as report:
    print(report.metric("relative_loss_reduction"))
    print(report.text("coupling_class"))
    data = report.snapshot()   # owned copies survive report.close()
```

`analyze` accepts at least **four** samples; each supplies finite
`(iteration, loss, gradient_norm, eta)` numbers. Samples are analyzed in
the *given order*, not sorted. Specify what your `loss`, gradient and clock
mean; do **not** substitute TD-RMSE for the true gradient norm. Python
accepts `Sample` instances or numeric 4-tuples. The context fields are
mandatory nonempty strings. A context manager releases the native result.

## 4. Use existing vMAR learning traces

`vMAR.ML` is a separate optional dependency. Install its Python wrapper,
compile/load its own native library, and pass a **sealed M01 trace**:

```python
from vmar_adtr import from_vmar_ml_trace

with from_vmar_ml_trace(sealed_trace, clock="learning_time") as report:
    print(report.metric("regression_r2"), report.text("level5_decision"))
```

The adapter reads confirmed states and provenance without modifying M01.
Missing `loss`, `gradient_norm`, `eta`, or requested clock is an error.
Runnable example: `examples/python/02_vmar_ml_real_learning.py`.

`vMAR.MLP.RL` is **another optional dependency**, not needed for direct ADTR
usage. `FrozenBellmanProbe` measures a held-out fixed Bellman-target loss and
its **real native C23 gradient**. See the full six-run example
`examples/python/03_fitted_q_adtr_f5.py` and
[`F5_RL_CONTRACTS_AND_VALIDATION.md`](F5_RL_CONTRACTS_AND_VALIDATION.md).

## 5. FFI for other languages

`include/vmar_adtr/ffi.h` defines the stable cross-language boundary:

| Call | Purpose |
| --- | --- |
| `vmar_adtr_ffi_abi_version()` | ABI handshake: high 16 bits major, low 16 minor |
| `vmar_adtr_ffi_features()` | Native capability flags |
| `vmar_adtr_ffi_analyze(...)` | Analyze `count` flat row-major groups of four `double` values |
| `vmar_adtr_ffi_metric(...)` | Read a numeric metric by documented key |
| `vmar_adtr_ffi_copy_text(...)` | Read a UTF-8 label or provenance string, with a size query |
| `vmar_adtr_ffi_release(...)` | Release the opaque `uint64_t` result token |
| `vmar_adtr_ffi_status_message(...)` | Obtain a description of a nonzero status |

Handles are **opaque integers, not pointers**. The input rows and provenance
are copied synchronously into an independent report; the caller must release
each successful result. A `NULL` destination and zero capacity query the
required text buffer size including NUL. The published ABI does not expose
internal C struct layouts. `NAN` may represent an *unavailable but successful*
metric (for example a correlation with zero variance); check the status code
before interpreting the double. Complete metric and text keys are listed
in [`include/vmar_adtr/ffi.h`](../include/vmar_adtr/ffi.h).

### Historical R validation is independent

The R project `ADTR.DSNeuralRNAS` does **not** need to be inside this folder.
It is the historical scientific reference used by the F2–F5 independent
R–C23 oracles, not a required runtime dependency for Python/C consumers and
not a native R binding shipped by this package.

The existing C23 semantic API for referential projections (`M(p)`), directed
transformations (`K(p)`), complexity, and graph measures is documented in
[`include/vmar_adtr/adtr.h`](../include/vmar_adtr/adtr.h) and demonstrated
by `examples/c/01_referential_network.c`; direct trajectory analysis is in
`include/vmar_adtr/dynamics.h` and `examples/c/02_dynamic_coupling.c`.
