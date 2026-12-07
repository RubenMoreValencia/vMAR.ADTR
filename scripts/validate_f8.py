"""Run all F7-Final gates and independent F8 reference, preserve local outputs."""
import pathlib, subprocess, sys, os
root=pathlib.Path(__file__).resolve().parents[1];os.chdir(root)
build=(root/(sys.argv[1] if len(sys.argv)>1 else 'build-f8')).resolve()
local=root/'evidencia/F8/local';local.mkdir(parents=True,exist_ok=True)
subprocess.run(['ctest','--test-dir',str(build),'--output-on-failure'],check=True)
subprocess.run([sys.executable,'scripts/validate_f7_final.py',str(build)],check=True)
subprocess.run([sys.executable,'scripts/check_f8_reference.py',str(build/'test_relational_network')],check=True)
for flag,name in [('--csv','network.csv'),('--tsv','network.tsv')]:
    with (local/name).open('w') as f: subprocess.run([str(build/'test_relational_network'),flag],stdout=f,check=True)
print('ADTR-F8 regression and independent Python gates PASS')
