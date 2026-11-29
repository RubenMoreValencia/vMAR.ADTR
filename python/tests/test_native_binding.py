"""vMAR.ADTR F4 native bindings: ownership, ABI, parity, and M01 integration."""

import math
import os
import unittest

from vmar_adtr import NativeLibrary, Sample, VmarADTRError, analyze, from_vmar_ml_trace


FIXTURE = (
    Sample(1, .120, .90, .10), Sample(2, .080, .65, .10),
    Sample(3, .050, .40, .08), Sample(4, .030, .22, .08),
    Sample(5, .020, .10, .05),
)


class NativeBindings(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.native = NativeLibrary()

    def _analyze(self, states=FIXTURE):
        return analyze(states, run_id="f4-native-test", variable_id="loss",
                       dataset_id="adtr-original", source_engine="unit-test",
                       native=self.native)

    def test_01_handshake_features(self):
        self.assertEqual(self.native.lib.vmar_adtr_ffi_abi_version(), 1 << 16)
        self.assertEqual(self.native.lib.vmar_adtr_ffi_features() & 7, 7)

    def test_02_legacy_r_profile_numbers(self):
        with self._analyze() as report:
            self.assertEqual(report.metric("transitions"), 4)
            self.assertEqual(report.metric("pair0.agreement"), 1)
            self.assertTrue(.98 < report.metric("regression_r2") < .99)
            self.assertEqual(report.text("coupling_class"), "acoplamiento_interpretado_fuerte")
            self.assertEqual(report.text("pair1.coordination_class"),
                             "coordinacion_direccional_moderada")

    def test_03_owned_report_independent_of_input(self):
        states = [[s.iteration, s.loss, s.gradient_norm, s.eta] for s in FIXTURE]
        with self._analyze(states) as report:
            before = report.metric("rule_correlation")
            states[0][1] = 200.0
            self.assertEqual(report.metric("rule_correlation"), before)
            self.assertEqual(report.text("run_id"), "f4-native-test")

    def test_04_release_and_invalid_keys(self):
        report = self._analyze()
        report.close()
        self.assertTrue(report.closed)
        report.close()
        with self.assertRaises(RuntimeError):
            report.metric("transitions")
        with self._analyze() as report2:
            with self.assertRaises(VmarADTRError) as exc:
                report2.metric("not_a_metric")
            self.assertEqual(exc.exception.status, 5)

    def test_05_invalid_nonfinite_missing_values(self):
        with self.assertRaises(ValueError):
            self._analyze(FIXTURE[:3])
        malformed = list(FIXTURE)
        malformed[1] = Sample(2, float("nan"), .8, .1)
        with self.assertRaises(ValueError):
            self._analyze(malformed)
        with self.assertRaises(ValueError):
            analyze(FIXTURE, run_id="", variable_id="x", dataset_id="d",
                    source_engine="e", native=self.native)

    def test_06_missing_regression_is_explicit(self):
        flat = (Sample(1, .12, .9, .1), Sample(2, .12, .9, .1),
                Sample(3, .12, .9, .1), Sample(4, .12, .9, .1))
        with self._analyze(flat) as report:
            self.assertTrue(math.isnan(report.metric("regression_r2")))
            self.assertEqual(report.text("dependence_class"),
                             "muestra_insuficiente_para_modelo_estable")

    def test_07_real_vmar_ml_m01_trace(self):
        try:
            from vmar_ml import Trace
        except ImportError:
            self.skipTest("optional vmar-ml Python package not installed")
        with Trace.create(
            run_id="genuine-updates", variable_id="weight", dataset_id="4-observations",
            source_engine="python-gradient-descent", source_revision="F4",
            loss_definition="half-mse", parameter_count=1,
            state_capacity=6, attempt_capacity=5, theta_capture="full",
        ) as trace:
            theta, learning_rate = 0.25, 0.2
            for k in range(6):
                error = theta - 2.0
                grad = error * 1.875  # true derivative for x=[.5,1,1.5,2]
                loss = error * error * .9375
                trace.append_state(k=k, loss=loss, gradient_norm=abs(grad),
                                   eta=learning_rate, learning_time=float(k),
                                   theta=[theta])
                if k < 5:
                    trace.append_attempt(proposal_id=k+1, base_k=k, attempts=1,
                                         rejected=0, accepted=True,
                                         requested_step=learning_rate,
                                         effective_step=learning_rate)
                    theta -= learning_rate * grad
            trace.seal()
            with from_vmar_ml_trace(trace, native=self.native) as report:
                self.assertEqual(report.metric("transitions"), 5)
                self.assertTrue(report.metric("regression_r2") > .8)
                self.assertEqual(report.text("run_id"), "genuine-updates")

    def test_08_m01_missing_gradient_is_not_imputed(self):
        class State:
            k = 0
            loss = 1.0
            gradient_norm = None
            eta = .1
            learning_time = 0.0
        class Trace:
            sealed = True
            def counts(self): return 5, 0, 0
            def state(self, index): return State()
            def metadata(self, key): return key + "-id"
        with self.assertRaisesRegex(ValueError, "missing gradient_norm"):
            from_vmar_ml_trace(Trace(), native=self.native)


if __name__ == "__main__":
    unittest.main()
