"""Independent recovery comparison, analytic and algebraic checks of native outputs."""
import pathlib as P, sys, hashlib, math, collections
p=P.Path(sys.argv[1]); raw=(p/'native.tsv').read_bytes().splitlines(keepends=True); rows=[x.decode().rstrip('\n').split('\t') for x in raw]; assert len(rows)==88
records={}; values={}; edges=set()
for line in (p/'recovered.tsv').read_text().splitlines():
 a=line.split('\t')
 if a[0]=='record': records[a[8]]=a
 elif a[0]=='value': values[int(a[1])]=float(a[3])
 elif a[0]=='edge': edges.add(tuple(a[1:]))
assert len(records)==len(values)==len(rows)
for r,b in zip(rows,raw):
 a=records[r[5]]; assert a[2]=='0' and int(a[3])=={'time':0,'iteration':1,'revision':2}[r[11]] and float(a[4])==float(r[12]) and a[5]=='2' and a[6]=='1' and int(a[7])==bool(r[6]); assert a[9]==f'{len(r[0])}:{r[0]}{len(r[1])}:{r[1]}' and a[10]==f'{len(r[3])}:{r[3]}{len(r[4])}:{r[4]}'
 assert a[11:14]==[r[3],r[2],r[7]] and a[14:18]==['scalar','observed_output',r[4],'numeric'] and a[19:24]==[r[4],r[8],r[0],r[10],r[5]] and a[25]==hashlib.sha256(b).hexdigest() and values[int(a[1])]==float(r[13])
assert edges=={(r[6],r[5]) for r in rows if r[6]}
print(f'F9 independent recovery: {len(rows)}/{len(rows)} observations, {len(edges)} explicit edges, exact SHA-256 PASS')
g=collections.defaultdict(dict)
for r in rows:g[(r[0],r[3],r[4])][float(r[12])]=float(r[13])
def close(a,b,tol=1e-10):assert math.isclose(a,b,rel_tol=tol,abs_tol=tol),(a,b)
count=0
for t,x in g['vMAR','decay','state'].items():close(x,math.exp(-t),4e-7);count+=1
loss=g['vMAR.MLP','xor','loss'];grad=g['vMAR.MLP','xor','gradient_norm'];assert len(loss)==11 and loss[10]<loss[0]
for i,y in g['vMAR.ML','xor-observer','energy_proxy'].items():close(y,loss[i]+.1*grad[i]**2);count+=1
for i,y in g['vMAR.ML','xor-observer','delta_loss'].items():close(y,loss[i]-loss[i-1]);count+=1
for i,(r,q,done) in enumerate([(1,3,False),(2,0,True),(-1,4,False),(5,5,False)]):close(g['vMAR.MLP.RL','frozen-batch','bellman_target'][i],r+(0 if done else .5*q));count+=1
for obj,xy in [('class-11',[(1,1),(3,1),(2,2)]),('class-22',[(6,5),(8,5),(9,5)])]:
 for rev,n in enumerate([2,3]):
  for j,c in enumerate(['centroid_x','centroid_y']):close(g['vMAR.Prototypes',obj,c][rev],sum(x[j] for x in xy[:n])/n);count+=1
w=math.sqrt(1-.15**2)
for t,x in g['vMAR.EQUDIF','oscillator','position'].items():
 close(x,math.exp(-.15*t)*(math.cos(w*t)+.15/w*math.sin(w*t)),2e-7);close(g['vMAR.EQUDIF','oscillator','velocity'][t],-math.exp(-.15*t)*math.sin(w*t)/w,2e-7);count+=2
print(f'F9 independent analytic/algebraic checks: {count}/{count} PASS; MLP training decrease observed (not independent optimizer parity)')
# Reconstruct the declared intermotor functional network independently.
network=[x.split('\t') for x in (p/'mlp_ml_network.tsv').read_text().splitlines()]; ns={int(x[1]):x[2] for x in network if x[0]=='node'}; rel=[x for x in network if x[0]=='relation']; ev=[x for x in network if x[0]=='evidence']; assert len(ns)==33 and len(rel)==22 and len(ev)==66
expect={(f'vMAR.MLP:xor:{c}:{i}',f'vMAR.ML:xor-observer:energy_proxy:{i}') for i in range(11) for c in ('loss','gradient_norm')}
assert {(ns[int(x[3])],ns[int(x[4])]) for x in rel}==expect
assert all(x[5:8]==['4','1','controlled'] and x[11]=='1' for x in rel)
for x in ev: assert x[6:9]==['0','2','1'] and x[9]==x[10]==records[x[4]][25]
for j in range(22):
 i=j//2;assert {x[4] for x in ev if int(x[2])==j}=={f'vMAR.MLP:xor:loss:{i}',f'vMAR.MLP:xor:gradient_norm:{i}',f'vMAR.ML:xor-observer:energy_proxy:{i}'}
bundle=(p/'mlp_ml.adtrnw').read_bytes(); assert bundle[:8]==b'ADTRNW01' and hashlib.sha256(bundle[:-64]).hexdigest().encode()==bundle[-64:]
print('F9 independent intermotor network: 22/22 relations, 66/66 evidence bindings, bundle SHA PASS')
import re
m=re.search(r'scoped maturity: \[([^,]+),([^\]]+)\]',(p/'intermotor.log').read_text());assert m
# T=DR=DF=1; CG=2/(3*2); ED and RM unknown, equal weights.
base=(3+2/6)/6
close(float(m[1]),base-1/6,5e-7);close(float(m[2]),base+1/6,5e-7)
print('F9 scoped F6-F7-F8 maturity: independent interval PASS')
