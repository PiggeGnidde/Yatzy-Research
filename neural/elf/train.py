import numpy as np,sys
b=int(sys.argv[1]);M=1<<b
rng=np.random.default_rng(763+b)
data=np.memmap('data',mode='r',dtype='f').reshape(-1,65)
def address(row,i,bank):
 s=row+32*bank
 for j in range(3):s=((s<<1)&(M-1))^(3 if s>>(b-1) else 0)
 return s^i
ix=np.array([address(j,i,k) for k,n,m in [(0,23,64),(1,21,23)] for j in range(n) for i in range(m)]+[address(21,i,1) for i in range(21)])
w=rng.normal(0,.18,M).astype('f')
grid=np.array([-86,-50,-30,-18,-10,-5,-2,0,2,5,10,18,30,50,86],dtype='f')/32
def act(x):
 u=np.sqrt(x*x+.0625)
 return .53125*x+.46875*u,.53125+.46875*x/u
a=c=0
for step in range(20000):
 batch=data[rng.integers(len(data),size=384)];x=batch[:,:64]
 q=grid[np.abs(w[:,None]-grid).argmin(1)]
 t=min(1.,max(0.,(step-6000)/10000))
 v=(w+(q-w)*t)[ix]
 A=v[:1472].reshape(23,64);B=v[1472:-21].reshape(21,23);C=v[-21:]
 h,dh=act(x@A.T);z,dz=act(h@B.T)
 e=z@C-batch[:,64];g=np.clip(e,-1.5,1.5)
 gb=g[:,None]*C*dz;ga=(gb@B)*dh
 grad=np.bincount(ix,np.r_[(ga.T@x).ravel(),(gb.T@h).ravel(),g@z],minlength=M).astype('f')
 a=.9*a+.1*grad;c=.995*c+.005*grad**2
 w-=.0025*(.03+.97*(1-step/20000)**.7)*a/(np.sqrt(c)+1e-6)
 if step%1000==999:
  print(step,np.mean(abs(e)),flush=True)
  np.savetxt('weights'+str(b),np.rint(q*32),fmt='%d')
