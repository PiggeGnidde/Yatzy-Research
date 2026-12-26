exec(open('refine.py').read().split('def fit')[0])
target=a[:,4:5]/12
def train(job):
 name,delta,alpha,kind=job
 rng=np.random.default_rng(814)
 W=np.array(open('r32_16_8.txt').read().split()[3:],dtype='f')
 W=[W[:1664].reshape(52,32)/64,W[1664:2176].reshape(32,16)/64,W[2176:].reshape(16,1)/128]
 # alternate readout and row-conditioning offset
 W+=[W[2].copy()*(1-delta),np.zeros((1,32),'f')]
 M=[64,64,128,128,64];A=[0]*5;B=[0]*5;best=1e6
 for t in range(33000):
  P=[np.rint(p*m)/m for p,m in zip(W,M)]
  ix=rng.integers(len(a)-60000,size=256);x=X[ix];dy=wt[ix]
  base=x@P[0];gr=[0]*5
  for role in [0,1]:
   h=np.rint((base+role*P[4]).clip(0,31.9375)*16)/16
   z=np.rint((h@P[1]).clip(0,31.99)*128)/128
   e=z@P[2+role]-(target[ix]-delta*y[ix] if role else y[ix])
   de=dy*e.clip(-.1,.1)*(alpha if role else 1)
   dz=(de@P[2+role].T)*(z>0);dh=(dz@P[1].T)*(h>0)
   gr[2+role]=z.T@de;gr[1]+=h.T@dz;gr[0]+=x.T@dh
   if role:gr[4]=dh.sum(0,keepdims=True)
  for j,g in enumerate(gr):
   A[j]=.9*A[j]+.1*g;B[j]=.995*B[j]+.005*g*g
   W[j]=(W[j]-.00045*(.01+.99*(1-t/33000)**1.2)*A[j]/(np.sqrt(B[j])+1e-7)).clip(-1.98,1.98)
  if kind:
   # blocks of eight inputs share their signed high-level values with one preceding block
   for i in range(1,kind+1):
    j=2*i-1;k=j-1;mix=min(1.,t/17000)
    v=(W[0][:,j]-W[0][:,k])/2
    W[0][:,j]+=mix*(v-W[0][:,j]);W[0][:,k]+=mix*(-v-W[0][:,k])
  if t%1500==1499 and t>=18000:
   errors=[]
   for role in [0,1]:
    h=np.rint((X[-30000:]@P[0]+role*P[4]).clip(0,31.9375)*16)/16
    z=np.rint((h@P[1]).clip(0,31.99)*128)/128
    er=z@P[2+role]-(target[-30000:]-delta*y[-30000:] if role else y[-30000:])
    errors.append(np.average(abs(er)*12,weights=wt[-30000:]))
   print(name,t,errors,flush=True)
   cost=errors[0]+.35*errors[1]
   if cost<best:
    best=cost
    with open(name+'.txt','w') as fp:
     print(32,16,8,file=fp)
     for p,m in zip(P,M):np.savetxt(fp,np.rint(p*m),fmt='%d')
     print(delta,file=fp)
if __name__=='__main__':mp.Pool(4).map(train,[('t0',0,.22,0),('t1',1,.15,0),('t2',0,.06,0),('t3',0,.18,2)])
