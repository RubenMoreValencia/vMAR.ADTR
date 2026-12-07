"""F5 observational contract: fixed targets, authentic gradients, no writes."""

from dataclasses import dataclass
import importlib.util
import math
from pathlib import Path
import tempfile
import unittest

from vmar_adtr import FrozenBellmanProbe


@dataclass(frozen=True)
class T:
    observation: tuple
    action: int
    next_observation: tuple
    terminated: bool = False


class NativeStub:
    def bellman_targets(self, rows, next_scores, gamma):
        return [1.0] * len(rows)

    def full_targets(self, rows, current_scores, bellman):
        return [[float(y), float(q[1])] for q, y in zip(current_scores, bellman)]


class NetworkStub:
    input_width = 2
    output_width = 2

    def __init__(self):
        self.calls = []

    def predict(self, obs):
        self.calls.append("predict")
        return [0.0, 2.0]

    def loss_gradient(self, xs, ys):
        self.calls.append("loss_gradient")
        return 0.125, [3.0, 4.0]


class F5ProbeContracts(unittest.TestCase):
    def setUp(self):
        self.online, self.target = NetworkStub(), NetworkStub()
        self.rows = [T((float(i), 0.1), 0, (float(i+1), 0.1)) for i in range(5)]

    def test_fixed_probe_and_native_gradient(self):
        probe = FrozenBellmanProbe(NativeStub(), self.online, self.target,
                                   self.rows, gamma=0.9)
        self.assertEqual(probe.count, 5)
        self.online.calls.clear()
        values = probe.measure(self.online)
        self.assertAlmostEqual(values["gradient_norm"], 5.0)
        self.assertAlmostEqual(values["heldout_td_rmse"], 1.0)
        self.assertEqual(values["probe_loss"], 0.125)
        self.assertNotEqual(values["gradient_norm"], values["heldout_td_rmse"])
        self.assertEqual(self.online.calls.count("loss_gradient"), 1)
        self.assertEqual(values["greedy_action0_fraction"], 0.0)
        self.assertEqual(values["q_gap_mean"], 2.0)
        self.assertEqual(values["greedy_actions"], (1,) * 5)

    def test_small_bank_and_invalid_gamma(self):
        with self.assertRaises(ValueError):
            FrozenBellmanProbe(NativeStub(), self.online, self.target, self.rows[:3])
        with self.assertRaises(ValueError):
            FrozenBellmanProbe(NativeStub(), self.online, self.target, self.rows,
                               gamma=math.nan)

    def test_native_rl_m01_integration_when_available(self):
        missing = [name for name in ("vmar_mlp_rl", "vmar_ml")
                   if importlib.util.find_spec(name) is None]
        if missing:
            self.skipTest("optional integration dependencies unavailable: " + ", ".join(missing))
        import importlib.util as util
        script = Path(__file__).resolve().parents[2] / "examples/python/03_fitted_q_adtr_f5.py"
        spec = util.spec_from_file_location("adtr_f5_example", script)
        module = util.module_from_spec(spec)
        spec.loader.exec_module(module)
        with tempfile.TemporaryDirectory() as folder:
            manifest = module.run_study(Path(folder), seeds=(21,), updates=5)
            self.assertEqual(manifest["total_observations"], 12)
            self.assertEqual(manifest["native_results"], 104)
            self.assertTrue((Path(folder) / "monitor_f5.csv").is_file())


if __name__ == "__main__":
    unittest.main()
