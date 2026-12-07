"""Extract only audited C23 files from the two original user archives."""
import pathlib as P, zipfile, sys, json, hashlib
if len(sys.argv)!=4:raise SystemExit('usage: extract_f9_sources.py vMAR_Proyecto.zip vMAR.Prototypes.zip output_directory')
root=P.Path(__file__).resolve().parents[1];out=P.Path(sys.argv[3]).resolve();a=zipfile.ZipFile(sys.argv[1]);b=zipfile.ZipFile(sys.argv[2]);manifest=json.loads((root/'evidencia/F9/archived/producer_manifest.json').read_text());count=0
files={k:v for m in manifest.values() for k,v in m['sources'].items() if not k.startswith('ADTR/')}
for key,h in sorted(files.items()):
 prefix,rel=key.split('/',1);p=P.PurePosixPath(rel)
 if p.is_absolute() or '..' in p.parts:raise ValueError(key)
 if prefix=='engines': data=a.read('vMAR_Proyecto/'+rel)
 elif prefix=='prototypes': data=b.read('vMAR.Prototypes/'+rel)
 else:raise ValueError(key)
 if hashlib.sha256(data).hexdigest()!=h:raise ValueError('source mismatch '+key)
 dest=out/prefix/rel;dest.parent.mkdir(parents=True,exist_ok=True);dest.write_bytes(data);count+=1
print(f'F9 audited engine sources: {count} files verified')
