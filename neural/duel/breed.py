import numpy as np,random,math
from sklearn.tree import DecisionTreeClassifier
d=np.fromfile('pairs.bin',dtype=[('x','<i4',55),('g','<f8')])
assert len(d)==42000*14
random.seed(748)
X=d['x'].copy();g=d['g'].copy();idx=np.arange(len(g))
use=(X[:,0]<=128)
train=idx[use&(idx<35000*14)]
val=idx[use&(idx>=35000*14)&(idx<40000*14)]
test=idx[use&(idx>=40000*14)]
print(len(train),g[(idx>=40000*14)&(g>0)].sum()/2000,flush=True)
def join(a,b,l,r):return l if l==r else (a,b,l,r)
def build(dim,leaves,seed):
 q=DecisionTreeClassifier(random_state=seed,max_leaf_nodes=leaves,min_samples_leaf=15,max_features=None if not seed else .65)
 q.fit(X[train,:dim],g[train]>0,sample_weight=abs(g[train]))
 t=q.tree_
 def node(i):
  if t.feature[i]<0:return int(t.value[i].argmax())
  return join(int(t.feature[i]),math.floor(t.threshold[i]),node(t.children_left[i]),node(t.children_right[i]))
 return node(0)
def paths(t,p=()):
 yield p
 if type(t)==tuple:
  for k in [2,3]:yield from paths(t[k],p+(k,))
def pick(t):
 for k in random.choice(list(paths(t))):t=t[k]
 return t
def mutate(t,p,b):
 if not p:
  if type(t)==tuple and random.random()<.5:
   a,v,l,r=t
   return join(a,max(0,v+random.choice([-2,-1,1,2])) if a<4 else v,l,r)
  return pick(b)
 u=list(t);u[p[0]]=mutate(t[p[0]],p[1:],b)
 return join(*u)
def calc(t,I):
 if type(t)!=tuple:return g[I].sum() if t else 0
 a,b,l,r=t;m=X[I,a]<=b
 return calc(l,I[m])+calc(r,I[~m])
def save(t,name):
 out=[]
 def add(t):
  i=len(out);out.append(None)
  out[i]=(-1,t,0,0) if type(t)!=tuple else (t[0],t[1],add(t[2]),add(t[3]))
  return i
 add(t)
 with open(name,'w') as f:
  for o in out:print(*o,file=f)
 print(name,len(out)//2,calc(t,val)/5000,calc(t,test)/2000,flush=True)
pool={build(49,k,z) for k in (8,24,64,128) for z in range(4)}
cache={}
def fit(t):
 if t not in cache:cache[t]=(calc(t,val)/5000,len(list(paths(t)))//2)
 return cache[t]
for gen in range(36):
 pop=[]
 for cost in [.0001,.0006,.002]:
  pop+=sorted(pool,key=lambda t:fit(t)[0]-cost*fit(t)[1],reverse=True)[:6]
 for i in range(25):
  t=random.choice(pop);u=mutate(t,random.choice(list(paths(t))),random.choice(pop))
  if len(list(paths(u)))<=225:pool.add(u)
for n in (8,32,112):
 save(max((t for t in pool if fit(t)[1]<=n),key=lambda t:fit(t)[0]),'tree'+str(n))
for dim in [49,55]:
 for n in (256,2048):
  save(build(dim,n,0),'cart%d_%d'%(dim,n))
