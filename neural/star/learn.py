import numpy as np,sys,json
from pathlib import Path
data=np.memmap('matched',mode='r',dtype='f').reshape(-1,2,65)
grid=np.array([-86,-50,-30,-18,-10,-5,-2,0,2,5,10,18,30,50,86],dtype='f')/32
row=np.repeat(np.r_[0:23,32:54],np.r_[[64]*23,[23]*21,21])
col=np.r_[np.tile(np.arange(64),23),np.tile(np.arange(23),21),np.arange(21)]
def link(g):
 shift,poly,cut,bit,inv=g
 s=row.copy()
 for _ in range(shift):s=(s*2&127)^((s>>6)*poly)
 addr=s^col
 # evolve connectivity by pruning a row/column bit combination in hidden layers
 off=((row<53)&((row>>cut&1)==1)&((col>>bit&1)==inv)) if cut>=0 else np.zeros(len(row),bool)
 return addr,off
def run(g,steps,K,seed,tag=None):
 rng=np.random.default_rng(seed)
 idx,off=link(g)
 w=rng.normal(0,.18,128+1976).astype('f')
 a=c=0;sel=np.zeros(1976,bool);importance=np.zeros(1976)
 def act(x):
  u=np.sqrt(x*x+.0625)
  return .53125*x+.46875*u,.53125+.46875*x/u
 def forward(batch,v):
  x=batch[:,:64];A=v[:1472].reshape(23,64);B=v[1472:-21].reshape(21,23);C=v[-21:]
  h,dh=act(x@A.T);z,dz=act(h@B.T)
  e=z@C-batch[:,64];d=e[::2]-e[1::2]
  return d,x,h,dh,z,dz,e,B,C
 val=data[-4096:].reshape(-1,65);best=1e9
 for step in range(steps):
  p=step/steps
  batch=data[rng.integers(len(data)-4096,size=160)].reshape(-1,65)
  raw=w[idx].copy();raw[off]=0;raw[sel]=w[128:][sel]
  q=grid[np.searchsorted((grid[1:]+grid[:-1])*.5,raw)]
  t=min(1.,max(0.,(p-.27)/.57))
  d,x,h,dh,z,dz,e,B,C=forward(batch,raw+(q-raw)*t)
  gd=np.clip(d,-1.2,1.2)
  u=np.stack([gd,-gd],1).ravel()+.04*np.clip(e,-1.5,1.5)
  gb=u[:,None]*C*dz;ga=(gb@B)*dh
  grad=np.r_[(ga.T@x).ravel(),(gb.T@h).ravel(),u@z]
  if K and p<.48:
   importance=.98*importance+.02*grad
   if step%250==249 and p>=.12:
    n=min(K-sel.sum(),max(1,K//12))
    take=np.argsort(np.where(sel,-1,abs(importance)))[::-1][:n]
    sel[take]=True;w[128+take]=raw[take]
  grad=np.r_[np.bincount(idx,grad*(~(off|sel)),minlength=128),grad*sel].astype('f')
  a=.9*a+.1*grad;c=.995*c+.005*grad**2
  w-=.003*(.025+.975*(1-p)**.7)*a/(np.sqrt(c)+1e-6)
  if step==steps-1 or (tag and p>=.84 and step%200==199):
   score=abs(forward(val,q)[0]).mean()
   if score<best:
    best=float(score)
    if tag:
     base=grid[np.searchsorted((grid[1:]+grid[:-1])*.5,w[:128]-.0)]
     for i in np.flatnonzero(~(off|sel)):base[idx[i]]=q[i]
     patch={str(int(row[i]*64+col[i])):int(q[i]*32) for i in np.flatnonzero(sel) if q[i]!=(0 if off[i] else base[idx[i]])}
     Path(tag+'.json').write_text(json.dumps(dict(g=g,base=(base*32).astype(int).tolist(),patch=patch,score=best)))
     np.savetxt(tag+'.w',np.rint(q*32),fmt='%d')
 return best
if __name__=='__main__':
 if sys.argv[1]=='evo':
  import random
  random.seed(711)
  pop=[(3,3,-1,0,0)]
  options=[range(1,7),range(1,128,2),range(-1,5),range(5),range(2)]
  archive={}
  for generation in range(5):
   while len(pop)<10:
    g=list(random.choice(pop[:3]))
    for _ in range(random.randint(1,5)):
     k=random.randrange(5);g[k]=random.choice(options[k])
    if tuple(g) not in archive and tuple(g) not in pop:pop.append(tuple(g))
   for g in pop:
    if g not in archive:archive[g]=run(g,650,0,912)
   pop=sorted(archive,key=archive.get)[:3];print(generation,[(g,archive[g]) for g in pop],flush=True)
  Path('best').write_text(json.dumps(pop[0]))
 else:
  g=[3,49,4,2,1] if sys.argv[1].startswith('cut') else json.loads(Path('best').read_text()) if sys.argv[1].startswith('e') else [3,3,-1,0,0]
  print(run(g,24000,int(sys.argv[2]),770,sys.argv[1]))
