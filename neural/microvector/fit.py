import numpy as np,sys,json,random
from pathlib import Path
data=np.memmap('pairs',mode='r',dtype='f').reshape(-1,2,46)
def fit(g,steps,tag=None):
 h,t,f,seed=g
 rng=np.random.default_rng(451)
 mask=np.zeros((h,h),'f')
 if t>1:
  links=np.random.default_rng(seed)
  for j in range(h):mask[links.choice(h,f,replace=False),j]=1
 w=rng.normal(0,.14,(45+h+1,h)).astype('f')
 w[45:-1]*=mask
 a=b=0
 validation=data[-2048:].reshape(-1,46)
 def run(x,p):
  r=p[45:-1];base=x[:,:45]@p[:45];z=[np.zeros_like(base)]
  for i in range(t):
   y=(base+z[-1]@r).clip(0,255/32)
   if quant==1:y=np.floor(y*32+.5)/32
   z.append(y)
  err=z[-1]@p[-1]-x[:,45]/8
  return err,z
 best=1e6
 for step in range(steps):
  quant=min(1.,max(0.,(step/steps-.55)*4))
  p=w+(np.floor(w*32+.5)/32-w)*quant
  x=data[rng.integers(len(data)-2048,size=144)].reshape(-1,46)
  e,z=run(x,p)
  d=(e[::2]-e[1::2]).clip(-.5,.5)
  de=np.stack([d,-d],1).ravel()+.18*e.clip(-.5,.5)
  grad=np.zeros_like(w);grad[-1]=de@z[-1]
  dy=de[:,None]*p[-1];dx=0
  for i in reversed(range(t)):
   dy*=((z[i+1]>0)&(z[i+1]<255/32))
   dx=dx+dy
   grad[45:-1]+=z[i].T@dy
   dy=dy@p[45:-1].T
  grad[:45]=x[:,:45].T@dx;grad[45:-1]*=mask
  a=.9*a+.1*grad;b=.995*b+.005*grad**2
  w=(w-.004*(.03+.97*(1-step/steps)**.7)*a/(np.sqrt(b)+1e-6)).clip(-3.96,3.96)
  if step==steps-1 or (tag and quant==1 and step%200==199):
   e,z=run(validation,p);cost=float(abs(e[::2]-e[1::2]).mean()*8)
   if cost<best:
    best=cost
    if tag:
     with open(tag+'.net','w') as fp:
      print(*g,file=fp)
      np.savetxt(fp,np.rint(p*32),fmt='%d')
 return best
if sys.argv[1]=='evo':
 random.seed(916)
 pop=[(8,3,4,0),(8,5,8,1),(4,2,2,2),(6,3,3,3)]
 scores={}
 for gen in range(5):
  while len(pop)<9:
   h,t,f,s=random.choice(pop[:3]);op=random.randrange(4)
   if op==0:h=random.choice([4,6,8])
   if op==1:t=random.choice([2,3,4,5,7])
   if op==2:f=random.randint(1,h)
   if op==3:s=random.randrange(10000)
   g=h,t,min(h,f),s
   if g not in pop and g not in scores:pop.append(g)
  for g in pop:
   if g not in scores:scores[g]=fit(g,1100)
  pop=sorted(scores,key=lambda g:scores[g]+.02*g[0]+.001*g[0]*g[2])[:3]
  print(gen,len(scores),[(g,scores[g])for g in pop],flush=True)
 Path('elite').write_text(json.dumps(pop))
else:
 tag=sys.argv[1]
 g=json.loads(Path('elite').read_text())[int(tag[1])] if tag.startswith('e') else list(map(int,sys.argv[2:]))
 print(tag,g,fit(g,18000,tag))

