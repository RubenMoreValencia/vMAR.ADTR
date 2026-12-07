"""Independent set-based reference. Expected fixtures declared here, not read from C output."""
import csv, math, subprocess, sys
from pathlib import Path
exe=Path(sys.argv[1] if len(sys.argv)>1 else 'build-f8/test_relational_network').resolve()
rows=list(csv.DictReader(subprocess.check_output([str(exe),'--csv'],text=True).splitlines()))
# State tuples: positive and negative eligible checks. Mismatches and unresolved ignored.
links=[(0,1,True),(1,2,False),(0,0,False),(2,3,True),(0,1,True),(2,0,True),(3,0,True),(1,0,True)]
limits=[0,3,5,6,8]
checks=[[],[(0,1),(1,1)],[(0,1),(1,1),(3,0),(4,2)],[(0,1),(1,1),(3,0),(4,2),(0,2),(5,1)],[(0,1),(1,1),(3,0),(4,2),(0,2),(5,1),(6,0),(7,1)]]
def groups(arcs):
    sets=[{i} for i in range(4)]
    for a,b in arcs:
        left=next(s for s in sets if a in s);right=next(s for s in sets if b in s)
        if left is not right: sets.remove(left);sets.remove(right);sets.append(left|right)
    return len(sets)
def ratio(x,y): return x/y if y else math.nan
def ref(s):
    count=limits[s]; polarity=[set() for _ in range(count)]
    for i,p in checks[s]:
        if p: polarity[i].add(p)
    state=[sum(p) for p in polarity]
    a=set();b=set()
    for (u,v,d),status in zip(links[:count],state):
        if u==v:continue
        edge={(u,v)} if d else {(u,v),(v,u)}
        a|=edge
        if status==1:b|=edge
    return dict(scenario=s,nodes=5,points=4,relations=count,evidence=len(checks[s]),eligible=sum(p!=0 for _,p in checks[s]),unknown=state.count(0),supported=state.count(1),refuted=state.count(2),conflict=state.count(3),types=count,functions=3,arcs=len(a),supported_arcs=len(b),components=groups(a),supported_components=groups(b),density=len(a)/12,supported_density=len(b)/12,supported_fraction=ratio(state.count(1),count),coverage=ratio(count-state.count(0),count),conflict_fraction=ratio(state.count(3),count),reciprocity=ratio(sum((v,u) in a for u,v in a),len(a)))
assert len(rows)==5
for s,row in enumerate(rows):
    expected=ref(s);assert row.keys()==expected.keys()
    for k,v in expected.items():
        x=float(row[k]);assert (math.isnan(x) and math.isnan(v)) or math.isclose(x,v,rel_tol=1e-12,abs_tol=1e-12),(s,k,x,v)
print('ADTR-F8 independent Python: 5 scenarios, 110 fields PASS')
