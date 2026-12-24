import numpy as np
x=np.fromfile('n24','f')
a,b,c=np.split(x,[2048,3072])
a=a.reshape(64,32);b=b.reshape(32,32)
h1=(a!=0).any(0);h2=(b!=0).any(0)
assert h1.sum()==h2.sum()==24
assert (b[~h1]==0).all() and (c[~h2]==0).all()
arr=np.concatenate((a[:,h1].flatten(),b[h1][:,h2].flatten(),c[h2]))
arr.tofile('dense24')
