import numpy as np
rng=np.random.default_rng(128)
a=np.fromfile('train.bin','f').reshape(-1,7)
m,r,u=a[:,:3].T.astype('i')
i=np.where(u<36,u//6,u-30);f=np.where(i<6,i+1,0);c=np.where(f,u%6,0)
b=m[:,None]>>np.arange(15,dtype='i')&1
w=b[:,:6]@np.arange(1,7,dtype='i');d=r-3*w;g=r-f*c;l=w-f
X=np.empty((len(a),52),'f')
X[:,:15]=b;X[:,15:30]=np.eye(15,dtype='f')[i];X[:,30:36]=np.eye(6,dtype='f')[c]
for j,x in enumerate([r/63,w/21,d/10,g/63,l/21,(g-3*l)/10,g<=0,g>5*l,r==0,r>5*w,b.sum(1)/15,(g-3*l).clip(-5,5)/5,d.clip(-5,5)/5,(g-5*l).clip(-6,6)/6,(r-5*w).clip(-6,6)/6,np.ones(len(a))]):X[:,36+j]=x
y=a[:,3:4]/12;wt=(.08+.92*np.exp(-a[:,5:6]/2))*(1-.5*a[:,6:7])
import sys
n=int(sys.argv[1])
v=np.fromfile('net.bin','f')
W=[v[:4992].reshape(52,96),v[4992:-64].reshape(96,64),v[-64:].reshape(64,1)]
M=[2**(n-2),2**(n-2),256]
lim=[2**(n-1)-1,2**(n-1)-1,160]
A=[0]*3;B=[0]*3
for t in range(16000):
 P=[np.rint((x*scale).clip(-l,l))/scale for x,scale,l in zip(W,M,lim)]
 ix=rng.integers(len(a)-60000,size=384);x=X[ix];h=(x@P[0]).clip(0);z=(h@P[1]).clip(0);e=z@P[2]-y[ix]
 de=wt[ix]*e.clip(-.12,.12);dz=(de@P[2].T)*(z>0);dh=(dz@P[1].T)*(h>0)
 for j,gr in enumerate([x.T@dh,h.T@dz,z.T@de]):
  A[j]=.9*A[j]+.1*gr;B[j]=.998*B[j]+.002*gr*gr
  W[j]-=.00055*(.035+.965*(1-t/16000)**1.1)*A[j]/(np.sqrt(B[j])+1e-7)
 if t%2000==1999:
  er=(((X[-60000:]@P[0]).clip(0)@P[1]).clip(0)@P[2]-y[-60000:])*12
  print(t,np.average(abs(er),weights=wt[-60000:]),flush=True)
  np.concatenate([w.ravel() for w in P]).tofile('q%d.bin'%n)
