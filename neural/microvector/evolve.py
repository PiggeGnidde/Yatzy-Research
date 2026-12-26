import numpy as np, random, json, sys, multiprocessing as mp
from pathlib import Path
data=np.memmap('pairs',mode='r',dtype='f').reshape(-1,2,46)
def fit(job):
 tag,prog,steps=job
 rng=np.random.default_rng(451)
 w=np.loadtxt('child1.net',skiprows=1,dtype='f')/32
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
  x=data[rng.integers(len(data)-2048,size=112)].reshape(-1,46)
  extra=int(rng.choice([0,0,0,1,2,3])) if prog[-1][0] else 0
  e,z=run(x,p,extra)
  d=(e[::2]-e[1::2]).clip(-.5,.5)
  de=np.stack([d,-d],1).ravel()+.12*e.clip(-.5,.5)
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
  w=(w-.0025*(.04+.96*(1-step/steps)**.7)*a/(np.sqrt(b)+1e-6)).clip(-3.96,3.96)
  if step==steps-1 or step%400==399:
   val=data[-2048:].reshape(-1,46)
   e,_=run(val,p,0);f,_=run(val,p,3)
   def diff(y):return y[::2]-y[1::2]
   cost=float(8*np.mean(.75*abs(diff(e))+.25*abs(diff(f))+.15*abs(diff(f-e))))+.001*len(prog)
   if cost<best:
    best=cost
    with open(tag+'.net','w') as fp:
     print(16,len(prog),16,0,file=fp)
     np.savetxt(fp,np.rint(p*32),fmt='%d')
     for op in prog:print(*op,file=fp)
 return best,tag,prog
def mutate(p):
 p=p.copy()
 if random.random()<.25 and len(p)<8:p.insert(random.randrange(1,len(p)),random.choice(p))
 if random.random()<.2 and len(p)>4:p.pop(random.randrange(1,len(p)-1))
 for _ in range(random.randint(1,4)):
  i=random.randrange(1,len(p));m,c,g=p[i];bit=1<<random.randrange(16)
  op=random.randrange(5)
  if op<3:m^=bit
  elif op==3:m&=~bit;c^=bit
  else:g=random.choice([.5,1,2])
  p[i]=(m,c&~m,g)
 return p
if __name__=='__main__':
 random.seed(265)
 base=[(65535,0,1)]*3
 pop=[base+[(1<<j,0,1)] for j in [0,4,8,13]]+[base+[(255,0,1)],base+[(65535,0,.5)]]
 pool=mp.Pool(6);results=[];seen=set()
 for gen in range(6):
  batch=[('p%d%d'%(gen,j),p,1200) for j,p in enumerate(pop)]
  results+=pool.map(fit,batch);results.sort()
  print(gen,results[:3],flush=True)
  seen.update(str(p) for p in pop);pop=[]
  while len(pop)<6:
   p=mutate(random.choice(results[:4])[2])
   if str(p) not in seen:pop.append(p);seen.add(str(p))
 Path('search.json').write_text(json.dumps(results))
 jobs=[('best'+str(i),r[2],16000) for i,r in enumerate(results[:4])]+[('fixed',base+[(0,0,1)],16000),('loop',base+[(65535,0,1)],16000)]
 print(pool.map(fit,jobs),flush=True)
