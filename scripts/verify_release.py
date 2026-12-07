"""Verify the frozen distribution before build or publication; local outputs may coexist."""
import argparse
import hashlib
from pathlib import Path

root = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--manifest', default='MANIFEST_F10_FINAL_SHA256.txt')
a = p.parse_args()
manifest = root / a.manifest
if not manifest.is_file():
    raise SystemExit(f'Missing manifest: {manifest}')
seen = set()
for line in manifest.read_text(encoding='utf-8').splitlines():
    digest, sep, name = line.partition('  ')
    rel = Path(name)
    if not sep or len(digest) != 64 or any(c not in '0123456789abcdef' for c in digest) or rel.is_absolute() or '..' in rel.parts or name in seen:
        raise SystemExit(f'Invalid manifest entry: {line}')
    seen.add(name)
    f = root / rel
    if not f.is_file() or f.is_symlink() or hashlib.sha256(f.read_bytes()).hexdigest() != digest:
        raise SystemExit(f'Integrity mismatch: {name}')
if not seen:
    raise SystemExit('Empty manifest')
print(f'ADTR-F10-Final release integrity: {len(seen)}/{len(seen)} PASS')
