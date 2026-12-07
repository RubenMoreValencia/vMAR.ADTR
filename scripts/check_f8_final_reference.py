"""Independent set-based scientific oracle and bundle structural checks."""
import csv, hashlib, math, pathlib, struct, subprocess, sys, tempfile
exe=pathlib.Path(sys.argv[1]).resolve()
rows=list(csv.DictReader(subprocess.check_output([str(exe)],text=True).splitlines()))
# Fixture declaration independent of C output. 0 unknown, 1 support, 2 refute, 3 conflict.
links=[(0,1,True,'ctx'),(1,2,False,'ctx'),(2,3,True,'ctx'),(0,1,True,'other')]
refs=['observed','learned','learned','observed']; funcs=['measure','classify','measure','control']
states=[[1],[1,0,0],[1,1,2],[3,1,2,1],[3,1,3,1],[3,1,3,1],[3,1,3,1],[3,1,3,1],[3,1,3,1]]
def expected(i):
    s=states[i]; chosen=[(edge,state) for edge,state in zip(links,s) if i not in (5,6) or edge[3]==('ctx' if i==5 else 'other')]
    def metrics(allowed):
        arcs=set(); points=set()
        for (u,v,d,_),state in chosen:
            if state in allowed:
                points.update([u,v]); arcs.add((u,v));
                if not d: arcs.add((v,u))
        return len(arcs),len({refs[p] for p in points})/2,len({funcs[p] for p in points})/3
    a,dr,df=metrics({1}); b,DR,DF=metrics({0,1,3}); st=[state for _,state in chosen]
    tl,tu=(1,1) if i==8 else (5/6,1); risklo,riskhi=(0,1) if i==7 else (.3,.3)
    return dict(scenario=i,relations=len(st),unknown=st.count(0),supported=st.count(1),refuted=st.count(2),conflict=st.count(3),arcs_lower=a,arcs_upper=b,T_lower=tl,T_upper=tu,DR_lower=dr,DR_upper=DR,DF_lower=df,DF_upper=DF,CG_lower=a/12,CG_upper=b/12,I_lower=(tl+dr+df+a/12+.2-riskhi)/6,I_upper=(tu+DR+DF+b/12+.2-risklo)/6)
assert len(rows)==9
for i,row in enumerate(rows):
    ref=expected(i);assert row.keys()==ref.keys()
    for k,v in ref.items(): assert math.isclose(float(row[k]),v,abs_tol=1e-12,rel_tol=1e-12),(i,k,row[k],v)
print('ADTR-F8-Final independent Python: 9 scenarios, 162 fields PASS')
with tempfile.TemporaryDirectory() as td:
    file=pathlib.Path(td)/'fixture.adtrnw';subprocess.run([str(exe),'--snapshot',str(file)],check=True,stdout=subprocess.DEVNULL)
    raw=file.read_bytes(); payload=raw[:-64];assert raw[-64:]==hashlib.sha256(payload).hexdigest().encode();assert payload[:8]==b'ADTRNW01'
    count=struct.unpack_from('>Q',payload,8)[0];assert count==2;pos=16
    def frame():
        global pos
        n=struct.unpack_from('>Q',payload,pos)[0];pos+=8;start=pos;pos+=n;return payload[start:pos],start
    ids=[]
    for i in range(count):
        id_,_=frame();ids.append(id_);a,_=frame();assert a[:8]==b'ADTRAR01' and a[-64:]==hashlib.sha256(a[:-64]).hexdigest().encode()
    assert ids==[b'A',b'B']; t,start=frame();assert pos==len(payload);assert t.startswith(b'profile\trelational_network_v1\n')
    assert sum(line.startswith(b'node\t') for line in t.splitlines())==4
    assert sum(line.startswith(b'relation\t') for line in t.splitlines())==4
    assert sum(line.startswith(b'evidence\t') for line in t.splitlines())==6
    def sign(p): return p+hashlib.sha256(p).hexdigest().encode()
    def replace(old,new):
        assert len(old)==len(new) and old in payload
        return sign(payload.replace(old,new,1))
    # includes valid outer hashes but inconsistent derived node/relationship/check information
    cases=[raw[:-1],raw+b'x',b'X'+raw[1:],sign(payload[:8]+struct.pack('>Q',33)+payload[16:]),replace(b'node\t0\ta\tA\ta\tdemo',b'node\t0\ta\tZ\ta\tdemo'),replace(b'node\t0\ta\tA\ta\tdemo',b'node\t0\ta\tA\ta\tdemX'),replace(b'relation\t0\tr0\t0\t1',b'relation\t0\tr0\t0\t9'),replace(b'evidence\te0\t0\tA\ta\t0',b'evidence\te0\t0\tA\ta\t9')]
    # Replace canonical relation result only, without changing evidence.
    line=next(x for x in t.splitlines() if x.startswith(b'relation\t0\t')); assert line.endswith(b'\t3');cases.append(replace(line,line[:-1]+b'1'))
    for i,c in enumerate(cases):
        f=pathlib.Path(td)/f'bad{i}';f.write_bytes(c);assert subprocess.run([str(exe),'--read',str(f)]).returncode==1,i
    assert subprocess.run([str(exe),'--read',str(file)]).returncode==0
print('ADTR-F8-Final bundle independent SHA/framing PASS; malformed rejection 9/9 PASS')
