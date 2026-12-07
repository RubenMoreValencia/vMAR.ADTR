"""Independent analytic/algebraic reference and exact capture recovery.
Uses no native engine, ADTR library or producer implementation.
"""
import csv, pathlib as P, math, hashlib, collections, sys
p=P.Path(sys.argv[1]); checks=0
def close(x,y,tol=2e-10):
 global checks
 assert math.isclose(float(x),float(y),rel_tol=tol,abs_tol=tol),(x,y)
 checks+=1
def check(x):
 global checks
 assert x;checks+=1
def read(name):
 with (p/name).open(newline='') as f:return list(csv.DictReader(f))
def lines(name):return (p/name).read_bytes().splitlines(keepends=True)[1:]
def vals(r,*ks):return [float(r[k]) for k in ks]
def osc(x,v,a,h=.2):
 # x''+.3 x'+x=u, translate to equilibrium u.
 u=2*a-1;w=math.sqrt(1-.15**2);z=x-u;e=math.exp(-.15*h);c=math.cos(w*h);s=math.sin(w*h)
 return u+e*(z*c+(v+.15*z)/w*s),e*(v*c-(z+.15*v)/w*s)
def cost(x,v):return -x*x-.25*v*v-.02
def q(w,x,v):return [w[j]*x+w[2+j]*v+w[4+j] for j in range(2)]
expect=collections.defaultdict(dict); edges=collections.defaultdict(set)
def rec(stem,id,row,values,label='',parent=None,engine=None):
 expect[stem][id]=(row,list(values),label,engine)
 if parent:edges[stem].add((parent,id))
# Derive the whole finite experience batch independently.
tr=read('transitions.csv');check(len(tr)==18);dataset=[]
for i,(r,raw) in enumerate(zip(tr,lines('transitions.csv'))):
 x=i//6-1;v=(i//2)%3-1;a=i%2;nx,nv=osc(x,v,a);rew=cost(nx,nv)
 for k,val in [('index',i),('x',x),('v',v),('action',a),('next_x',nx),('next_v',nv),('reward',rew)]:close(r[k],val,2e-9)
 dataset.append((x,v,a,nx,nv,rew))
 rec('equdif_rl',f'state:{i}',raw,[x,v],engine='F9.protocol');rec('equdif_rl',f'next:{i}',raw,vals(r,'next_x','next_v'),engine='vMAR.EQUDIF');rec('equdif_rl',f'action:{i}',raw,[],f'action_{a}',engine='F9.protocol');rec('equdif_rl',f'reward:{i}',raw,vals(r,'reward'),engine='F9.protocol')
# Independent explicit Euler linear Q updates. Each unselected output has zero gradient.
# Gradient scale = 2/(N*2)=1/N, frozen target synchronized every 4 steps.
train=read('training.csv');check(len(train)==13);w=[0.]*6;t=[0.]*6
for k,(r,raw) in enumerate(zip(train,lines('training.csv'))):
 close(r['epoch'],k)
 for j,key in enumerate(('w00','w01','w10','w11','b0','b1')):close(r[key],w[j],2e-9);close(r['target_'+key],t[j],2e-9)
 grad=[0.]*6;sq=0.
 for x,v,a,nx,nv,reward in dataset:
  d=q(w,x,v)[a]-(reward+.8*max(q(t,nx,nv)));sq+=d*d
  for j,z in [(a,x),(2+a,v),(4+a,1)]:grad[j]+=d*z/18
 close(r['td_rmse'],math.sqrt(sq/18),2e-9)
 rec('equdif_rl',f'theta:{k}',raw,vals(r,'w00','w01','w10','w11','b0','b1'),parent=f'theta:{k-1}' if k else None,engine='vMAR.MLP.RL')
 if k<12:
  w=[x-.05*g for x,g in zip(w,grad)]
  if (k+1)%4==0:t=w[:]
