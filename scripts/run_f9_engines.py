import argparse, pathlib as P, subprocess as S, os, hashlib, json, csv
p=argparse.ArgumentParser();p.add_argument('build');p.add_argument('engines',help='folder containing vMAR, vMAR.MLP, vMAR.ML, vMAR.MLP.RL, vMAR.EQUDIF');p.add_argument('prototypes');a=p.parse_args()
root=P.Path(__file__).resolve().parents[1]; build=P.Path(a.build).resolve(); e=P.Path(a.engines).resolve(); proto=P.Path(a.prototypes).resolve(); out=root/'evidencia/F9/local';out.mkdir(parents=True,exist_ok=True); os.environ['LC_ALL']='C'
core=e/'vMAR';mlp=e/'vMAR.MLP';ml=e/'vMAR.ML';rl=e/'vMAR.MLP.RL';eq=e/'vMAR.EQUDIF'
def src(d,names):return [d/'src'/f'{n}.c' for n in names.split()]
c=src(core,'vmar_core vmar_state_layout vmar_neuron vmar_memory vmar_control vmar_custom_activation vmar_adaptive_control vmar_regime vmar_trace vmar_network vmar_network_system vmar_network_mechanism');m=src(mlp,'mlp dynamics training recovery');l=src(ml,'status trace metrics regimes frontier base evaluation ffi meta_control meta_execution');r=src(rl/'C23','rl_public')+src(rl/'g11r_examples','rl rl_episode')+[rl/'g11r_examples/adapters/rl_mlp.c'];q=src(eq,'expression problem solver ffi');t=src(proto,'prototypes calibration incremental recalibration')
probes=[('core',[core],c),('mlp_ml',[core,mlp,ml],c+m+l),('rl',[core,mlp,rl/'C23',rl/'g11r_examples'],c+m+r),('equdif',[eq],q),('prototypes',[proto],t)]
manifest={}; allrows=b''
for name,incs,sources in probes:
 probe=root/'adapters/f9'/f'{name}.c'; exe=out/f'probe_{name}'; command=[os.environ.get('CC','clang'),'-std=c2x','-O2',*[f'-I{x}/include' for x in incs],str(probe),*map(str,sources),'-lm','-o',str(exe)]
 S.run(command,check=True); data=S.check_output([str(exe)]); (out/f'{name}.tsv').write_bytes(data); allrows+=data
 files=[probe,root/'adapters/f9/probe_common.h',*sources,*[h for d in incs for folder in ('include','src') for h in sorted((d/folder).rglob('*.h'))]]
 def key(f):
  for prefix,base in [('ADTR',root),('engines',e),('prototypes',proto)]:
   if f.is_relative_to(base):return prefix+'/'+str(f.relative_to(base))
  raise ValueError(f)
 manifest[name]={'rows':len(data.splitlines()),'sha256':hashlib.sha256(data).hexdigest(),'sources':{key(f):hashlib.sha256(f.read_bytes()).hexdigest() for f in files}}
baseline=root/'evidencia/F9/archived/producer_manifest.json'
if baseline.exists():
 expected=json.loads(baseline.read_text())
 for name in manifest:
  if manifest[name]['sources']!=expected[name]['sources']:raise SystemExit('F9 producer source mismatch: '+name+'; use the audited engine snapshots')
(out/'native.tsv').write_bytes(allrows);(out/'producer_manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
S.run([str(build/'adtr_f9_capture'),str(out/'native.tsv'),str(out/'native.adtrar'),str(out/'recovered.tsv')],check=True)
S.run([str(build/'adtr_f9_capture'),str(out/'mlp_ml.tsv'),str(out/'mlp_ml.adtrar'),str(out/'mlp_ml_recovered.tsv')],check=True)
log=S.check_output([str(build/'adtr_f9_intermotor'),str(out/'mlp_ml.adtrar'),str(out/'mlp_ml.adtrnw'),str(out/'mlp_ml_network.tsv')]);(out/'intermotor.log').write_bytes(log);print(log.decode(),end='')
S.run(['python3',str(root/'scripts/check_f9_reference.py'),str(out)],check=True)
