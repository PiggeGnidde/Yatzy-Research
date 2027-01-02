import numpy as np,subprocess,csv,io
from pathlib import Path
from hashlib import sha256
path=Path('../wp1/events')
assert sha256(path.read_bytes()).hexdigest()=='c9846128dc3a651529ebd1891d149c06d2319b54eb0992b3ca32c088e3de4a59'
_,t,m=np.fromfile(path,np.uint8).reshape(-1,3).T
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
end=np.flatnonzero(t==2)+1
split=int(np.searchsorted(s,end[19999]))
rng=np.random.default_rng(42)
seconds=np.add.reduceat(rng.lognormal(-.5*.45**2,.45,len(t))*np.choose(t,[2,5,20]),s[:-1])
ticks=np.maximum(1,np.rint(seconds*4)).astype(int)
sham=np.random.default_rng(256).geometric(1/ticks[:split].mean(),len(ticks))
def hist(x,k):
 y=np.bincount(x,minlength=k+1)[1:]
 return y,y[::-1].cumsum()[::-1]
def replay(row,k):
 seed,gen,pre,period=map(int,row[:4])
 prob=row[4:8]; g=row[8:].astype(int); state=[0]*7
 idx=[]; seen={}
 for i in range(k):
  seen.setdefault(tuple(state),i)
  v=state.copy()
  for a,b,table in g[:72].reshape(-1,3):
   v.append((table>>(v[a]+2*v[b]))&1)
  state=[v[x] for x in g[72:79]]
  idx.append(v[g[79]]+2*v[g[80]])
 assert len(seen)==min(k,pre+period)
 return np.array(idx),prob[idx]
subprocess.run(['g++','-std=c++17','-O3','evolve.cpp','-o','./evolve'],check=True)
with open('scores.csv','w') as f,open('alarms.csv','w') as d:
 w=csv.writer(f);w.writerow(['world','seed','generation','transient','period','bits_per_wait_gain','pct_of_age_reference','frozen_gain'])
 trace=csv.writer(d);trace.writerow(['world','elapsed_ticks','at_risk_test','moves_test','age_forecast','seed1_alarm','seed1_forecast'])
 for world,x in [('mixed',ticks),('geometric',sham),('blank',ticks),('equal',np.diff(s)*8)]:
  k=x.max()
  y,n=hist(x[:split],k); yt,nt=hist(x[split:],k)
  base=(y.sum()+.5)/(n.sum()+1)
  def loss(p):return -(yt@np.broadcast_to(np.log2(p),yt.shape)+(nt-yt)@np.broadcast_to(np.log2(1-p),yt.shape))/yt.sum()
  def gain(p):return loss(base)-loss(p)
  # Age reference uses 0..79 ticks and a pooled tail from 20 s onward.
  ref=(y+.5)/(n+1)
  ref[80:]=(y[80:].sum()+.5)/(n[80:].sum()+1)
  data=''.join(f'{a} {b}\n' for a,b in zip(y,n))
  out=subprocess.check_output(['./evolve']+(['zero'] if world=='blank' else []),input=data,text=True)
  Path(world+'.net').write_text(out)
  rows=np.loadtxt(io.StringIO(out))
  print(world,'train/test',split,len(x)-split,'base/age loss',loss(base),loss(ref),'age gain',gain(ref))
  result=[]
  for row in rows:
   idx,p=replay(row,k)
   if world=='equal' and row[1]==350:assert np.array_equal(np.where(p>0.01)[0]+1,[8,16,24])
   z=[*map(int,row[:4]),gain(p),100*gain(p)/gain(ref) if world!='geometric' else np.nan,gain(p[0])]
   w.writerow([world,*z]);result.append(z)
   if world in ('mixed','equal') and z[:2]==[1,350]:
    trace.writerows(zip([world]*k,range(k),nt,yt,ref,idx,p))
    print('seed 1',z,idx[:75],row[4:8])
  for gen in (0,350):
   r=np.array([v for v in result if v[1]==gen])
   print('gen',gen,'min/median/max gain',np.quantile(r[:,4],[0,.5,1]),'median frozen gain',np.median(r[:,6]),'median transient, period',np.median(r[:,2:4],axis=0),'positive',(r[:,4]>0).sum())
