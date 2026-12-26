import numpy as np,multiprocessing as mp
exec(open('nn.py').read().split('W=[')[0])
v=np.fromfile('net.bin','f')
T=[v[:4992].reshape(52,96),v[4992:-64].reshape(96,64),v[-64:].reshape(-1,1)]
for lo in range(0,len(a),32768):
 s=slice(lo,lo+32768)
 y[s]=.35*y[s]+.65*(((X[s]@T[0]).clip(0)@T[1]).clip(0)@T[2])
for j,x in enumerate([r/64,w/16,d/8,g/64,l/16,(g-3*l)/8,g<=0,g>5*l,r==0,r>5*w,b.sum(1)/16,(g-3*l).clip(-5,5)/4,d.clip(-5,5)/4,(g-5*l).clip(-6,6)/8,(r-5*w).clip(-6,6)/8,np.ones(len(a))]):X[:,36+j]=x
def fit(job):
 H,K,n=job;name=f's{H}_{K}_{n}'
 rng=np.random.default_rng(128)
 W=[rng.normal(size=(m,p)).astype('f')*(2/m)**.5 for m,p in [(52,H),(H,K),(K,1)]]
 A=[0]*3;B=[0]*3;M=[2**(n-2),2**(n-2),128];best=100
 for t in range(55000):
  q=min(1.,max(0.,(t-33000)/12000))
  P=[w+q*(np.rint(w*m)/m-w) for w,m in zip(W,M)] if q else W
  ix=rng.integers(len(a)-60000,size=384);x=X[ix];h=(x@P[0]).clip(0,31.99)
  if q==1:h=np.rint(h*128)/128
  z=(h@P[1]).clip(0,31.99)
  if q==1:z=np.rint(z*128)/128
  e=z@P[2]-y[ix]
  de=wt[ix]*e.clip(-.10,.10);dz=(de@P[2].T)*(z>0);dh=(dz@P[1].T)*(h>0)
  for j,gr in enumerate([x.T@dh,h.T@dz,z.T@de]):
   A[j]=.9*A[j]+.1*gr;B[j]=.998*B[j]+.002*gr*gr
   W[j]=(W[j]-.0019*(.01+.99*(1-t/55000)**1.35)*A[j]/(np.sqrt(B[j])+1e-7)).clip(-1.99,1.99)
  if t%2500==2499:
   er=(((X[-60000:]@P[0]).clip(0)@P[1]).clip(0)@P[2]-y[-60000:])*12
   cost=np.average(abs(er),weights=wt[-60000:])
   print(name,t,cost,flush=True)
   if q==1 and cost<best:
    best=cost
    with open(name+'.txt','w') as fp:
     print(H,K,n,file=fp)
     for p,m in zip(P,M):np.savetxt(fp,np.rint(p*m),fmt='%d')
if __name__=='__main__':
 mp.Pool(6).map(fit,[(16,8,7),(24,12,7),(32,16,6),(32,16,8),(40,20,7),(48,24,7)])
