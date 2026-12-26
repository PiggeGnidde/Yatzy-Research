# Check the host model against the scheduled z10 ROM computation on sampled training rows.
import numpy as np
rng=np.random.default_rng(328)
data=np.memmap('train.bin','f','r').reshape(-1,7)
m,r,u=data[rng.integers(len(data),size=20000),:3].T.astype(int)
i=np.where(u<36,u//6,u-30);f=np.where(i<6,i+1,0);c=np.where(f,u%6,0)
b=m[:,None]>>np.arange(15)&1;w=b[:,:6]@np.arange(1,7);d=r-3*w;g=r-f*c;l=w-f
X=np.c_[128*b,128*np.eye(15,dtype=int)[i],128*np.eye(6,dtype=int)[c],2*r,8*w,16*d,2*g,8*l,16*(g-3*l),128*(g<=0),128*(g>5*l),128*(r==0),128*(r>5*w),8*b.sum(1),32*(g-3*l).clip(-5,5),32*d.clip(-5,5),16*(g-5*l).clip(-6,6),16*(r-5*w).clip(-6,6),np.full(len(i),128)]
W=np.array(open('r32_16_8.txt').read().split()[3:],int)
def act(x):return ((x+32)>>6).clip(0,4095)
def pack(x):return ((act(x)+4)>>3).clip(0,511)*8
ref=act(pack(X@W[:1664].reshape(52,32))@W[1664:2176].reshape(32,16))@W[-16:]
rom=np.array([int(a,16) for a in open('dreplay/weights.hex')]);rom=(rom&255)*np.where(rom&256,-1,1)
ids=np.tile(np.r_[0:15,15,30,36:52],(len(X),1));ids[:,15]+=i;ids[:,16]+=c
val=np.take_along_axis(X,ids,axis=1)
res=np.zeros_like(ref)
for t in range(0,16,4):
 z=np.zeros((len(X),4),int)
 for j in range(32):
  h=pack((val*rom[64*j+ids]).sum(1))
  z+=h[:,None]*rom[2048+32*np.arange(t,t+4)+j]
  assert abs(z).max()<2**22
 res+=act(z)@rom[3840+t:3844+t]
assert (res==ref).all()
print('raw output matches',len(X),'rows')
