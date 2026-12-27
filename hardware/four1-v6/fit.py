import numpy as np,sys
N=int(sys.argv[1])
x=np.fromfile('pairs.bin','i4').reshape(-1,75)
print(x.shape,flush=True)
i=np.flatnonzero(x[:,74]!=1)
p=np.arange(len(x))
start=np.maximum.accumulate(np.where(np.r_[True,x[:-1,74]==1],p,0))
# Choose top neural+forest prediction per group as a common reference
best=np.zeros(len(x),dtype=int)-999999
np.maximum.at(best,start,x[:,70])
idx=np.zeros(len(x),dtype=int)
np.maximum.at(idx,start,p*(x[:,70]==best[start]))
a=np.flatnonzero(idx[start]!=p)
b=idx[start[a]]
gap=x[b,70]-x[a,70]
take=np.random.default_rng(2029).choice(len(a),min(len(a),430000),replace=False)
a,b,gap=a[take],b[take],gap[take]
w=(1/(1+gap/300)/(x[start[a],74]**.45)).astype(float)
t=np.clip((x[b,71]-x[a,71])-gap,-950,950).astype(float)
t+=gap-(x[b,73]-x[a,73])
z=(x[b,:21]-x[a,:21]).astype(float)
leaf=np.arange(N)*32
l=(x[a,21:21+N]+leaf).T.copy()
h=(x[b,21:21+N]+leaf).T.copy()
orig=np.array([int(y,16) for y in open('res.hex')],dtype=np.uint8).view('i1').reshape(48,64)
y=orig[:N,32:].astype(float)*2
bias=np.zeros(16)
A=x[a,69];B=x[b,69]
pred=np.zeros_like(t)
for i in range(N):pred+=y[i,h[i]%32]-y[i,l[i]%32]
e=t-pred
Q=z.T@(w[:,None]*z)
d=np.zeros(21)
for step in range(10):
 r=e*w
 v=z.T@r
 for it in range(4):
  for j in range(21):
   delta=round((v[j]-d[j]*200000)/(Q[j,j]+200000))
   v-=delta*Q[j];d[j]+=delta
 e=t-pred-z@d
 for i in np.random.default_rng(step).permutation(N):
  u=h[i]%32;v=l[i]%32
  g=w*(u!=v)
  grad=np.bincount(u,g*e,32)-np.bincount(v,g*e,32)
  diag=np.bincount(u,g,32)+np.bincount(v,g,32)
  a0=y[i].copy()
  y[i]=np.clip(y[i]+.7*(grad-50*y[i])/(diag+50),-254,254)
  dy=y[i]-a0
  upd=dy[u]-dy[v];pred+=upd;e-=upd
 print(N,step,np.sqrt(np.average(e**2,weights=w)),d,flush=True)
orig[:N,32:]=np.rint(y/2).astype(int)
np.savetxt('f%d.hex'%N,orig[:N].view('u1').flatten(),fmt='%02x')
np.savetxt('d%d.txt'%N,d,fmt='%d')
