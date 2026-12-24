import numpy as np,sys
def pack(name):
 a=np.fromfile(name,'<f4')
 code=np.array([0,1,2,4,8,16,32,64] if name=='locked' else [0,1,2.5,5,9,15,25,43],dtype='f')/16
 code=np.r_[code,-code]
 q=abs(a[:,None]-code).argmin(axis=1).astype('u1')
 assert (code[q]==a).all()
 packed=(16*q[0::2]+q[1::2]).astype('u1')
 packed.tofile(name+'.bin')
 p=np.fromfile(name+'.bin','u1')
 decoded=code[np.stack([p>>4,p&15],axis=1).flatten()]
 assert np.array_equal(a,decoded)
 decoded.tofile(name+'.decoded')
 print(name,a.size,np.count_nonzero(a),packed.size)
for name in sys.argv[1:]:pack(name)
