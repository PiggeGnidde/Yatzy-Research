exec(open('refine.py').read().split('def fit')[0])
raw=np.array(open('r32_16_8.txt').read().split()[3:],dtype='f')
base=[raw[:1664].reshape(52,32)/64,raw[1664:-16].reshape(32,16)/64,raw[-16:,None]/128]
gap=a[:,5]
starts=np.flatnonzero(np.r_[True,a[1:,6]!=a[:-1,6]])
bestrow=starts+np.minimum.reduceat(np.where(gap<.0001,np.arange(len(gap)),len(a)),starts)-starts
assert max(bestrow)<len(a)
opt=np.repeat(bestrow,np.diff(np.r_[starts,len(a)]))
print('fractions',[(g,(gap>g).mean()) for g in [1,3,5,10]],flush=True)
def forward(x,P):
 h=((x@P[0]*128+0.5).clip(0,4095)//1+4)//8
 h=h.clip(0,511)/16
 z=((h@P[1]*128+0.5).clip(0,4095)//1)/128
 return h,z,z@P[2]
def fit(job):
 name,size,mode=job
 W=[u.copy() for u in base];A=[0]*3;B=[0]*3
 rng=np.random.default_rng(692)
 if size:
  vals=np.unique(np.rint(127*np.linspace(0,1,size)**1.39))
  while len(vals)<size:
   vals=np.sort(np.r_[vals,min(set(range(128))-set(vals))])
  lut=vals[abs(np.arange(128)[:,None]-vals).argmin(1)].astype('f')
 M=[64,64,128];best=999
 for t in range(26000):
  P=[]
  for j,(w,m) in enumerate(zip(W,M)):
   v=np.rint(w*m)
   if size and j<2:
    q=min(1.,t/8500)
    v=(1-q)*v+q*np.sign(v)*lut[np.abs(v).astype(int)]
   P.append(v/m)
  ix=rng.integers(len(a)-60000,size=256)
  if mode==2:ix=np.r_[ix,opt[ix]]
  x=X[ix];h,z,o=forward(x,P)
  de=wt[ix]*(o-y[ix]).clip(-.1,.1)
  if mode:de*=np.where(gap[ix,None]>5,.02,1)
  if mode==2:
   g=gap[ix[:256],None]
   grad=(o[:256]-o[256:]-((a[ix[:256],3]-a[ix[256:],3])/12)[:,None]-g/12*.65).clip(0,.15)*np.minimum(g,2)*.55
   de[:256]+=grad;de[256:]-=grad
  dz=(de@P[2].T)*(z>0);dh=(dz@P[1].T)*(h>0)
  for j,gr in enumerate([x.T@dh,h.T@dz,z.T@de]):
   A[j]=.9*A[j]+.1*gr;B[j]=.996*B[j]+.004*gr*gr
   W[j]=(W[j]-(.00048 if size else .00022)*(.015+.985*(1-t/26000)**1.2)*A[j]/(np.sqrt(B[j])+1e-7)).clip(-127/M[j],127/M[j])
  if t%2500==2499 and t>=9000:
   err=forward(X[-50000:],P)[2]-y[-50000:]
   cost=np.average(abs(err)*12,weights=wt[-50000:])
   print(name,t,cost,flush=True)
   if cost<best:
    best=cost
    with open(name+'.txt','w') as f:
     print(32,16,8,file=f)
     for p,m in zip(P,M):np.savetxt(f,np.rint(p*m),fmt='%d')
if __name__=='__main__':mp.Pool(6).map(fit,[('control',0,0),('ignore',0,1),('pair',0,2),('book16',16,0),('book32',32,0),('book64',64,0)])
