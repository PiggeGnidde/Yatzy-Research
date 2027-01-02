"""WP1d, WP2a and WP2e. Python 3 + NumPy. Run from any directory."""
from pathlib import Path
import numpy as np
import csv, itertools, sys
root=Path(__file__).resolve().parent
raw=Path(sys.argv[1]) if len(sys.argv)>1 else root.parent/'wp1/events'
out=Path(sys.argv[2]) if len(sys.argv)>2 else root
out.mkdir(exist_ok=True,parents=True)
x,t,m=np.fromfile(raw,np.uint8).reshape(-1,3).T
assert (t==2).sum()==30000 and (t>0).sum()==450000
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
a=s[:-1]
f=x[a].astype(int)-1
g=np.cumsum(t==2)[a]-(t[a]==2)
assert (g[0],g[-1])==(0,29999)
hidden=np.diff(s)-1
assert hidden.max()==2
r=np.random.default_rng(20270102)
z=r.lognormal(-.45**2/2,.45,len(t))
dt=z*np.choose(t,[2,5,20])
def total(d): return np.add.reduceat(d,a)
def timer(w):return np.minimum(63,np.rint(4*w)).astype(int)
def write(name,rows):
 with open(out/(name+'.csv'),'w',newline='') as h:
  w=csv.writer(h,lineterminator='\n')
  for row in rows:w.writerow([round(float(v),7) if isinstance(v,(float,np.floating)) else v for v in row])
def design(G):
 return G<15000,(G>=15000)&(G<20000),G>=20000
def loss(G,features,y,K):
 train,_,test=design(G)
 def pred(idx):
  cnt=np.bincount((features*K+y)[idx],minlength=(features.max()+1)*K).reshape(-1,K)+.5
  return -np.log2((cnt/cnt.sum(1,keepdims=True))[features,y])
 return pred(train),pred(~test)
def gain(G,diff):
 test=G>=20000
 mean=diff[test].mean()
 v=np.bincount(G[test]-20000,weights=diff[test]-mean,minlength=10000)
 se=np.std(v,ddof=1)*100/test.sum()
 return [mean,mean-1.96*se,mean+1.96*se]
tr,val,te=design(g)
base=loss(g,f*0,f,6)[1]
info=[['channel','test_n','gain_bits','low95','high95']]
w=total(dt)
for name,key in [('equal',timer(2*(hidden+1))),('iid',timer(total(z*2))),('mixed',timer(w)),('permuted',r.permutation(timer(w))),('no_clock',f*0),('exact_skips',hidden)]:
 info.append([name,te.sum(),*gain(g,base-loss(g,key,f,6)[1])])
write('information',info)
# One potential query per rest. Draw probe age without looking at duration.
tick=r.integers(0,33,len(f))
age=tick/4
use=w>age
G=g[use]
y=(w[use]<=age[use]+1).astype(int)
# A vibration pulse can occur at each unseen global throw.
d1=dt[a]
d2=d1+dt[np.minimum(a+1,len(dt)-1)]
u1,u2=r.random((2,len(f)))
false_count=r.poisson(.05*age)
def clicks(p):
 return ((hidden>=1)&(u1<p)).astype(int),((hidden>=2)&(u2<p)).astype(int)
c1,c2=clicks(.9)
v=np.minimum(2,false_count+c1*(d1<=age)+c2*(d2<=age))
features={'F':(f[use],6),'T':(tick[use],33),'V':(v[use],3),'R':(r.integers(0,6,len(G)),6)}
def fit(names):
 idx=np.zeros(len(G),int)
 for key in names:
  arr,radix=features[key]
  idx=idx*radix+arr
 return loss(G,idx,y,2)
models={''.join(c):fit(c) for n in range(5) for c in itertools.combinations(features,n)}
train,valid,test=design(G)
winner=min(models,key=lambda k:models[k][0][valid].mean())
base=models[''][1]
tab=[['sensors','chosen','validation_loss','test_loss','gain_bits','low95','high95','test_n']]
for k,(dev,res) in models.items():
 tab.append([k or 'none',int(k==winner),dev[valid].mean(),res[test].mean(),*gain(G,base-res),test.sum()])
write('selection',tab)
print('winner',winner,'paired test gains vs subsets')
paired=[['selected','alternative','gain_bits','low95','high95']]
for k in models:
 paired.append([winner,k or 'none',*gain(G,models[k][1]-models[winner][1])])
write('paired',paired)
# Retrospective decoding at next motion. Labels for evaluation only in WP2e.
clock=timer(w)
def decode(idx):
 counts=np.bincount((idx*3+hidden)[~te],minlength=(idx.max()+1)*3).reshape(-1,3)
 return (counts.argmax(1)[idx][te]==hidden[te]).mean()
base=loss(g,clock,hidden,3)[1]
tab=[['detection','false_per_s','accuracy','extra_bits','low95','high95']]
tab.append(['clock_only',0,decode(clock),0,0,0])
noise=r.poisson(.05*w)
for p,rate in [(0,.05),(.5,.05),(.9,.05),(1,0)]:
 c1,c2=clicks(p)
 v=np.minimum(3,c1+c2+(noise if rate else 0))
 idx=clock*4+v
 tab.append([p,rate,decode(idx),*gain(g,base-loss(g,idx,hidden,3)[1])])
write('vibration',tab)
