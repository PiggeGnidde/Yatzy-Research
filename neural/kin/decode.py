from pathlib import Path
import numpy as np,re
_,_,_,*ref=map(int,Path('r32_16_8.txt').read_text().split())
for p in sorted(Path('.').glob('d*/summary')):
 d=p.parent;n=d.name[1:]
 P,Q=np.split(np.array(list(map(int,re.findall(r'\d+', (d/'order').read_text())))),[32])
 mem=(d/'weights.hex').read_text().split()
 prev=0;out=[]
 for i in range(2192):
  addr=i
  if len(mem)==4096:
   addr=(i//52)*64+i%52 if i<1664 else i+384 if i<2176 else i+1664
  v=int(mem[addr],16)
  if n=='b' or n.startswith('xf'):v^=(addr&1)<<8
  if i<1664 and n in ('c','d'):v^=prev if n=='c' else prev>>1
  prev=v
  out.append((v&255)*(-1 if v&256 else 1))
 A=np.array(out[:1664]).reshape(32,52)[P.argsort()].T
 B=np.array(out[1664:2176]).reshape(16,32)[Q.argsort()].T[P.argsort()]
 C=np.array(out[-16:])[Q.argsort()]
 assert np.array_equal(np.r_[A.ravel(),B.ravel(),C],ref),n
 print(n,'2192/2192')