policy=read('policy.csv');check(len(policy)==40);pos=0;totals={}
for phase,theta in [('initial',[0.]*6),('trained',w)]:
 for trial in range(2):
  x=1-2*trial;v=0;sumr=0
  for k in range(10):
   r=policy[pos];raw=lines('policy.csv')[pos];pos+=1;check(r['phase']==phase);close(r['trial'],trial);close(r['step'],k)
   qv=q(theta,x,v);a=int(qv[1]>qv[0]);nx,nv=osc(x,v,a);rew=cost(nx,nv);sumr+=rew
   for key,val in zip(('x','v','q0','q1','action','next_x','next_v','reward','cumulative_reward'),(x,v,*qv,a,nx,nv,rew,sumr)):close(r[key],val,2e-8)
   pre=f'policy:{phase}:{trial}:{k}'
   rec('equdif_rl',pre+':state',raw,vals(r,'x','v'),engine='vMAR.EQUDIF' if k else 'F9.protocol');rec('equdif_rl',pre+':q',raw,vals(r,'q0','q1'),engine='vMAR.MLP');rec('equdif_rl',pre+':action',raw,[],f'action_{a}',engine='vMAR.MLP.RL');rec('equdif_rl',pre+':next',raw,vals(r,'next_x','next_v'),parent=f'policy:{phase}:{trial}:{k-1}:next' if k else None,engine='vMAR.EQUDIF');rec('equdif_rl',pre+':reward',raw,vals(r,'reward'),engine='F9.protocol')
   x,v=nx,nv
  totals[phase,trial]=sumr
# Independent prototype calibration using Euclidean distance, softmax and type-7 quantiles.
trainclass=[[(1,1),(3,1),(2,2),(4,0)],[(6,5),(8,5),(9,5),(7,7)]];caldata=[(2,1),(2.5,1.5),(7,5),(7.5,5.5)];queries=[(2,1),(3,1),(4.5,3),(7,5),(5,4)]
def quant(x,q):
 x=sorted(x);p=(len(x)-1)*q;i=int(p);return x[i]+(p-i)*(x[min(i+1,len(x)-1)]-x[i])
def stats(mu,z):
 d=[math.dist(z,m) for m in mu];s=[math.exp(min(d)-v) for v in d];prob=[v/sum(s) for v in s];j=int(d[1]<d[0]);return j,prob[j],prob[j]-prob[1-j],d[j]
