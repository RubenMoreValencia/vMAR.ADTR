# vmar-adtr 1.0.0 — Python scientific consumer

The 1.0.0 source distribution and Python package retain native kernel 0.3.0 and FFI ABI 1.0. The wheel contains Python source only; install the native C23 library and `adtr_inspect` separately via CMake. `ScientificConsumer` reads native scientific archives and networks through the CLI. Existing `ctypes` and optional ML/RL adapters remain available. See the repository `docs/API_PYTHON.md` for the current installation and usage guide.

## Historical interface documentation

This is a **thin, native ctypes consumer** of `vMAR.ADTR` 0.3.0. All scientific
calculations run in compiled C23; Python provides input validation, lifetime
management, and explicit adapters for other packages.

Build the native library in the project root (`make shared` or CMake with
`VMAR_ADTR_BUILD_SHARED=ON`), then install from `vMAR.ADTR`:

```bash
python3 -m venv .venv-f4
source .venv-f4/bin/activate
python -m pip install -e ./python
export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
python -m unittest discover -s python/tests -v
python examples/python/01_direct_dynamics.py
```

For macOS use `.dylib` and for Linux `.so`. The shared binary is built
separately and is **not embedded** in the pure-Python wheel. `NativeLibrary`
checks ABI 1.0, required native capabilities, kernel version and pointer width.
Results are returned through opaque generation-monotone handles with explicit
ownership, context manager support and copied strings; no C structure layout
is mirrored in Python.

## Real M01 trajectory example (vMAR.ML)

Install `vMAR.ML/python` independently (or use an already installed package):

```bash
python -m pip install -e ../vMAR.ML/python
export VMAR_ML_LIBRARY_PATH="$(cd ../vMAR.ML && pwd)/build/libvmar_ml.dylib"
python examples/python/02_vmar_ml_real_learning.py --out-dir evidencia/F4
```

This example **actually executes parameter updates** for a one-parameter
least-squares learner and records each state and accepted update in the
`vmar_ml.Trace` C23 M01 kernel. Its gradient is computed analytically from the
objective, so `gradient_norm` is not a substituted TD-RMSE. The sealed M01
trace is then read by `vmar_adtr.from_vmar_ml_trace()` into C23 ADTR.

The example exports `learning_f4.csv` (two runs, nine observed states each)
and `native_f4.csv` (104 native summary records) for the independent R oracle
in `reference/run_in_RStudio_F4.R`. These are executed, **synthetic** learning
experiments, not clinical data or generalized proof of a learned system.

Consumers with their own M01 traces can call:

```python
from vmar_adtr import from_vmar_ml_trace

with from_vmar_ml_trace(sealed_trace) as report:
    print(report.metric("regression_r2"), report.text("coupling_class"))
```

Missing `loss`, `gradient_norm`, `eta`, or selected learning clock is rejected
explicitly; no imputation or post hoc metric substitution occurs. The
semantics of R historical directional agreement remain unchanged.

## Optional F5 consumer: native `vMAR.MLP.RL` fitted Q

The F5 source distribution is `vmar-adtr 0.3.0.dev2`; the native C23
kernel remains at 0.3.0 and FFI ABI 1.0. The additional
`FrozenBellmanProbe` accepts the public `vmar_mlp_rl` `Network`, `NativeLibrary`
and a separate held-out set of transitions. It freezes Bellman targets once
and evaluates actual C23 `Network.loss_gradient()` on that fixed objective.
The value of `heldout_td_rmse` is **not** a gradient norm. The observer never
calls a training function or changes target-network parameters.

Install the external native Python packages independently and set the three
library paths before executing:

```bash
python -m pip install -e ../vMAR.ML/python
python -m pip install -e ../vMAR.MLP.RL/python
export VMAR_MLP_RL_LIBRARY="$(cd ../vMAR.MLP.RL && pwd)/build-vmar-mlp-rl/libvmar_mlp_rl.dylib"
python examples/python/03_fitted_q_adtr_f5.py --out-dir evidencia/F5
```

The complete experiment compares six actual RL learner trajectories and
exports a 312-record original R–C23 ADTR oracle bank. The researcher validated
**11/11 native Python tests** and the independent **R–C23 F5 oracle PASS**
with 150 states, six runs and 21 SHA-256 entries. See
`reference/run_in_RStudio_F5.R` and the full F5 validation contract.

For general consumers see the [English API guide](../docs/API_USAGE.md) or
the [Spanish API guide](../docs/API_USAGE.es.md). No `vMAR.ML` or
`vMAR.MLP.RL` installation is needed for `analyze()` and the FFI alone.
