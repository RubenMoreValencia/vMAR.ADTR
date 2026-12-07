"""Regression plus replay of archived real engine observations, not retraining."""
import pathlib as P, subprocess as S, sys, os, shutil
root=P.Path(__file__).resolve().parents[1];os.chdir(root);build=(root/(sys.argv[1] if len(sys.argv)>1 else 'build-f9')).resolve()
out=root/'evidencia/F9/local';out.mkdir(parents=True,exist_ok=True);base=root/'evidencia/F9/archived'
def run(*args,**kw): S.run([str(x) for x in args],check=True,**kw)
run(sys.executable,'scripts/validate_f8_final.py',build)
for name in ('native.tsv','mlp_ml.tsv'):shutil.copyfile(base/name,out/name)
run(build/'adtr_f9_capture',out/'native.tsv',out/'native.adtrar',out/'recovered.tsv')
run(build/'adtr_f9_capture',out/'mlp_ml.tsv',out/'mlp_ml.adtrar',out/'mlp_ml_recovered.tsv')
log=S.check_output([str(build/'adtr_f9_intermotor'),str(out/'mlp_ml.adtrar'),str(out/'mlp_ml.adtrnw'),str(out/'mlp_ml_network.tsv')]);(out/'intermotor.log').write_bytes(log);print(log.decode(),end='')
run(sys.executable,'scripts/check_f9_reference.py',out)
print('ADTR-F9 archived native producer replay and F2-F8 regression PASS')
