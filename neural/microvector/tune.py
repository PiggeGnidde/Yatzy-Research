import numpy as np, random, json, sys, multiprocessing as mp
from pathlib import Path
data=np.memmap('hard.bin',mode='r',dtype='f').reshape(-1,8,47)
def fit(job):
 tag,prog,steps,temp=job
 rng=np.random.default_rng(451)
 w=np.loadtxt('best2.net',skiprows=1,max_rows=62,dtype='f')/32
 a=b=0
 ops=[]
 for mask,clear,gain in prog:
  update=np.array([mask>>j&1 for j in range(16)],'f')
  keep=np.array([1-(clear>>j&1) for j in range(16)],'f')*(1-update)
  ops.append((update,keep,gain))
 def run(x,p,extra):
  base=x[:,:45]@p[:45];z=[np.zeros_like(base)]
  for up,k,g in ops+[ops[-1]]*extra:
   y=(base+(z[-1]@p[45:-1])*g).clip(0,255/32)
   z.append(np.floor(y*32+.5)/32*up+z[-1]*k)
  return z[-1]@p[-1]-x[:,45]/8,z
 best=1e6
 for step in range(steps):
  p=np.floor(w*32+.5)/32
  x=data[rng.integers(len(data)-2048,size=36)].reshape(-1,47)
  extra=int(rng.choice([0,0,0,1,2,3])) if prog[-1][0] else 0
  e,z=run(x,p,extra)
  def sm(q):
   q=q.reshape(-1,8)/temp
   r=np.exp(q-q.max(1,keepdims=True))
   return (r/r.sum(1,keepdims=True)).ravel()
  target=x[:,45]+x[:,46]
  de=sm(target+8*e)-sm(target)+.035*e.clip(-.5,.5)
  grad=np.zeros_like(w);grad[-1]=de@z[-1]
  dy=de[:,None]*p[-1];dx=0
  for i in reversed(range(len(z)-1)):
   up,k,g=ops[min(i,len(ops)-1)]
   dz=dy*up*((z[i+1]>0)&(z[i+1]<255/32))
   dx=dx+dz
   grad[45:-1]+=(z[i].T@dz)*g
   dy=dy*k+(dz@p[45:-1].T)*g
  grad[:45]=x[:,:45].T@dx
  a=.9*a+.1*grad;b=.995*b+.005*grad**2
  w=(w-.0014*(.04+.96*(1-step/steps)**.7)*a/(np.sqrt(b)+1e-6)).clip(-3.96,3.96)
  if step==steps-1 or step%400==399:
   val=data[-2048:].reshape(-1,47)
   e,_=run(val,p,0);f,_=run(val,p,3)
   def loss(err):
    q=(val[:,45]+val[:,46]).reshape(-1,8)
    return (q.max(1)-q[np.arange(len(q)),(q+8*err.reshape(-1,8)).argmax(1)]).mean()
   cost=float(loss(e)*.75+loss(f)*.25)
   if cost<best:
    best=cost
    with open(tag+'.net','w') as fp:
     print(16,len(prog),16,0,file=fp)
     np.savetxt(fp,np.rint(p*32),fmt='%d')
     for op in prog:print(*op,file=fp)
 return best,tag,prog
if __name__=='__main__':
 p=[(65535,0,1),(63487,0,1),(65535,0,.5),(10240,0,1)]
 jobs=[('tune'+str(i),p,12000,t) for i,t in enumerate([.35,.8,1.5])]
 jobs.extend([('tune3',p[:-1]+[(10240|256,0,1)],12000,.8),('tune4',p[:-1]+[(10240,0,.5)],12000,.8),('tune5',p[:-1]+[(10240,0,1)]*2,12000,.8)])
 print(mp.Pool(6).map(fit,jobs))
