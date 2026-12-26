import numpy as np
a=np.fromfile('train.bin','f').reshape(-1,7)
m,r,u=a[:,:3].T.astype('i')
i=np.where(u<36,u//6,u-30);f=np.where(i<6,i+1,0);c=np.where(f,u%6,0)
b=m[:,None]>>np.arange(15,dtype='i')&1
w=b[:,:6]@np.arange(1,7,dtype='i');d=r-3*w;g=r-f*c;l=w-f
wt=(.025+.975*np.exp(-a[:,5]/1.8))*(1-.5*a[:,6])
diff=(a[:,3]-a[:,4]).clip(-8,8)
for k,cat in enumerate([i*1+u*0,u,4*u+np.where(g<=0,0,np.where(g>5*l,3,np.where(g>3*l,2,1))),4*u+np.where(r==0,0,np.where(r>5*w,3,np.where(d>0,2,1))),4*u+np.minimum(3,b.sum(1)//3),4*u+np.where(g<=0,0,np.where(g>5*l,3,np.where(g-3*l>1,2,1)))]):
 n=[15,45,180,180,180,180][k]
 offset=np.bincount(cat,weights=wt*diff,minlength=n)/(np.bincount(cat,weights=wt,minlength=n)+15)
 np.savetxt('tab'+str(k),np.rint(offset*16).clip(-63,63),fmt='%d')
 print(k, np.average(abs(diff-offset[cat]),weights=wt),flush=True)
