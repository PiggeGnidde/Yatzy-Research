import numpy as np,sys
h=int(sys.argv[1]);bits=int(sys.argv[2])
m=np.load('model%d.npz'%h)
with open(f'i{h}b{bits}','wb') as f:
 np.array([h],'<i4').tofile(f)
 np.rint(m['mean']*256).astype('<i2').tofile(f)
 for l in range(4):
  w=m['w'+str(l)]
  s=abs(w).max(0)/(2**(bits-1)-1)
  np.rint(s*(2**20)*(4 if l==3 else 1)).astype('<i4').tofile(f)
  np.rint(w/s).astype('i1').tofile(f)
