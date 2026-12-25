import sys,pathlib
v=iter(map(int,open(sys.argv[1]).read().split()))
extra=16 if pathlib.Path(sys.argv[1]).name.startswith('g') else 0
e,h,k=next(v),next(v),next(v)
addrs=[(j*64+i if i<64 else 4096+j if i==64 else 7168+j*16+i-65) for i in range(65+extra) for j in range(h)]+[5120+t*64+j for j in range(h) for t in range(k)]+[6144+t for t in range(k)]
rom=[]
for addr in addrs:
 w=next(v)
 if w:rom.append(f'{addr}:token={abs(w)+16*(w<0)};')
s=pathlib.Path('chip.sv.in').read_text()
if extra:
 gates=[]
 for i in range(16):
  a,b,op=next(v),next(v),next(v)
  gates.append(f'features[{64+i}]=x[{a}]'+('^' if op==6 else '&')+f'x[{b}];' if op else f'features[{64+i}]=0;')
 s=s.replace('reg [63:0] x;', 'reg [79:0] features;reg [63:0] x;').replace('end\nreg [4:0] token;', 'features[63:0]=x;\n'+'\n'.join(gates)+'\nend\nreg [4:0] token;')
 s=s.replace('i==64','i==80').replace('i<=64','i<=80').replace('i==65','i==81').replace('i==66','i==82').replace('i<=65','i<=81').replace('i<=66','i<=82').replace('i<64','i<80').replace('i<=67','i<=83').replace('i==67','i==83').replace('i<=68','i<=84').replace('i==68','i==84').replace('x[i[5:0]]','features[i]').replace("addr=i<80?", "addr=i<64?").replace(":i==80?{7'b",":i<80?{3'b111,j,i[3:0]}:i==80?{7'b")
print(s.replace('@ROM','\n'.join(rom)).replace('@H',str(h)).replace('@E',str(e)))
