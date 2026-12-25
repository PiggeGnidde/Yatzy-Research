import numpy as np,sys
V=np.fromfile('V','<f8').reshape(-1,64)
raw=np.fromfile('states','<i4')
states=raw[:42000*60].reshape(-1,4)
score=raw[42000*60:42000*60+15*462].reshape(15,462)
ids=raw[-462*15:].reshape(462,15)-420
row=np.r_[np.arange(36)//6,np.arange(6,15)]
y=np.r_[(row[:36]+1)*(np.arange(36)%6),np.zeros(9,int)]
def features(m,r):
 m=m[:,None];r=r[:,None]
 bits=(m>>np.arange(15))&1
 W=(bits[:,:6]@np.arange(1,7))[:,None];d=r-3*W
 return np.hstack([bits*2-1,d.clip(-20,20)/10,r/32,W/10,bits.sum(1,keepdims=True)/7,(r==0),(r>5*W),(d>np.arange(-12,13)),(r<=np.unique(y)),(r-5*W>np.unique(5*(row[:36]+1)-y[:36])*-1),np.ones_like(r)]).astype('f')
def target(m,r):
 m=m[:,None];r=r[:,None];b=(r-y).clip(0)
 return (V[m^(1<<row),b]-V[m,r]+50*((r>0)&(b==0))).astype('f'),((m>>row)&1).astype('f')
def validate(w):
 m,r,j,b=states[-30000:].T;t,mask=target(m,r)
 sel=ids[j];z=features(m,r)
 for u in w[:-1]:z=np.maximum(z@u,0)
 pred=z@w[-1]*8+mean
 def moves(v):return (np.take_along_axis(v,sel,1)+score[:,j].T)-1000*(1-((m[:,None]>>np.arange(15))&1))
 f=moves(t);idx=np.arange(len(j));best=f.max(1)
 print('local',15*(best-f[idx,moves(pred).argmax(1)]).mean(),15*(best-f[idx,b]).mean(),flush=True)
rng=np.random.default_rng(1525)
H=int(sys.argv[1]);steps=int(sys.argv[2])
m,r=states[:-30000,:2].T
x=features(m,r);t,mask=target(m,r);mean=((t*mask).sum(0)/mask.sum(0)).astype('f')
t=(t-mean)/8
sizes=[x.shape[1],H,H,H,45]
w=[rng.normal(size=(a,b)).astype('f')*np.float32((1.6/a)**.5) for a,b in zip(sizes,sizes[1:])]
a=[np.zeros_like(u) for u in w];b=[v.copy() for v in a]
print(sizes,flush=True)
for step in range(steps):
 ix=rng.integers(len(m),size=512);z=[x[ix]]
 for u in w[:-1]:z.append(np.maximum(0,z[-1]@u))
 e=(z[-1]@w[-1]-t[ix])*mask[ix]
 g=np.clip(e,-.45,.45)
 lr=.0015*(.08+.92*(1-step/steps)**.7)
 for l in reversed(range(len(w))):
  d=z[l].T@g
  if l:g=(g@w[l].T)*(z[l]>0)
  a[l]*=.9;a[l]+=.1*d;b[l]*=.995;b[l]+=.005*d*d
  w[l]-=lr*a[l]/(np.sqrt(b[l])+1e-6)
 if step%2000==1999 or step==steps-1:
  print(step,flush=True);validate(w)
  np.savez('model'+str(H),mean=mean,**{'w'+str(k):u for k,u in enumerate(w)})
