import os
from pathlib import Path
import tempfile
import unittest
import subprocess
from vmar_adtr import ScientificConsumer

ROOT = Path(__file__).resolve().parents[2]
FIXTURE = ROOT/'evidencia/F9_Final/extended/linux-final'
REFS = ['controlled','forced_rollout','meta_adaptive','xy_v1']
FUNCS = 'loss gradient_norm energy_proxy state q_scores action next_state reward theta meta_event eta_proposed eta_applied centroid calibration query decision'.split()

@unittest.skipUnless(os.getenv('VMAR_ADTR_INSPECT'), 'set VMAR_ADTR_INSPECT to built or installed consumer')
class ScientificTests(unittest.TestCase):
    def setUp(self): self.c = ScientificConsumer()
    def test_archive(self):
        p=FIXTURE/'equdif_rl.adtrar';s=self.c.archive_summary(p,p)
        self.assertEqual((s['records'],s['edges'],s['T_lower'],s['T_upper']),(285,48,1,1))
        self.assertIn('generalized_trajectory_v1',self.c.archive_records(p))
    def test_network(self):
        p=FIXTURE/'ecosystem.adtrnw';s=self.c.network_summary(p)
        self.assertEqual((s['archives'],s['nodes'],s['relations'],s['evidence']),(4,210,198,566))
        self.assertIn('relational_network_v1',self.c.network_records(p))
        m=self.c.network_maturity(p,REFS,FUNCS,p)
        self.assertAlmostEqual(m['I_lower'],49/144);self.assertAlmostEqual(m['I_upper'],97/144)
        with self.assertRaises(ValueError): self.c.network_maturity(p,REFS+REFS,FUNCS)
    def test_invalid(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'invalid file.adtrnw';p.write_bytes(b'invalid')
            with self.assertRaises(subprocess.CalledProcessError): self.c.network_summary(p)
            with self.assertRaises(subprocess.CalledProcessError): self.c.archive_summary(p)
