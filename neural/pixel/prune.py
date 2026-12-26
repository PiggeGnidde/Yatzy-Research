exec(open('refine.py').read().split('def fit')[0])
def fit(job):
 H,K,n,cut=job;name=f'p{H}_{K}_{n}_{cut}'
 rng=np.random.default_rng(998)
 vals=np.array(open(f'r{H}_{K}_{n}.txt').read().split()[3:],dtype='f')
 M=[64,64,128]
 W=[vals[:52*H].reshape(52,H)/64,vals[52*H:-K].reshape(H,K)/64,vals[-K:].reshape(K,1)/128]
 A=[0]*3;B=[0]*3;best=1e6
 for t in range(31000):
  if t<=18000 and t%500==0:
   masks=[]
   for w0 in W[:2]:
    rank=np.argsort(np.abs(w0).ravel());m0=np.ones_like(w0);m0.ravel()[rank[:int(len(rank)*cut/100*(1-(1-t/18000)**2))]]=0;masks.append(m0)
   masks.append(1)
  P=[np.rint(w0*m)/m*mask for w0,m,mask in zip(W,M,masks)]
  ix=rng.integers(len(a)-60000,size=384);x=X[ix];h=np.rint((x@P[0]).clip(0,31.99)*128)/128
  z=np.rint((h@P[1]).clip(0,31.99)*128)/128;e=z@P[2]-y[ix]
  de=wt[ix]*e.clip(-.10,.10);dz=(de@P[2].T)*(z>0);dh=(dz@P[1].T)*(h>0)
  for j,gr in enumerate([x.T@dh,h.T@dz,z.T@de]):
   A[j]=.9*A[j]+.1*gr;B[j]=.998*B[j]+.002*gr*gr
   W[j]=(W[j]-.00036*(.015+.985*(1-t/31000))*A[j]/(np.sqrt(B[j])+1e-7)).clip(-1.99,1.99)*masks[j]
  if t>=18000 and t%1000==999:
   er=(((X[-60000:]@P[0]).clip(0)@P[1]).clip(0)@P[2]-y[-60000:])*12
   cost=np.average(abs(er),weights=wt[-60000:])
   print(name,t,cost,flush=True)
   if cost<best:
    best=cost
    with open(name+'.txt','w') as fp:
     print(H,K,n,file=fp)
     for p,m in zip(P,M):np.savetxt(fp,np.rint(p*m),fmt='%d')
if __name__=='__main__':mp.Pool(4).map(fit,[(32,16,8,35),(32,16,8,55),(36,16,8,45),(36,16,8,60)])
