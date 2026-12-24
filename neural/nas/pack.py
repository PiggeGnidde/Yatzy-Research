import os,csv,pathlib,struct,sys
from pathlib import Path
out=Path('models');out.mkdir(exist_ok=True)
def levels(style,bits):
 return ([[0,1,2.5,5,9,15,25,43],[0,1,2,4,8,16,32,64],[0,.75,1.75,3.5,6,10,16,30]] if bits==4 else [[0,3,9,25],[0,2,8,32],[0,2.5,7,19]])[style]
def compact(row):
 f=row['family']; h=32 if f in 'DE' else 16
 k=row['id'];k='v%03d'%int(k) if k.isnumeric() else k
 pre=Path('runs')/k;ai,aj,ak=[list(map(int,l.split())) for l in Path(str(pre)+'.mask').read_text().splitlines()]
 assert list(map(len,(ai,aj,ak)))==[int(row[s]) for s in ('inputs','hidden1','hidden2')]
 p,q,s=[int(row[a]) for a in ('bits1','bits2','grid')]
 shape=ord(f)-65+8*(p-3)+16*(q-3)+32*s
 header=struct.pack('<BBBQ',shape,len(aj),len(ak),sum(1<<i for i in ai))
 w=[v[0] for v in struct.iter_unpack('<f',pre.read_bytes())]
 bits=pos=0;inds=[]
 for ix,nb in [(i*h+j,p) for i in ai for j in aj]+[(64*h+j*h+l,q) for j in aj for l in ak]+[(64*h+h*h+l,4) for l in ak]:
  v=w[ix];lev=levels(s,nb);code=lev.index(abs(v)*16)+(1<<(nb-1) if v<0 else 0)
  bits|=code<<pos;pos+=nb;inds.append((ix,nb))
 b=header+bits.to_bytes((pos+7)//8,'little')
 assert len(b)==int(row['bytes'])
 file=out/(k+'.bin');file.write_bytes(b)
 r=[0.]*len(w);stream=int.from_bytes(file.read_bytes()[11:],'little')
 for ix,nb in inds:
  code=stream%2**nb;stream>>=nb
  r[ix]=(-1 if code>>(nb-1) else 1)*levels(s,nb)[code%(1<<(nb-1))]/16
 assert all(abs(a-b)<1.e-6 for a,b in zip(w,r))
if __name__=='__main__':
 for fn in sys.argv[1:]:
  for row in csv.DictReader(open(fn)):compact(row)
