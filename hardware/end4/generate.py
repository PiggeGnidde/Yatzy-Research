from math import comb,floor
from pathlib import Path
import struct,sys
V=struct.unpack('<2097152d',Path(sys.argv[1]).read_bytes())
assert abs(V[-1]-248.439989378)<1e-8
rom=[None]*2048
for mask in range(1,32768):
 rows=[i for i in range(15) if mask>>i&1]
 if len(rows)>4: continue
 addr=[0,0,15,120,575][len(rows)]+sum(comb(i,j+1) for j,i in enumerate(rows))
 assert rom[addr] is None
 vals=[V[(mask^(1<<i))*64] for i in rows]
 # subtract a common integer and rank fractional parts. Immediate points are integers.
 low=floor(min(vals))
 order=sorted(range(len(vals)),key=lambda i:vals[i]%1)
 codes=[4*(floor(v)-low)+order.index(i) for i,v in enumerate(vals)]
 assert max(codes)<256
 rom[addr]=sum(c<<(8*j) for j,c in enumerate(codes))
assert all(x!=None for x in rom[:1940])
Path('offset.hex').write_text(''.join(f'{v or 0:08x}\n' for v in rom))
Path('rank.vh').write_text('case ({row,count[1:0]})\n'+''.join(f"6'd{4*i+j}: inc=11'd{comb(i,j+1)};\n" for i in range(15) for j in range(4))+'default: inc=0;\nendcase\n')
