"""Regression: partial optional installations must be explicit skips, not errors."""
import unittest
from unittest.mock import patch
import test_rl_probe

class OptionalDependencyGate(unittest.TestCase):
    def test_partial_installations(self):
        for missing in (("vmar_ml",), ("vmar_mlp_rl",), ("vmar_ml", "vmar_mlp_rl")):
            with self.subTest(missing=missing):
                with patch("importlib.util.find_spec", side_effect=lambda name: None if name in missing else object()):
                    case = test_rl_probe.F5ProbeContracts("test_native_rl_m01_integration_when_available")
                    with self.assertRaises(unittest.SkipTest) as exc:
                        case.test_native_rl_m01_integration_when_available()
                    for name in missing:
                        self.assertIn(name, str(exc.exception))
