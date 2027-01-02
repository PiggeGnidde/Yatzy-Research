"""Enumerate the WP3h population distribution and Bayes upper bounds."""
import numpy as np,csv,itertools,math
from pathlib import Path
src=Path(__file__).resolve().parent
x,t,m=np.fromfile(src.parent/'wp1/events',np.uint8).reshape(-1,3).T
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
k=np.searchsorted(s,np.flatnonzero(t==2)[9999]+1)
w=np.add.reduceat(np.random.default_rng(42).lognormal(-.45**2/2,.45,len(t))*np.choose(t,[2,5,20]),s[:-1])[:k]
p=[(w[x[s[:k]]==j]>3).mean() for j in (1,6)]
import sys
symmetric='--balanced' in sys.argv
if symmetric:
 d=(p[1]-p[0])/2
 p=[.5-d,.5+d]
a=np.array(list(itertools.product(range(13),repeat=3)))
mass=np.zeros(len(a))
joint=np.zeros((len(a),3,2,2))
for perm in itertools.permutations(range(3)):
 laws=[[0.,1.],p,[.5]]
 prob=np.array([np.mean([math.comb(12,i)*r**i*(1-r)**(12-i) for r in p]) for i in range(13)])
 one=np.array([.5 if i in (0,12) else 0 for i in range(13)])
 noise=np.array([math.comb(12,i)/4096 for i in range(13)])
 q=np.array([one,prob,noise])[np.array(perm)[None,:],a].prod(axis=1)/6
 mass+=q
 for j,arm in enumerate(perm):
  if arm==0:
   for b in range(2): joint[:,j,b,b]+=q*(a[:,j]==12*b)
  else:
   joint[:,j]+=q[:,None,None]*np.mean([np.outer([1-r,r],[1-r,r]) for r in laws[arm]],axis=0)
assert np.allclose(joint.sum(axis=(2,3)),mass[:,None]) and np.isclose(mass.sum(),1)
default=np.clip(.5+.5*(a-6),0,1)
fixed=(joint[:,:,0,0]+joint[:,:,1,1])-(joint.sum(axis=2)*np.stack([1-default,default],2)).sum(2)
rational=joint.max(3).sum(2)-joint.sum(2).max(2)
with open(src/'scores.csv') as f:
 genomes=[np.array([int(row['gene'+str(i)]) for i in range(13)]) for row in csv.DictReader(f) if row['training']=='stable' and row['price']=='0.03' and row['test']=='standard']
for name,v in [('supplied',fixed),('Bayes',rational)]:
 net=np.column_stack([mass*0,v-.03*mass[:,None]])
 scores=[net[np.arange(len(a)),np.column_stack([mass*0,g[a]]).argmax(1)].sum() for g in genomes]
 print(name,'optimal_probe',round(net.max(1).sum(),7),'mean_evolved_probe',round(np.mean(scores),7),'always_first',round(net[:,1].sum(),7))

# Evolve only the probe rule using exact Bayes future accuracy as fitness.
def evolve(cost,seed):
 rng=np.random.default_rng(seed)
 pop=np.zeros((20,13),int)
 net=np.column_stack([mass*0,rational-cost*mass[:,None]])
 index=np.arange(len(a))
 def choose(w):return np.column_stack([mass*0,w[a]]).argmax(1)
 for gen in range(81):
  scores=[net[index,choose(w)].sum() for w in pop]
  elite=pop[np.argsort(-np.array(scores),kind='stable')[:5]]
  pop=elite[rng.integers(5,size=20)].copy()
  pop[np.arange(20),rng.integers(13,size=20)]+=rng.choice([-3,-1,1,3],size=20)
  pop[0]=elite[0]
 action=choose(elite[0])
 return scores[np.argmax(scores)],mass[action>0].sum()
for price in [.01,.03,.05]:
 v=np.array([evolve(price,seed) for seed in range(20)])
 print('Bayes price',price,'optimal_net',round(np.maximum(0,rational.max(1)-price*mass).sum(),7),'mean_evolved_net',round(v[:,0].mean(),7),'prob_probe',round(v[:,1].mean(),6))
