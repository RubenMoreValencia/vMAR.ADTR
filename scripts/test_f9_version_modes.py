"""Controlled source variants; never change the pinned snapshot or motor workspace."""
import pathlib as P, sys, tempfile, shutil, subprocess as S, json, os
root=P.Path(__file__).resolve().parents[1];build=P.Path(sys.argv[1]).resolve();tag=sys.argv[2] if len(sys.argv)>2 else 'version-gates';runner=root/'scripts/run_f9_final.py';out=root/'evidencia/F9_Final/runs';snap=root/'reproducibility/vMAR_F9_Auditados'
def invoke(mode,id,e,p,ok):
 cmd=[sys.executable,str(runner),str(build),id,'--mode',mode,'--engines',str(e),'--prototypes',str(p)];r=S.run(cmd,text=True,capture_output=True);print(r.stdout,end='');print(r.stderr,end='');assert (r.returncode==0)==ok;return r
with tempfile.TemporaryDirectory() as td:
 t=P.Path(td)/'variant';shutil.copytree(snap,t);e=t/'engines';p=t/'prototypes'
 # A comment-only variant changes source identity, not the native algorithm.
 f=p/'src/prototypes.c';original=f.read_bytes();f.write_bytes(original+b'\n/* ADTR-F9-Final controlled source-identity variant: no algorithm change. */\n')
 id=tag+'-strict-reject';r=invoke('strict_replay_v1',id,e,p,False);assert 'source mismatch' in r.stderr and not (out/id).exists()
 for profile,suffix in [('versioned_experiment_v1','versioned'),('contract_compatible_v1','compatible')]:
  id=tag+'-'+suffix;invoke(profile,id,e,p,True);m=json.loads((out/id/'receipt.json').read_text());assert not m['producers']['prototypes']['source_match'] and m['status']=='protocol_pass'
 # Perturb a real RK4 implementation in the temporary copy to test numerical rejection.
 f=e/'vMAR/src/vmar_core.c';b=f.read_bytes();old=b'(k1[i] + 2.0 * k2[i] + 2.0 * k3[i] + k4[i]) / 6.0';assert old in b;f.write_bytes(b.replace(old,old.replace(b'/ 6.0',b'/ 7.0'),1))
 id=tag+'-incompatible';invoke('contract_compatible_v1',id,e,p,False);assert json.loads((out/id/'receipt.json').read_text())['status']=='failed'
 f.write_bytes(b);(p/'src/prototypes.c').write_bytes(original)
 id=tag+'-missing';r=invoke('strict_replay_v1',id,e,t/'missing',False);assert 'Missing sources' in r.stderr and not (out/id).exists()
 r=invoke('versioned_experiment_v1',tag+'-versioned',e,p,False);assert 'already exists' in r.stderr
print('ADTR-F9-Final version gates 6/6 PASS (strict rejection, two scoped accepts, numerical rejection, missing source, duplicate run id)')
