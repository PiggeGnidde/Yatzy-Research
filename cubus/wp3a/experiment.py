"""WP3a. Predict a wall-time movement hazard from an imperfect pulse train."""
import numpy as np, csv, io, subprocess, tempfile
from pathlib import Path
from scipy.special import gammainc,ndtr
from hashlib import sha256
path=Path('../wp1/events')
assert sha256(path.read_bytes()).hexdigest()=='c9846128dc3a651529ebd1891d149c06d2319b54eb0992b3ca32c088e3de4a59'
_,t,m=np.fromfile(path,np.uint8).reshape(-1,3).T
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
split=int(np.searchsorted(s,np.flatnonzero(t==2)[19999]+1))
rng=np.random.default_rng(42)
seconds=np.add.reduceat(rng.lognormal(-.5*.45**2,.45,len(t))*np.choose(t,[2,5,20]),s[:-1])
ticks=np.maximum(1,np.rint(seconds*4)).astype(int)
sham=np.random.default_rng(256).geometric(1/ticks[:split].mean(),len(ticks))
def hist(x,k):
 y=np.bincount(x,minlength=k+1)[1:]
 return np.stack((y,y[::-1].cumsum()[::-1]))
def kernel(k,model,cv):
 # Stationary independent phase at each start. Average over noise analytically.
 if model=='ideal':return np.eye(k)
 if model=='absent':return np.ones((k,1))
 j=np.arange(k,dtype=float)[:,None]
 n=np.arange(1,k*(19 if model=='drift' and cv==.5 else 6)+121,dtype=float)[None,:]
 if model=='gamma':
  a=n/cv**2
  h=j*gammainc(a,j/cv**2)-n*gammainc(a+1,j/cv**2)
 else:
  sigma=np.sqrt(np.log1p(cv**2))
  z=(np.log(np.maximum(j,1e-100)/n)-sigma**2/2)/sigma
  h=j*ndtr(z+sigma)-n*ndtr(z)
 tail=np.column_stack([j,h])
 tail=tail[:,:-1]-tail[:,1:]
 p=-np.diff(np.column_stack([np.ones(k),tail,np.zeros(k)]),axis=1)
 assert p.min()>-1e-8 and p[:,-1].max()<1e-6
 p=np.maximum(p,0)
 p=p[:,:np.where(np.max(p,axis=0)>(1e-12 if cv==.5 and model=='drift' else 1e-10))[0][-1]+1]
 p/=p.sum(1,keepdims=True)
 assert abs(p@np.arange(p.shape[1])-j[:,0]).max()<1e-4
 return p
def forecast(row,k):
 state=[0]*7
 genes=row[8:].astype(int).tolist()
 for j in range(k):
  v=state.copy()
  for i in range(0,72,3):
   a,b,table=genes[i:i+3]
   v.append((table>>(v[a]+2*v[b]))&1)
  state=[v[k] for k in genes[72:79]]
  yield row[4+v[genes[79]]+2*v[genes[80]]]
def experiment(world,x,model,cv,exe):
 k=x.max()
 p=kernel(k,model,cv)
 y,n=hist(x[:split],k)@p
 yt,nt=hist(x[split:],k)@p
 base=(y.sum()+.5)/(n.sum()+1)
 def loss(q):return -(yt@np.broadcast_to(np.log2(q),yt.shape)+(nt-yt)@np.broadcast_to(np.log2(1-q),yt.shape))/yt.sum()
 baseline=loss(base)
 if model=='absent':
  return np.zeros((20,4)),0
 countref=(y+.5)/(n+1)
 countref[80:]=(y[80:].sum()+.5)/(n[80:].sum()+1)
 data=''.join(f'{a:.16g} {b:.16g}\n' for a,b in zip(y,n))
 out=subprocess.check_output([exe,'zero'],input=data,text=True)
 rows=np.loadtxt(io.StringIO(out))
 assert np.all(rows[::2,3]==1) and np.all(rows[::2,2]==0)
 def gain(r):return baseline-loss(np.fromiter(forecast(r,len(y)),float))
 if model=='ideal':clean[world]=rows[1::2]
 return np.array([[gain(row),gain(org),row[2],row[3]] for row,org in zip(rows[1::2],clean[world])]),baseline-loss(countref)
clean={}
with tempfile.TemporaryDirectory() as td,open('scores.csv','w') as f,open('summary.csv','w') as g:
 exe=Path(td)/'evolve'
 subprocess.run(['g++','-std=c++17','-O3','../wp2b/evolve.cpp','-o',exe],check=True)
 w=csv.writer(f,lineterminator='\n');a=csv.writer(g,lineterminator='\n')
 w.writerow('world model CV seed trained_gain clean_transfer_gain transient period'.split())
 a.writerow('world model CV median_gain median_clean_transfer count_reference pct_of_ideal period8_of20'.split())
 for world,x in [('equal',np.diff(s)*8),('mixed',ticks),('geometric',sham)]:
  for model,cv in [('ideal',0)]+[('gamma',cv) for cv in (.05,.1,.25,.5,1)]+[('drift',cv) for cv in (.05,.1,.25,.5)]:
   if world=='geometric' and cv not in (0,.25,1): continue
   vals,ref=experiment(world,x,model,cv,exe)
   for i,r in enumerate(vals):w.writerow([world,model,cv,i+1,*r])
   gain,trans=np.median(vals[:,:2],axis=0)
   if model=='ideal':ideal=gain
   row=[world,model,cv,round(gain,8),round(trans,8),round(ref,8),round(100*gain/ideal,2) if world!='geometric' else '',sum(vals[:,3]==8)]
   a.writerow(row);print(*row,flush=True)
