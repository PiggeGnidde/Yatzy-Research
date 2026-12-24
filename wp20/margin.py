import numpy as np
x=np.loadtxt('lead.csv',delimiter=',').reshape(126,6,121,4)
v=x[:,:,:,3]*100
loss=v[:,5:]-v
print('maxdiff',np.diff(v,axis=1).min())
for d in [-60,-40,-30,-20,-10,0,10,20,30,40,60]:
 print(d,np.round(v[:,-1,d+60].mean(),2),np.round(loss[:,:,d+60].mean(0),3))
print(np.argmax(loss[:,0].mean(0))-60)
np.savetxt('margin.csv',np.c_[np.arange(-60,61),v.mean(0).T,loss.mean(0).T],delimiter=',',header='lead,'+','.join('k'+str(i) for i in range(6))+','+','.join('loss'+str(i) for i in range(6)))
