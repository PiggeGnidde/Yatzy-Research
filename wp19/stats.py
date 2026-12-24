import numpy as np
x=np.loadtxt('all.csv',delimiter=',')
assert len(x)==126*18
v=x[:,3].reshape(-1,6,3)*100
w=np.loadtxt('match.csv',delimiter=',')[:,3].reshape(3,6,121)
assert np.allclose(v[np.where(x[::18,0]==488)[0][0]],w[0,:,40:81:20]*100)
print('avg',v.mean(0))
z=v[:,-1:,:]-v
print('loss',z.mean(0),'max',z.max(0),'median',np.median(z,axis=0))
for i in range(3):
 j=z[:,0,i].argmax()
 print(x[j*18,0],v[j,:,i],(z[:,:,i]<.1).sum(0),(z[:,:,i]<.5).sum(0))
print(v[:,-1,1].min(),v[:,-1,1].max(),(v[:,-1,1]>50.000001).sum())
print('min delta',np.diff(v,axis=1).min())