cent=read('centroids.csv');dec=read('decisions.csv');cal=read('calibrations.csv');check(len(cent)==6 and len(dec)==10 and len(cal)==2)
for rev in range(3):
 mu=[tuple(sum(z[j] for z in cl[:rev+2])/(rev+2) for j in range(2)) for cl in trainclass]
 for j in range(2):
  i=rev*2+j;r=cent[i];close(r['revision'],rev);close(r['class_id'],[11,22][j]);close(r['x'],mu[j][0]);close(r['y'],mu[j][1]);rec('prototypes',f'centroid:{rev}:{j}',lines('centroids.csv')[i],vals(r,'x','y'),parent=f'centroid:{rev-1}:{j}' if rev else None,engine='vMAR.Prototypes')
 if not rev:continue
 s=[stats(mu,z) for z in caldata];correct=[a for i,a in enumerate(s) if a[0]==i//2];sf=quant([a[1] for a in correct],.25);mf=quant([a[2] for a in correct],.25);rad=[quant([math.dist(z,m) for z in cl[:rev+2]],.9) for m,cl in zip(mu,trainclass)]
 cr=cal[rev-1];close(cr['revision'],rev)
 for key,v in zip(('score_floor','margin_floor','radius_11','radius_22','correct'),(sf,mf,*rad,len(correct))):close(cr[key],v)
 rec('prototypes',f'calibration:{rev}',lines('calibrations.csv')[rev-1],vals(cr,'score_floor','margin_floor','radius_11','radius_22'),engine='vMAR.Prototypes')
 for i,z in enumerate(queries):
  idx=(rev-1)*5+i;r=dec[idx];raw=lines('decisions.csv')[idx];j,best,margin,d=stats(mu,z);kind=1 if best>=sf-1e-14 and margin>=mf-1e-14 else 2 if d<=rad[j]+1e-14 else 3
  for key,v in zip(('revision','case_id','x','y','predicted','best_score','margin','distance','radius','score_floor','margin_floor','correct','decision','reason'),(rev,i+1,*z,[11,22][j],best,margin,d,rad[j],sf,mf,len(correct),kind,kind)):close(r[key],v)
  rec('prototypes',f'query:{rev}:{i+1}',raw,list(z),engine='F9.protocol');rec('prototypes',f'decision:{rev}:{i+1}',raw,[],['','accept','cautious_accept','reject'][kind],engine='vMAR.Prototypes')
# Meta-control independent loss, gradient, event precedence, factor and real Euler step.
meta=read('meta.csv');check(len(meta)==24);events=['frontera_gradiente_alto','frontera_meseta_presion','frontera_retroceso','frontera_oscilacion','sin_frontera','frontera_estabilizacion_parametrica','frontera_energia_alta','inicio_no_diagnosticable'];factors=[.6,.8,.5,.4,1.02,.8,.8,1];metafinals={}
def lossgrad(w,b):
 err=[w*x+b-y for x,y in zip([-1,0,1],[-1,.3,1.6])];return sum(e*e for e in err)/3,(2*sum(e*x for e,x in zip(err,[-1,0,1]))/3,2*sum(err)/3)
for armidx,arm in enumerate(('fixed','adaptive')):
 w=b=prev=vel=0.
 for k in range(1,13):
  idx=armidx*12+k-1;r=meta[idx];raw=lines('meta.csv')[idx];check(r['arm']==arm);L,g=lossgrad(w,b);gn=math.hypot(*g);event=7
  if k>1:
   delta=L-prev;event=0 if gn>=.5 else 4
   if abs(delta)<=1e-4 and gn>.01:event=1
   if delta>1e-4:event=2
   if abs(delta)<=1e-4 and gn<=.01 and vel<=1e-4:event=5
  factor=1 if arm=='fixed' else factors[event];eta=max(1e-5,min(.1,.03*factor));wn=w-.1*eta*g[0];bn=b-.1*eta*g[1];Ln,gg=lossgrad(wn,bn);d=math.hypot(wn-w,bn-b)
  keys=('step','event','eta_reference','factor','eta_proposed','eta_applied','effective_step','loss_before','loss_after','grad_before','grad_after','w_before','b_before','w_after','b_after','displacement','accepted')
  for key,v in zip(keys,(k,event,.03,factor,eta,eta,.1,L,Ln,gn,math.hypot(*gg),w,b,wn,bn,d,1)):close(r[key],v)
  if k==1:rec('meta',f'meta:{arm}:theta:0',raw,vals(r,'w_before','b_before'),engine='vMAR.MLP')
  rec('meta',f'meta:{arm}:theta:{k}',raw,vals(r,'w_after','b_after'),parent=f'meta:{arm}:theta:{k-1}',engine='vMAR.MLP');rec('meta',f'meta:{arm}:event:{k}',raw,[],events[event],engine='vMAR.ML');rec('meta',f'meta:{arm}:proposed:{k}',raw,vals(r,'eta_proposed'),engine='vMAR.ML');rec('meta',f'meta:{arm}:applied:{k}',raw,vals(r,'eta_applied'),engine='vMAR.ML');prev=L;vel=d/.1;w,b=wn,bn
 metafinals[arm]=lossgrad(w,b)[0]
numeric_checks=checks
# Verify each exported observation and exact row hash; no numeric aliases for categories.
for stem,expected in expect.items():
 records={};values=collections.defaultdict(list);actualedges=set()
 for line in (p/(stem+'.tsv')).read_text().splitlines():
  a=line.split('\t')
  if a[0]=='record':records[a[8]]=a
  elif a[0]=='value':values[int(a[1])].append(float(a[3]))
  elif a[0]=='edge':actualedges.add(tuple(a[1:]))
 check(set(records)==set(expected));check(actualedges==edges[stem]);check(len(records)==len(expected))
 for id,(raw,v,label,engine) in expected.items():
  a=records[id];check(a[25]==hashlib.sha256(raw).hexdigest());check(a[5]=='2');check(a[18]==label);check(a[21]==engine);check(int(a[6])==len(v));check(len(values[int(a[1])])==len(v));check(a[14]==('vector' if len(v)>1 else 'scalar' if v else 'categorical'))
  for x,y in zip(values[int(a[1])],v):close(x,y)
 archive=(p/(stem+'.adtrar')).read_bytes();check(archive[:8]==b'ADTRAR01' and hashlib.sha256(archive[:-64]).hexdigest().encode()==archive[-64:])
 print(f'F9-Final {stem}: {len(records)}/{len(expected)} recovered records, {len(actualedges)} explicit edges, evidence SHA PASS')
print(f'F9-Final independent mathematical checks: {numeric_checks}/{numeric_checks} PASS; recovery/metadata checks {checks-numeric_checks}/{checks-numeric_checks} PASS')
print('Policy cumulative reward (initial, trained):',[(totals['initial',i],totals['trained',i]) for i in range(2)])
print('Meta fixed/adaptive final loss:',metafinals)
