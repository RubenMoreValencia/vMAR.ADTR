"""Read-only F10 scientific consumer; native calculations via installed CLI."""
from __future__ import annotations
import os
import subprocess
from pathlib import Path


class ScientificConsumer:
    """No inference or duplicated mathematics; executable is supplied by CMake."""
    def __init__(self, executable=None):
        self.executable = str(executable or os.environ.get('VMAR_ADTR_INSPECT', 'adtr_inspect'))
        if self._run('profile').strip() != 'scientific_consumer_v1':
            raise RuntimeError('Incompatible scientific consumer profile')

    def _run(self, *args):
        return subprocess.run([self.executable, *map(str, args)], check=True,
                              capture_output=True, text=True, encoding='utf-8').stdout

    @staticmethod
    def _summary(text):
        return {key: float(value) if any(c in value.lower() for c in '.enai') else int(value)
                for key, value in (line.split('\t', 1) for line in text.splitlines())}

    @staticmethod
    def _universe(labels):
        if isinstance(labels, str):
            raise ValueError('Expected a sequence of labels, not a string')
        labels = list(labels)
        if not labels or len(labels) > 256 or len(set(labels)) != len(labels) or any(not isinstance(x, str) or not x or ',' in x or any(ord(c)<32 for c in x) for x in labels):
            raise ValueError('Universe must have 1–256 unique nonempty labels without commas or controls')
        return ','.join(labels)

    def archive_summary(self, path, recovered=None):
        return self._summary(self._run('archive-summary', Path(path), *([] if recovered is None else [Path(recovered)])))

    def archive_records(self, path):
        return self._run('archive-records', Path(path))

    def network_summary(self, path):
        return self._summary(self._run('network-summary', Path(path)))

    def network_records(self, path):
        return self._run('network-records', Path(path))

    def network_maturity(self, path, references, functions, recovered=None):
        """Explicit universes; equal weights; ED/RM unknown. Native C API supports more."""
        return self._summary(self._run('network-maturity', Path(path), self._universe(references), self._universe(functions), *([] if recovered is None else [Path(recovered)])))
