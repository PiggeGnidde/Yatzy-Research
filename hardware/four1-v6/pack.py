from pathlib import Path
import math,struct,sys,json
V=struct.unpack('<2097152d',Path(sys.argv[1]).read_bytes())
assert abs(V[-1]-248.439989378)<1e-8
low=sorted((m for m in range(512) if m.bit_count()<=3),key=int.bit_count)
rnd=lambda x:math.floor(x+.5)
rom=[];meta={};base=[]
for l in low[:46]:base.append(rnd(V[l*4096]))
for u in range(64):
 n=u.bit_count()
 if n>3:continue
 w=sum(i+1 for i in range(6) if u>>i&1)
 stride=[1,7,5*w+2,1][n]
 meta[u]=[len(rom),stride,w,n]
 for l in low[:[130,46,10,1][n]]:
  for t in range(stride):
   r=min(63,(t-1)*w+1) if n==1 and t else t
   q=V[64*(u+64*l)+r]
   bias=0 if n in [0,3] else rnd(V[l*4096])+3*w-8
   val=rnd(4*(q-bias))
   assert 0<=val<=255,(u,l,t,val)
   rom.append(val)
print(len(rom))
Path('bonus.hex').write_text(''.join(f'{v:02x}\n' for v in rom+[0]*(8192-len(rom))))
Path('pack.json').write_text(json.dumps([meta,base,low]))
s='case(remaining)\n'
for i,(addr,stride,w,n) in meta.items():
 s+=f"6'd{i}: begin origin={addr};step={stride};weight={w};kind={n};end\n"
s+='default: begin origin=0;step=0;weight=0;kind=0;end\nendcase\ncase(lowrank)\n'
for i,v in enumerate(base):s+=f"8'd{i}: basic={v};\n"
s+='default: basic=0;endcase\ncase({pos,num})\n'
for i in range(9):
 for k in range(3):s+=f"6'd{4*i+k}: inc={math.comb(i,k+1)};\n"
s+='default: inc=0;endcase\n'
Path('pack.vh').write_text(s)
