from pathlib import Path
import sys
n=sys.argv[1]
g,*w=Path(n+'.net').read_text().strip().splitlines()
h,t,_,_=map(int,g.split())
rom=[]
for i,line in enumerate(w[:46+h]):
 for j,v in enumerate(map(int,line.split())):
  if v and not (t==1 and 45<=i<45+h):rom.append(f'{(16 if h>8 else 8)*((61 if h>8 else 53) if i==45+h else i)+j}:weight={v};')
s=Path('mono.sv').read_text().replace('HEIGHT',str(h)).replace('STEPS',str(t)).replace('ROM','\n'.join(rom))
if h>8:
 s=s.replace("reg [2:0] lane,plane;", "reg [3:0] lane;reg [2:0] plane;").replace("[8:0] address","[9:0] address").replace("6'd53","6'd61").replace("ptr[2:0]","ptr[3:0]").replace("-500000","-900000")
if t>15:s=s.replace('reg [3:0] iter;',f'reg [{t.bit_length()-1}:0] iter;')

ops=w[46+h:]
if ops:
 assert h==16 and len(ops)<=16
 code=[]
 for i,op in enumerate(ops):
  m,c,g=op.split()
  code.append(("default" if i==len(ops)-1 else str(i))+f": inst = {{2'd{ {0.5:0,1.:1,2.:2}[float(g)] },16'd{c},16'd{m}}};")
 # bound signed 21-bit datapath even at maximum gain
 W=[list(map(int,l.split())) for l in w[:46+h]]
 for j in range(h):
  assert (max(float(l.split()[-1]) for l in ops)*255*sum(abs(r[j]) for r in W[45:-1])+32*(sum(abs(r[j]) for r in W[:45])+4*127)+16)<2**20
 s=s.replace('wire [7:0] clipped=',"""reg [33:0] inst;
always @* begin case(iter)
"""+"\n".join(code)+"""
endcase end
wire [7:0] oldval=mem[{lane,3'b000}+:8];
wire [7:0] clipped=!inst[lane]?(inst[16+lane]?8'd0:oldval):""")
 s=s.replace('if(state==DOT)state<=RAW;',"""if(state==DOT)begin
 state<=RAW;
 case(inst[33:32])
 0:acc<=total>>>1;
 2:acc<=total<<<1;
 default:acc<=total;
 endcase
 end""")
print(s)
