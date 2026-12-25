import sys,pathlib
from pathlib import Path as P
u,r,*bias=P(sys.argv[1]).read_text().split()
v=iter(map(int,P(u).read_text().split()))
other=iter(list(map(int,P(r).read_text().split()))[3:])
extra=16
e,h,k=next(v),next(v),next(v)
addrs=[(j*64+i if i<64 else 4096+j if i==64 else 7168+j*16+i-65) for i in range(65+extra) for j in range(h)]+[5120+t*64+j for j in range(h) for t in range(k)]+[6144+t for t in range(k)]
rom=[]
def enc(w):return abs(w)+16*(w<0)
for pos,addr in enumerate(addrs):
 x,y=next(v),next(other)
 if 46<=pos//h<=63:x=y
 if pos//h==45:y=x
 if x!=y:rom.append(f"{addr}:token=wr?5'd{enc(y)}:5'd{enc(x)};")
 elif x:rom.append(f'{addr}:token={enc(x)};')
assert list(other)==list(map(int,P(u).read_text().split()))[-48:]
s=pathlib.Path('chip.sv.in').read_text()
if extra:
 gates=[]
 for i in range(16):
  a,b,op=next(v),next(v),next(v)
  gates.append(f'features[{64+i}]=x[{a}]'+('^' if op==6 else '&')+f'x[{b}];' if op else f'features[{64+i}]=0;')
 s=s.replace('reg [63:0] x;', 'reg [79:0] features;reg [63:0] x;').replace('end\nreg [4:0] token;', 'features[63:0]=x;\n'+'\n'.join(gates)+'\nend\nreg [4:0] token;')
 s=s.replace('i==64','i==80').replace('i<=64','i<=80').replace('i==65','i==81').replace('i==66','i==82').replace('i<=65','i<=81').replace('i<=66','i<=82').replace('i<64','i<80').replace('i<=67','i<=83').replace('i==67','i==83').replace('i<=68','i<=84').replace('i==68','i==84').replace('x[i[5:0]]','features[i]').replace("addr=i<80?", "addr=i<64?").replace(":i==80?{7'b",":i<80?{3'b111,j,i[3:0]}:i==80?{7'b")
def bounds(file):
 w=list(map(int,P(file).read_text().split()))[3:]
 A=w[:5184]; B=w[5184:6208]; C=w[6208:6224]
 h=[sum(map(abs,A[j::64])) for j in range(64)]
 z=[sum(abs(b)*a for b,a in zip(B[k::16],h)) for k in range(16)]
 return max(h),max(z),sum(abs(b)*a for b,a in zip(C,z))+54*512
hmax,zmax,smax=[max(pair).bit_length() for pair in zip(bounds(u),bounds(r))]
s=s.replace('[11:0] h;',f'[{hmax}:0] h;').replace('[21:0] z;',f'[{zmax}:0] z;').replace('[29:0]',f'[{smax+1}:0]').replace('-500000000',str(-(1<<smax))).replace('output reg signed ['+str(smax+1)+':0] winner','output signed [29:0] winner').replace('localparam E=',f'reg signed [{smax+1}:0] best;assign winner=best;localparam E=')
s=s.replace('winner<=','best<=').replace('total>winner','total>best').replace('total==winner','total==best')
if bias:
 kb=bias[:10];bias=bias[10:]
 table='reg signed [12:0] adj;always @* begin case(action)\n'
 for r in range(6):
  table+=f'{32+r}:begin case(u[{r+1}])\n'+''.join(f'{c}:adj={bias[r*6+c]};\n' for c in range(6))+'default:adj=0;endcase end\n'
 table+=''.join(f'{38+j}:adj={v};\n' for j,v in enumerate(bias[36:]))+'default:begin case({rolls==2,n[2:0]})\n'+''.join(f"{i+i//5*3}:adj={v};\n" for i,v in enumerate(kb))+"default:adj=0;endcase end endcase end\n"
 s=s.replace('reg [5:0] action,j;', 'reg [5:0] action,j;'+table).replace('sum<=sc*512;', 'sum<=sc*512+$signed(adj);')
print(s.replace('@ROM','\n'.join(rom)).replace('@H',str(h)).replace('@E',str(e)))
