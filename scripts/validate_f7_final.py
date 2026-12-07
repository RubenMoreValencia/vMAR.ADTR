"""Reproduce native scientific/regression evidence (no engine retraining).
Usage: python3 scripts/validate_f7_final.py build-f7-final
Run from project root; writes evidence under evidencia/F7_Final/local.
"""
import csv, math, os, pathlib, subprocess, sys
root=pathlib.Path(__file__).resolve().parents[1]; os.chdir(root)
build=(root/(sys.argv[1] if len(sys.argv)>1 else 'build-f7-final')).resolve()
lib=build/('libvmar_adtr.dylib' if sys.platform=='darwin' else 'libvmar_adtr.so')
e=root/'evidencia'/'F7_Final'/'local';e.mkdir(parents=True,exist_ok=True)
def run(args, **kw): subprocess.run([str(x) for x in args],check=True,**kw)
def capture(exe,filename,*args):
    with (e/filename).open('w') as f: run([build/exe,*args],stdout=f)
for phase in ('F2','F3'):
    capture('emit_adtr_'+phase.lower(),f'C23_{phase}_reemitido.csv')
    (e/f'R_{phase}_referencia_archivada.csv').write_bytes((root/'evidencia'/'F7'/f'R_{phase}_referencia_archivada.csv').read_bytes())
(e/'comparar_F2_F3.py').write_bytes((root/'evidencia'/'F7'/'comparar_F2_F3.py').read_bytes())
run([sys.executable,e/'comparar_F2_F3.py'])
env=dict(os.environ,PYTHONPATH=str(root/'python/src'),VMAR_ADTR_LIBRARY_PATH=str(lib));run([sys.executable,'scripts/replay_f4_f5.py'],env=env)
for exe,file in [('test_maturity','historical.csv'),('test_maturity_science','science.csv'),('test_trajectory','trajectory.csv')]:
    capture(exe,file,'--csv')
    with (e/file).open() as f: a=list(csv.DictReader(f))
    with (root/'evidencia'/'F7'/file).open() as f: b=list(csv.DictReader(f))
    assert len(a)==len(b)
    for x,y in zip(a,b):
        assert x.keys()==y.keys()
        for k in x:
            if x[k]==y[k]: continue
            try: m,n=float(x[k]),float(y[k])
            except ValueError: raise AssertionError((file,k,x[k],y[k]))
            assert (math.isnan(m) and math.isnan(n)) or math.isclose(m,n,rel_tol=1e-10,abs_tol=1e-12),(file,k,m,n)
    print(f'{file}: {len(a)}/{len(b)} archived rows agree',flush=True)
run([sys.executable,'scripts/check_f7_reference.py',build/'test_trajectory',lib]);run([sys.executable,'scripts/check_f7_final_reference.py',build/'test_trajectory_archive'])
capture('test_trajectory_archive','trace.csv','--csv');run([build/'test_trajectory_archive','--snapshot',e/'fixture.adtrar'])
print('ADTR-F7-Final native regression and independent Python gates PASS',flush=True)
