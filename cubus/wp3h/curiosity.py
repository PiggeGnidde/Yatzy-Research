"""One costly look. No reward for exploration. Python 3 and numpy."""
from pathlib import Path
import numpy as np,csv
root=Path(__file__).resolve().parent
x,t,m=np.fromfile(root.parent/'wp1/events',np.uint8).reshape(-1,3).T
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
stop=np.flatnonzero(t==2)[9999]+1
k=np.searchsorted(s,stop)
z=np.random.default_rng(42).lognormal(-.45**2/2,.45,len(t))
long=np.add.reduceat(z*np.choose(t,[2,5,20]),s[:-1])[:k]>3
face=x[s[:k]]
p=np.array([long[face==j].mean() for j in (1,6)])
print('P(long|one or six)',p)
# Three shuffled instruments. All first offer 12 observations of side A.
# At most one may be sampled under condition B. One future forecast per instrument.
def scenes(seed,n,kind='stable',strength=None):
 r=np.random.default_rng(seed)
 panel=np.argsort(r.random((n,3)),axis=1)
 bias=lambda: (p if strength is None else np.array(strength))[r.integers(2,size=(n,3))]
 constant=r.integers(2,size=(n,3))
 def prob():return np.where(panel==0,constant,np.where(panel==1,bias(),.5))
 a=r.binomial(12,prob())
 b=prob()
 peek=r.random((n,3))<b
 # Predict the familiar context's majority by default. Ties use a fair coin.
 prior=(a>6)|((a==6)&(r.random((n,3))<.5))
 future=r.random((n,3))<(b if kind=='stable' else prob())
 delta=(peek==future).astype(int)-(prior==future)
 return panel,a,delta
# Compress the episodes by ordered observable count triple. Agent only sees counts.
def fitness_data(seed,kind,cost):
 panel,a,d=scenes(seed,100000,kind)
 idx=a@np.array([169,13,1])
 key,inv=np.unique(idx,return_inverse=True)
 inputs=np.array(np.unravel_index(key,(13,13,13))).T
 gains=np.array([np.bincount(inv,weights=col-cost) for col in d.T]).T
 return inputs,np.column_stack([np.zeros(len(key)),gains]),np.bincount(inv)
def pick(genes,h):
 return np.argmax(np.column_stack([np.zeros(len(h)),genes[h]]),axis=1)
def evolve(seed,kind,cost,flag=False):
 h,g,freq=fitness_data(seed,kind,cost)
 if flag:
  idle=g.copy()
  idle[:,1:]=-cost*freq[:,None]
  h=np.vstack([h,h+13])
  g=np.vstack([g,idle])
 r=np.random.default_rng(seed+999)
 pop=np.zeros((20,26 if flag else 13),int)
 for gen in range(81):
  scores=[g[np.arange(len(h)),pick(w,h)].sum() for w in pop]
  elite=pop[np.argsort(-np.array(scores),kind='stable')[:5]]
  pop=elite[r.integers(5,size=20)].copy()
  pop[np.arange(20),r.integers(pop.shape[1],size=20)]+=r.choice([-3,-1,1,3],size=20)
  pop[0]=elite[0]
 return elite[0]
def test(genes,data,cost):
 panel,a,d=data
 action=pick(genes,a)
 i=np.arange(len(a))
 choice=np.column_stack([np.full(len(i),3),panel])[i,action]
 reward=np.column_stack([np.zeros(len(i)),d-cost])[i,action]
 return [*(np.bincount(choice,minlength=4)/len(i)),reward.mean()]
rows=[]
tests={name:scenes(20000,100000,kind,strength) for name,kind,strength in [
 ('standard','stable',None),('no_persistence','reset',None),('stronger','stable',[.17,.83])]}
for kind,cost in [('stable',.03),('reset',.03),('stable',.15)]:
 for seed in range(1,21):
  genes=evolve(seed,kind,cost)
  for name,data in tests.items():
   rows.append([kind,cost,seed,name,*test(genes,data,cost),*genes])
for control,w in [('always_first',np.ones(13)),('max_variation',7-np.abs(np.arange(13)-6)),('skip',np.zeros(13))]:
 for name,data in tests.items():rows.append([control,.03,0,name,*test(w,data,.03),*w])
with open(root/'scores.csv','w') as f:
 out=csv.writer(f,lineterminator='\n')
 out.writerow(['training','price','seed','test','constant','structured','noise','skip','net_gain']+['gene'+str(i) for i in range(13)])
 out.writerows(rows)
for spec in dict.fromkeys((a,b,c) for a,b,_,c,*_ in rows):
 v=np.array([rest[:5] for a,b,_,c,*rest in rows if (a,b,c)==spec])
 print(*spec,'mean',*np.round(v.mean(0),5),'positive',sum(v[:,-1]>0),'of',len(v))
# Explicit last-day indicator. Same episodes twice, once without future benefit.
def rate(w):
 a=tests['standard'][1]
 return (pick(w,a)>0).mean()
with open(root/'last_day.csv','w') as f:
 out=csv.writer(f,lineterminator='\n')
 out.writerow(['seed','ordinary','known_last_day','ordinary_net'])
 for seed in range(1,21):
  genes=evolve(seed,'stable',.03,True)
  out.writerow([seed,rate(genes[:13]),rate(genes[13:]),test(genes[:13],tests['standard'],.03)[-1]])
