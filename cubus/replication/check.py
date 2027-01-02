"""Fresh rolls, fresh timing. Keep the four-symbol readouts and circuits frozen."""
import numpy as np,sys,hashlib
from pathlib import Path
src=Path(sys.argv[1])
x,t,m=np.fromfile(src,np.uint8).reshape(-1,3).T
assert (t==2).sum()==30000
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
f=x[s[:-1]]-1
z=np.random.default_rng(8731).lognormal(-.45**2/2,.45,len(t))
w=np.add.reduceat(z*np.choose(t,[2,5,20]),s[:-1])
ticks=np.maximum(1,np.rint(w*4)).astype(int)
lines=[]
def note(*v):lines.append(' '.join(map(str,v)))
note('events_SHA256',hashlib.sha256(src.read_bytes()).hexdigest())
note('landings',len(f))
for scale in (False,True):
 n=4096
 B=len(f)//n
 face=f[:n*B].reshape(B,n)
 clock=np.minimum(63,np.rint(w[:n*B]*4)).astype(int).reshape(B,n)
 score=np.zeros((B,6),int)
 med=np.zeros(B,int)
 for i in range(n):
  d=np.sign(clock[:,i]-med)
  med+=d
  ix=np.arange(B),face[:,i]
  score[ix]=np.clip(score[ix]+d,-128,127)
  if scale:
   reset=np.max(abs(score),axis=1)>=127
   score[reset]=np.trunc(score[reset]/2)
 top=score==score.max(1)[:,None]
 note('rescale',scale,'blocks',B,'P(top6)',round((top[:,5]/top.sum(1)).mean(),5),'strict',int((np.diff(score,axis=1)>0).all(1).sum()))
# Reconstruct training prior from WP1. Calibration of all alarms is frozen.
_,t0,m0=np.fromfile('../wp1/events',np.uint8).reshape(-1,3).T
s0=np.r_[0,np.flatnonzero((m0>0)|(t0>0))+1]
stop=np.flatnonzero(t0==2)[19999]+1
k=np.searchsorted(s0,stop)
z0=np.random.default_rng(42).lognormal(-.45**2/2,.45,len(t0))
w0=np.add.reduceat(z0*np.choose(t0,[2,5,20]),s0[:-1])[:k]
base=(k+.5)/(np.maximum(1,np.rint(w0*4)).sum()+1)
y=np.bincount(ticks)[1:]
risk=y[::-1].cumsum()[::-1]
def loss(p):return -(y*np.log2(p)+(risk-y)*np.log2(1-p)).sum()/len(ticks)
for world in ['blank','mixed','equal']:
 if world=='equal':
  base=(k+.5)/(8*s0[k]+1)
  ticks=8*np.diff(s)
  y=np.bincount(ticks)[1:]
  risk=y[::-1].cumsum()[::-1]
 gains=[]
 for row in np.loadtxt('../wp2b/'+world+'.net'):
  if row[1]!=350:continue
  regs=[0]*7
  genes=row[8:].astype(int).tolist()
  ps=[]
  for j in range(len(y)):
   v=regs.copy()
   for i in range(0,72,3):
    a,b,table=genes[i:i+3]
    v.append((table>>(v[a]+2*v[b]))&1)
   regs=[v[q] for q in genes[72:79]]
   ps.append(row[4+v[genes[79]]+2*v[genes[80]]])
  gains.append(loss(base)-loss(np.asarray(ps)))
 note(world,'fixed networks',len(gains),'gain bits/wait min median max',*np.round(np.quantile(gains,[0,.5,1]),7))
print(*lines,sep='\n')
Path('validation.txt').write_text('\n'.join(lines)+'\n')
