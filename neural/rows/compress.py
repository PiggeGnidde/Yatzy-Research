import numpy as np
from pathlib import Path
from itertools import product
V=np.fromfile('V','<f8').reshape(-1,64)
exec(Path('train.py').read_text().split('def validate')[0])
rng=np.random.default_rng(216)
def load(h):
 f=np.load('model%d.npz'%h)
 global mean
 mean=f['mean']
 return [f['w%d'%j] for j in range(4)]
def save(w,name):
 with open(name,'wb') as f:
  np.array([w[0].shape[1]],np.int32).tofile(f);mean.tofile(f)
  for u in w:u.astype('f').tofile(f)
def quant(w,c):
 out=[]
 for u,(bits,perc) in zip(w,c):
  lim=2**(bits-1)-1
  scale=np.maximum(1e-8,np.abs(u).max(axis=0)/lim)
  q=np.round(u/scale)
  q[np.abs(u)<np.quantile(np.abs(u),perc/100)]=0
  out.append(q*scale)
 return out
for h in [32,64,128]:
 w=load(h)
 save(w,'f%d'%h)
 for bits in [4,5,6,7,8]:save(quant(w,[(bits,0)]*4),'q%d-%d'%(h,bits))
m,r,j,b=states[-120000:-30000:3].T
x=features(m,r);t,mask=target(m,r)
sel=ids[j];add=score[:,j].T.astype('f')-1000*(1-((m[:,None]>>np.arange(15))&1))
idx=np.arange(len(j));truth=np.take_along_axis(t,sel,1)+add;best=truth.max(1)
def evaluate(c):
 ww=quant(w,c)
 z=x
 for u in ww[:-1]:z=np.maximum(z@u,0)
 pred=np.take_along_axis(z@ww[-1]*8+mean,sel,1)+add
 loss=15*(best-truth[idx,pred.argmax(1)]).mean()
 size=sum((bits*u.size+32*u.shape[1]) for u,(bits,perc) in zip(ww,c))+32*45
 return loss,size
pop=[tuple([(b,0)]*4) for b in range(4,9)];archive={}
for g in range(10):
 for l in range(14):
  c=list(pop[rng.integers(len(pop))]);k=rng.integers(4);c[k]=(rng.integers(3,10),rng.choice([0,0,0,5,10,20,30]));pop.append(tuple(c))
 for c in pop:
  if c not in archive:archive[c]=evaluate(c)
 pop=sorted(archive,key=lambda c:archive[c][0]+max(0,archive[c][1]-210000)*.00000045)[:7]
for key,fn in [('tiny',lambda v:v[1]+max(0,v[0]-.064)*2e6),('balanced',lambda v:v[1]+max(0,v[0]-.04)*5e6)]:
 c=min(archive,key=lambda c:fn(archive[c]))
 print(key,archive[c],[(int(i),int(j))for i,j in c],flush=True);save(quant(w,c),key)
