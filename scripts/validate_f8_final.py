import pathlib, subprocess, sys, os
root=pathlib.Path(__file__).resolve().parents[1];os.chdir(root)
build=(root/(sys.argv[1] if len(sys.argv)>1 else 'build-f8-final')).resolve()
local=root/'evidencia/F8_Final/local';local.mkdir(parents=True,exist_ok=True)
subprocess.run([sys.executable,'scripts/validate_f8.py',str(build)],check=True)
subprocess.run([sys.executable,'scripts/check_f8_final_reference.py',str(build/'test_network_science')],check=True)
with (local/'science.csv').open('w') as f: subprocess.run([str(build/'test_network_science'),'--snapshot',str(local/'fixture.adtrnw')],stdout=f,check=True)
print('ADTR-F8-Final regression and independent Python gates PASS')
