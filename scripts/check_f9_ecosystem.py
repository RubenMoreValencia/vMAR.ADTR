"""Independent set projection, evidence linkage and container framing."""
import pathlib as P, sys, csv, hashlib, math, struct, collections
p=P.Path(sys.argv[1]);s=P.Path(sys.argv[2]);raw=(p/'ecosystem.tsv').read_text().splitlines();nodes={};rels={};ev=collections.defaultdict(set);records={}
for folder,stem in [(s,'mlp_ml'),(p,'equdif_rl'),(p,'meta'),(p,'prototypes')]:
 file=folder/('mlp_ml_recovered.tsv' if stem=='mlp_ml' else stem+'.tsv')
 for line in file.read_text().splitlines():
  r=line.split('\t')
  if r[0]=='record':records[stem,r[8]]=r
for line in raw:
 a=line.split('\t')
 if a[0]=='node':
  r=records[a[3],a[4]];assert a[2]==a[4] and a[5:8]==[r[9],r[10],r[13]] and a[8]==r[16];nodes[int(a[1])]=a
 elif a[0]=='relation':rels[int(a[1])]=a
 elif a[0]=='evidence':
  r=records[a[3],a[4]];assert a[6:9]==['0','2','1'] and a[9]==a[10]==r[25] and int(a[5])==int(r[1]);ev[int(a[2])].add((a[3],a[4]))
expected={}
def link(archive,a,b,kind,ctx,extra=()):expected[archive,a,b]=(kind,ctx,{(archive,x) for x in (a,b,*extra)})
for k in range(11):
 l=f'vMAR.MLP:xor:loss:{k}';g=f'vMAR.MLP:xor:gradient_norm:{k}';e=f'vMAR.ML:xor-observer:energy_proxy:{k}'
 link('mlp_ml',l,e,4,'controlled',[g]);link('mlp_ml',g,e,4,'controlled',[l])
for i in range(2):
 for k in range(10):
  a,b,c,d,e=[f'policy:trained:{i}:{k}:'+suffix for suffix in ['state','q','action','next','reward']]
  for u,v,extra in [(a,b,[]),(b,c,[]),(a,d,[c]),(c,d,[a]),(d,e,[c])]:link('equdif_rl',u,v,4,'trained_rollout',extra)
for k in range(1,13):
 a,b,c,d,e=[f'meta:adaptive:{suffix}:{step}' for suffix,step in [('event',k),('proposed',k),('applied',k),('theta',k-1),('theta',k)]]
 for u,v,kind,extra in [(a,b,4,[]),(b,c,4,[]),(c,e,4,[d]),(d,e,2,[c])]:link('meta',u,v,kind,'meta_adaptive',extra)
for rev in [1,2]:
 mu=[f'centroid:{rev}:{j}' for j in range(2)];cal=f'calibration:{rev}'
 for j in range(2):link('prototypes',f'centroid:{rev-1}:{j}',mu[j],2,'xy_v1');link('prototypes',mu[j],cal,4,'xy_v1',[mu[1-j]])
 for k in range(1,6):
  q=f'query:{rev}:{k}';d=f'decision:{rev}:{k}';link('prototypes',q,d,4,'xy_v1',[cal,*mu]);link('prototypes',cal,d,4,'xy_v1',[q,*mu])
seen=set();points={(a[5],a[6]) for a in nodes.values()};arcs=set();refs=set();functions=set()
for i,r in rels.items():
 a,b=nodes[int(r[3])],nodes[int(r[4])];assert a[3]==b[3];key=(a[3],a[4],b[4]);assert key not in seen;seen.add(key);kind,ctx,links=expected[key];assert r[5:8]==[str(kind),'1',ctx] and r[11]=='1' and ev[i]==links
 u,v=(a[5],a[6]),(b[5],b[6]);refs.update([a[7],b[7]]);functions.update([a[8],b[8]])
 if u!=v:arcs.add((u,v))
assert seen==set(expected) and len(nodes)==210 and len(rels)==198 and sum(map(len,ev.values()))==566
adj={x:set() for x in points}
for a,b in arcs:adj[a].add(b);adj[b].add(a)
remaining=set(points);components=0
while remaining:
 components+=1;stack=[remaining.pop()]
 while stack:
  for v in adj[stack.pop()] & remaining:remaining.remove(v);stack.append(v)
assert refs=={'controlled','forced_rollout','meta_adaptive','xy_v1'} and functions=={'loss','gradient_norm','energy_proxy','state','q_scores','action','next_state','reward','theta','meta_event','eta_proposed','eta_applied','centroid','calibration','query','decision'}
cg=len(arcs)/(len(points)*(len(points)-1));r=next(csv.DictReader((p/'ecosystem.csv').open()));expected_values=[4,len(nodes),len(points),len(rels),len(rels),sum(map(len,ev.values())),len(arcs),components,1,1,1,1,1,1,cg,cg,(2+cg)/6,(4+cg)/6];assert len(r)==len(expected_values)
for v,e in zip(r.values(),expected_values):assert math.isclose(float(v),e,abs_tol=1e-12)
# Independent binary framing verifies every original F7 archive and TSV exactly.
b=(p/'ecosystem.adtrnw').read_bytes();payload=b[:-64];assert payload[:8]==b'ADTRNW01' and b[-64:]==hashlib.sha256(payload).hexdigest().encode();assert struct.unpack_from('>Q',payload,8)[0]==4;pos=16
def frame():
 global pos
 n=struct.unpack_from('>Q',payload,pos)[0];pos+=8;x=payload[pos:pos+n];pos+=n;assert len(x)==n;return x
for name in ('mlp_ml','equdif_rl','meta','prototypes'):
 assert frame()==name.encode();a=frame();orig=(s if name=='mlp_ml' else p)/(name+'.adtrar');assert a==orig.read_bytes() and a[-64:]==hashlib.sha256(a[:-64]).hexdigest().encode()
assert frame()==(p/'ecosystem.tsv').read_bytes() and pos==len(payload)
print(f'F9-Final ecosystem independent graph: {len(nodes)} nodes, {len(rels)} relations, {sum(map(len,ev.values()))} evidence bindings, {len(points)} points, {len(arcs)} arcs, {components} components PASS')
print('F9-Final ecosystem interval: 18/18 fields PASS; 4 embedded archives and complete SHA/framing PASS')
