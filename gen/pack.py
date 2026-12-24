import numpy as np,gzip,pathlib,os
out=pathlib.Path('../app/dist/client')
pop=np.array([i.bit_count() for i in range(32768)])
def send(name,buf):
 (out/(name+'.bin')).write_bytes(gzip.compress(buf,6,mtime=0))
send('menu',open('policy','rb').read())
for name in 't340 t320 t300 x332 x322 x313 x300 x287 p1 p2 p4 p7'.split():
 if not os.path.exists(name) or not os.stat(name).st_size:continue
 if name.startswith('p'):
  V=np.fromfile(name,'<f4').reshape(-1,64)
  send(name,np.rint(V*100).astype('<i2').tobytes());continue
 A=np.fromfile(name,dtype=[('k','<u4'),('x','<f4')])
 m=A['k']>>12
 for t in [2,4,6,8,10,12,14]:
  B=A[pop[m]==t]
  k=B['k'];v=np.maximum(1,np.rint(np.log1p(B['x'].astype(float))*6500)).astype('i4')
  assert v.max()<=65535
  start=np.r_[True,np.diff(k)!=1]
  pos=np.flatnonzero(start);lens=np.diff(np.r_[pos,len(k)])
  delta=np.diff(v,prepend=0);delta[start]=v[start]
  h=np.r_[len(pos),k[pos],lens].astype('<u4')
  send(name+'-'+str(t),h.tobytes()+delta.astype('<u2').tobytes())
 print(name,flush=True)
