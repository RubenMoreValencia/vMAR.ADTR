"""Independent Python reference for canonical binary format and trace intervals.
Run from project root: python3 scripts/check_f7_final_reference.py build-f7-final/test_trajectory_archive
"""
import csv, math, hashlib, pathlib, struct, subprocess, sys, tempfile
exe=pathlib.Path(sys.argv[1]).resolve()
# Fixture expectations derived from specified counts, never from C output.
def expected(case, lo, hi):
    applicable=[i for i in range(6) if lo[i] is not None]
    L=sum(lo[i] for i in applicable)/len(applicable)
    U=sum(hi[i] for i in applicable)/len(applicable)
    n=sum(lo[i]==hi[i] for i in applicable)
    result={f'{k}{i}': (float('nan') if v[i] is None else v[i]) for k,v in [('l',lo),('u',hi)] for i in range(6)}
    return dict(case=case,**result,lower=L,upper=U,coverage=n/len(applicable),applicable=len(applicable),identified=n,maturity_lower=(L+1.3)/6,maturity_upper=(U+1.3)/6)
base=[3/4,2/3,1/3,3/4,1/4,0]; upper=[3/4,2/3,2/3,3/4,1/4,1]
def last(x,v): return x[:5]+[v]
refs=[expected('partial',base,upper),expected('recovered',last(base,1),upper),expected('different',base,last(upper,0)),expected('not_required',[.75,None,None,.75,.25,1],[.75,None,None,.75,.25,1]),expected('declared_only',[1,1,0,1,1,1],[1]*6),expected('declared_no_recovery',[1,1,0,1,1,0],[1]*6),expected('all_verified',[1]*6,[1]*6),expected('verified_no_recovery',[1,1,1,1,1,0],[1]*6)]
actual=list(csv.DictReader(subprocess.check_output([str(exe),'--csv'],text=True).splitlines()))
assert [r['case'] for r in actual]==[r['case'] for r in refs]
count=0
for a,r in zip(actual,refs):
    assert a.keys()==r.keys()
    for key in r.keys()-{'case'}:
        x=float(a[key]); y=r[key]; assert (math.isnan(x) and math.isnan(y)) or math.isclose(x,y,rel_tol=1e-12,abs_tol=1e-12),(r['case'],key,x,y)
        count+=1
print(f'F7-Final trace/maturity independent Python: {count}/{count} PASS ({len(refs)} scenarios)')
# Independently construct the expected complete bytes from the declared fixture.
sha=hashlib.sha256(b'abc').hexdigest()
def u(x): return struct.pack('>Q',x)
def d(x): return struct.pack('>d',x)
def s(x):
    x=x.encode();return u(len(x))+x
def row(id,point='p',kind=0,coordkind=0,coord=2.5,label='',unit='m',v=(.25,-0.),source='engine',artifact='a.bin',reason='evidence',digest=sha,cu='s',policy=0,parents=()):
    fields=[id,'demo',point,'obj','run','observed','vector','state','measure','numeric',label,'xy',unit,source,'api',artifact,reason,digest]
    return u(kind)+u(coordkind)+d(coord)+b''.join(map(s,fields))+s(cu)+u(policy)+u(len(v))+b''.join(map(d,v))+u(len(parents))+b''.join(map(s,parents))
def event(id,ctx,data): return s(id)+s('auditor')+s(ctx)+u(len(data))+data
payload=b'ADTRAR01'+u(4)+u(4)+row('a')+row('b',coord=3,parents=('a',))+row('c',coord=4,source='',artifact='',reason='',digest='',unit='cm')+row('d',point='q',kind=1,coordkind=3,coord=0,label='revision',v=(.25,),cu='',policy=1)+event('a','first',b'abc')+event('a','second',b'bad')+event('a','third',b'abc')+event('b','only',b'bad')
def seal(x): return x+hashlib.sha256(x).hexdigest().encode()
with tempfile.TemporaryDirectory() as tmp:
    p=pathlib.Path(tmp)/'archive.bin';subprocess.run([str(exe),'--snapshot',str(p)],check=True)
    assert p.read_bytes()==seal(payload),'canonical binary differs from independent construction'
    assert subprocess.run([str(exe),'--read',str(p)]).returncode==0
    print('F7-Final canonical binary: complete byte-for-byte PASS')
    variants=[b'',seal(payload)[:-1],seal(payload)+b'X',b'X'+seal(payload)[1:],seal(b'INVALID!'+payload[8:]),seal(payload[:8]+u(10001)+payload[16:]),seal(payload[:24]+u(99)+payload[32:]),seal(payload+b'extra'),seal(payload[:24+16]+d(float('nan'))+payload[48:]),seal(payload[:24+24]+u(65537)+payload[56:])]
    for i,x in enumerate(variants):
        p.write_bytes(x);assert subprocess.run([str(exe),'--read',str(p)]).returncode==1,i
    print(f'F7-Final malformed/corrupt archive rejection: {len(variants)}/{len(variants)} PASS')
