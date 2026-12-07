"""Full historical regression, fresh pinned native production and scoped union."""
import sys, pathlib as P, subprocess as S, os, re
root=P.Path(__file__).resolve().parents[1];os.chdir(root)
if len(sys.argv)!=3:raise SystemExit('usage: validate_f9_final.py build_directory run_id')
build=P.Path(sys.argv[1]).resolve();run_id=sys.argv[2]
if not re.fullmatch(r"[A-Za-z0-9_-]{1,64}",run_id):raise SystemExit("invalid run_id")
for path in ('runs','extended'):
 if (root/'evidencia/F9_Final'/path/run_id).exists():raise SystemExit('Run id already exists; select a new one')
for args in [('scripts/validate_f9.py',build),('scripts/run_f9_final.py',build,run_id),('scripts/run_f9_extended.py',build,run_id)]:S.run([sys.executable,*map(str,args)],check=True)
print('ADTR-F9-Final regression, pinned native execution, extended experiments and scoped integration PASS')
