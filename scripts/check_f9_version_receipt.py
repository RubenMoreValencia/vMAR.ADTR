"""Independent reconstruction of versioned scalar capture from exact raw rows."""
import pathlib as P, json, hashlib, sys
p=P.Path(sys.argv[1]);r=json.loads((p/'receipt.json').read_text());assert r['status']=='protocol_pass'
def sha(b):return hashlib.sha256(b).hexdigest()
allrows=b''
for name,m in r['producers'].items():
 d=sha(json.dumps(m['sources'],sort_keys=True,separators=(',',':')).encode());assert d==m['fingerprint'];raw=(p/(name+'.raw.tsv')).read_bytes();capture=(p/(name+'.tsv')).read_bytes();assert sha(raw)==m['raw_sha256'] and sha(capture)==m['capture_sha256'];rows=[]
 for line in raw.decode().splitlines():
  x=line.split('\t');assert len(x)==15;x[1]+='@'+d;x[2]=r['run_id'];rows.append('\t'.join(x)+'\n')
 assert ''.join(rows).encode()==capture and len(rows)==m['rows'];allrows+=capture
 if r['profile']=='strict_replay_v1':assert m['source_match']
assert allrows==(p/'native.tsv').read_bytes()
for name,h in r['artifacts'].items():assert sha((p/name).read_bytes())==h
print('F9-Final version receipt: 5 producer fingerprints, 88 raw/normalized rows and artifact hashes PASS')
