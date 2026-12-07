"""Compile optional, strictly pinned consumers of actual engine APIs.
Experimental design is defined in adapters/f9_final, not ADTR core.
"""
import argparse, hashlib, json, os, pathlib as P, subprocess as S, sys, platform
p=argparse.ArgumentParser();p.add_argument('build');p.add_argument('run_id');p.add_argument('--strict-run',help='validated strict replay run id (default: same run_id)');a=p.parse_args();root=P.Path(__file__).resolve().parents[1];build=P.Path(a.build).resolve();snap=root/'reproducibility/vMAR_F9_Auditados'
if not a.run_id or len(a.run_id)>64 or any(c not in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-' for c in a.run_id):p.error('invalid run_id')
out=root/'evidencia/F9_Final/extended'/a.run_id
if out.exists():p.error('run_id already exists')
base=json.loads((root/'evidencia/F9/archived/producer_manifest.json').read_text());cc=os.environ.get('CC','clang');os.environ['LC_ALL']='C';os.environ.pop('PYTHONOPTIMIZE',None)
def sha(b):return hashlib.sha256(b).hexdigest()
# Verify all 81 pinned engine files before any compile.
files={k:h for m in base.values() for k,h in m['sources'].items() if not k.startswith('ADTR/')}
for k,h in files.items():
 f=snap/k
 if not f.is_file() or sha(f.read_bytes())!=h:raise SystemExit('Pinned engine source mismatch: '+k)
actual={f.relative_to(snap).as_posix() for f in snap.rglob('*') if f.is_file() and f.suffix in ('.c','.h')}
if actual!=set(files):raise SystemExit('Unexpected source/header in pinned snapshot')
strict_id=a.strict_run or a.run_id
if not strict_id or len(strict_id)>64 or any(c not in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-' for c in strict_id):p.error('invalid strict run id')
strict=root/'evidencia/F9_Final/runs'/strict_id
receipt_path=strict/'receipt.json'
if not receipt_path.is_file():raise SystemExit('Run the strict native protocol first')
prior=json.loads(receipt_path.read_text())
if prior['status']!='protocol_pass' or prior['profile']!='strict_replay_v1' or any(not (strict/k).is_file() or sha((strict/k).read_bytes())!=v for k,v in prior['artifacts'].items()):raise SystemExit('Strict native evidence mismatch')
S.run([sys.executable,str(root/'scripts/check_f9_version_receipt.py'),str(strict)],check=True)
S.run([sys.executable,str(root/'scripts/check_f9_reference.py'),str(strict)],check=True)
engine=snap/'engines';adapter=root/'adapters/f9_final';lib=build/'libvmar_adtr.a'
if not lib.is_file():raise SystemExit('Build static ADTR before running')
jobs=[('equdif_rl',['rl','equdif'],[engine/'vMAR',engine/'vMAR.MLP',engine/'vMAR.MLP.RL/C23',engine/'vMAR.MLP.RL/g11r_examples',engine/'vMAR.EQUDIF'],['transitions.csv','training.csv','policy.csv','equdif_rl.adtrar','equdif_rl.tsv']),('prototypes_recal',['prototypes'],[snap/'prototypes'],['centroids.csv','decisions.csv','calibrations.csv','prototypes.adtrar','prototypes.tsv']),('mlp_meta',['mlp_ml'],[engine/'vMAR',engine/'vMAR.MLP',engine/'vMAR.ML'],['meta.csv','meta.adtrar','meta.tsv'])]
out.mkdir(parents=True);receipt={'run_id':a.run_id,'status':'started','compiler':S.check_output([cc,'--version'],text=True),'platform':platform.platform(),'consumers':{},'ADTR_static_library_sha256':sha(lib.read_bytes()),'strict_run':prior['run_id'],'strict_receipt_sha256':sha(receipt_path.read_bytes())}
def save(): (out/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
save()
try:
 for name,groups,incs,outputs in jobs:
  hashes={k:h for group in groups for k,h in base[group]['sources'].items() if not k.startswith('ADTR/')};sources=[snap/k for k in hashes if k.endswith('.c')]
  producer=adapter/(name+'.c');extra=[producer,adapter/'ledger.h'];extra+=list(adapter.glob('fixture*.h')) if name=='prototypes_recal' else []
  hashes.update({str(f.relative_to(root)):sha(f.read_bytes()) for f in extra});digest=sha(json.dumps(hashes,sort_keys=True,separators=(',',':')).encode());exe=out/('probe_'+name);cmd=[cc,'-std=c2x','-O2','-I'+str(root/'include'),*[f'-I{d}/include' for d in incs],str(producer),*map(str,sources),str(lib),'-lm','-o',str(exe)];receipt['consumers'][name]={'sources':hashes,'fingerprint':digest,'command':cmd};save();S.run(cmd,check=True);receipt['consumers'][name]['binary_sha256']=sha(exe.read_bytes());S.run([str(exe),digest,a.run_id,*[str(out/f) for f in outputs]],check=True)
 S.run([sys.executable,str(root/'scripts/check_f9_extended.py'),str(out)],check=True)
 exe=out/'probe_ecosystem';producer=adapter/'ecosystem.c';cmd=[cc,'-std=c2x','-O2','-I'+str(root/'include'),str(producer),str(lib),'-lm','-o',str(exe)];receipt['ecosystem_consumer']={'source_sha256':sha(producer.read_bytes()),'command':cmd};save();S.run(cmd,check=True);receipt['ecosystem_consumer']['binary_sha256']=sha(exe.read_bytes())
 S.run([str(exe),str(strict/'mlp_ml.adtrar'),*[str(out/f) for f in ('equdif_rl.adtrar','meta.adtrar','prototypes.adtrar','ecosystem.adtrnw','ecosystem.tsv','ecosystem.csv')]],check=True)
 S.run([sys.executable,str(root/'scripts/check_f9_ecosystem.py'),str(out),str(strict)],check=True)
 receipt['status']='protocol_pass';receipt['artifacts']={f.name:sha(f.read_bytes()) for f in out.iterdir() if f.is_file() and f.name!='receipt.json' and not f.name.startswith('probe_')};save();print('F9-Final extended native protocol PASS: '+a.run_id)
except BaseException as exc:receipt['status']='failed';receipt['error']=str(exc);save();raise
