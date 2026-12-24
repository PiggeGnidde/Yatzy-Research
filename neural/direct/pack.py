import numpy as np,sys,struct
def pack(file,h):
 a=np.fromfile(file,'<f4')
 assert a.size==h*(64+h+480)
 z=np.split(a,[h*64,h*(64+h)])
 z[2]=z[2].reshape(h,480)[:,:465].flatten()
 b=bytearray(struct.pack('<I',h))
 for t in z:
  scale=np.float32(abs(t).max()/127)
  q=np.round(t/scale).astype('i1')
  b+=struct.pack('<f',scale)+np.packbits(q!=0).tobytes()+q[q!=0].tobytes()
 open(file+'.nn','wb').write(b)
 print(file,len(b),sum(np.count_nonzero(t) for t in z))
 pos=4;out=[]
 for n in [64,h,465]:
  s=struct.unpack_from('<f',b,pos)[0];pos+=4
  mask=np.unpackbits(np.frombuffer(b,dtype='u1',count=(h*n+7)//8,offset=pos))[:h*n]>0;pos+=(n*h+7)//8
  v=np.zeros(n*h,'<f4')
  v[mask]=np.frombuffer(b,dtype='i1',count=int(mask.sum()),offset=pos).astype('f4')*s
  pos+=int(mask.sum())
  if n==465:v=np.pad(v.reshape(h,n),((0,0),(0,15))).flatten()
  out.append(v)
 assert pos==len(b)
 np.concatenate(out).tofile(file+'.q')
if __name__=='__main__':pack(sys.argv[1],int(sys.argv[2]))
