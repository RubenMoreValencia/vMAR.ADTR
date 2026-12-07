"""Isolated, version-aware execution of the frozen F9 consumer protocol.
Never overwrites historical evidence; compatibility is scoped to tested protocol.
"""
import argparse, hashlib, json, os, pathlib as P, platform, subprocess as S, sys
p=argparse.ArgumentParser();p.add_argument('build');p.add_argument('run_id');p.add_argument('--mode',choices=['strict_replay_v1','versioned_experiment_v1','contract_compatible_v1'],default='strict_replay_v1');p.add_argument('--engines');p.add_argument('--prototypes');a=p.parse_args()
root=P.Path(__file__).resolve().parents[1];snap=root/'reproducibility/vMAR_F9_Auditados';e=P.Path(a.engines or snap/'engines').resolve();proto=P.Path(a.prototypes or snap/'prototypes').resolve();build=P.Path(a.build).resolve()
if not a.run_id or len(a.run_id)>64 or any(c not in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-' for c in a.run_id):p.error('invalid run_id')
base=json.loads((root/'evidencia/F9/archived/producer_manifest.json').read_text());out=root/'evidencia/F9_Final/runs'/a.run_id
if out.exists():p.error('run_id already exists; use a new identity')
cc=os.environ.get('CC','clang'); os.environ['LC_ALL']='C'; os.environ.pop('PYTHONOPTIMIZE',None)
incs={'core':[e/'vMAR'],'mlp_ml':[e/'vMAR',e/'vMAR.MLP',e/'vMAR.ML'],'rl':[e/'vMAR',e/'vMAR.MLP',e/'vMAR.MLP.RL/C23',e/'vMAR.MLP.RL/g11r_examples'],'equdif':[e/'vMAR.EQUDIF'],'prototypes':[proto]}
def sha(b):return hashlib.sha256(b).hexdigest()
def path(k):
 prefix,rel=k.split('/',1);return {'ADTR':root,'engines':e,'prototypes':proto}[prefix]/rel
def key(f):
 if f.is_relative_to(root/'adapters/f9'):return 'ADTR/'+f.relative_to(root).as_posix()
 for prefix,d in [('prototypes',proto),('engines',e)]:
  if f.is_relative_to(d):return prefix+'/'+f.relative_to(d).as_posix()
 raise ValueError(f)
manifest={};jobs={}
for name,m in base.items():
 sources=[path(k) for k in m['sources'] if k.endswith('.c')];files={path(k) for k in m['sources']}
 for d in incs[name]:
  for folder in ('include','src'):files.update((d/folder).rglob('*.h'))
 missing=[str(f) for f in files if not f.is_file()]
 if missing:raise SystemExit('Missing sources (before compilation): '+', '.join(missing))
 hashes={key(f):sha(f.read_bytes()) for f in sorted(files)}
 if a.mode=='strict_replay_v1' and hashes!=m['sources']:raise SystemExit('strict replay source mismatch: '+name)
 manifest[name]={'sources':hashes,'fingerprint':sha(json.dumps(hashes,sort_keys=True,separators=(',',':')).encode()),'source_match':hashes==m['sources']};jobs[name]=sources
out.mkdir(parents=True);receipt={'profile':a.mode,'run_id':a.run_id,'status':'started','platform':platform.platform(),'compiler':S.check_output([cc,'--version'],text=True),'producers':manifest,'protocol':'F9 controlled scalar consumer v1'}
def save(): (out/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
save()
try:
 allrows=b''
 for name,sources in jobs.items():
  exe=out/f'probe_{name}';cmd=[cc,'-std=c2x','-O2',*[f'-I{d}/include' for d in incs[name]],*map(str,sources),'-lm','-o',str(exe)];manifest[name]['command']=cmd;save();S.run(cmd,check=True)
  manifest[name]['binary_sha256']=sha(exe.read_bytes());data=S.check_output([str(exe)]);(out/f'{name}.raw.tsv').write_bytes(data);manifest[name]['raw_sha256']=sha(data)
  # Preserve reported version and bind the concrete producer dependency fingerprint.
  rows=[]
  for line in data.decode().splitlines():
   r=line.split('\t');assert len(r)==15;r[1]+='@'+manifest[name]['fingerprint'];r[2]=a.run_id;rows.append('\t'.join(r)+'\n')
  normalized=''.join(rows).encode();(out/f'{name}.tsv').write_bytes(normalized);allrows+=normalized;manifest[name]['capture_sha256']=sha(normalized);manifest[name]['rows']=len(rows)
 (out/'native.tsv').write_bytes(allrows)
 for stem,export in [('native','recovered'),('mlp_ml','mlp_ml_recovered')]:S.run([str(build/'adtr_f9_capture'),str(out/(stem+'.tsv')),str(out/(stem+'.adtrar')),str(out/(export+'.tsv'))],check=True)
 log=S.check_output([str(build/'adtr_f9_intermotor'),str(out/'mlp_ml.adtrar'),str(out/'mlp_ml.adtrnw'),str(out/'mlp_ml_network.tsv')]);(out/'intermotor.log').write_bytes(log);print(log.decode(),end='')
 S.run([sys.executable,str(root/'scripts/check_f9_reference.py'),str(out)],check=True)
 # Detect changes after compilation/capture, including previously enumerated inputs.
 for m in manifest.values():
  if any(sha(path(k).read_bytes())!=h for k,h in m['sources'].items()):raise ValueError('producer source changed during execution')
 receipt['status']='protocol_pass';receipt['compatibility']='tested_F9_protocol_only' if a.mode=='contract_compatible_v1' else 'not_claimed';receipt['artifacts']={f.name:sha(f.read_bytes()) for f in out.iterdir() if f.is_file() and f.name!='receipt.json' and not f.name.startswith('probe_')};save();S.run([sys.executable,str(root/'scripts/check_f9_version_receipt.py'),str(out)],check=True);print('F9-Final '+a.mode+' PASS: '+a.run_id)
except BaseException as exc:
 receipt['status']='failed';receipt['error']=str(exc);save();raise
