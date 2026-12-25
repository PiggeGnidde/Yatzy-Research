from pathlib import Path
import json,sys
n=sys.argv[1]
if n=='cpu':
 exec(Path('cpu.py').read_text())
 sys.exit()
d=json.loads(Path(n+'.json').read_text())
shift,poly,cut,bit,inv=d['g']
grid=[0,-2,10,-5,86,50,18,30]
def code(x):
 k=list(map(abs,grid)).index(abs(x))
 return k+8*(grid[k]!=x)
s=Path('gold.sv').read_text()
rom="""module mask(input clk,go,input [2:0] bitpos,input [1:0] layer,input [4:0] unitid,outid,input [5:0] index,output reg [3:0] token,output busy);
 wire [4:0] row=layer==0?unitid:layer==1?outid:5'd21;
 reg [2:0] phase;
 reg [6:0] state;
 assign busy=phase!=STOP;
 always @(posedge clk)begin
 if(go||bitpos==6)phase<=0;
 else if(busy)begin
 phase<=phase+1;
 if(!phase)state<={|layer,row};
 else state<=(state<<1)^(state[6]?POLY:0);
 end
 end
 wire [6:0] key=state^index;
 always @* begin case(key)
""".replace('STOP',str(shift+1)).replace('POLY',str(poly))
for i,x in enumerate(d['base']):rom+=f'{i}:token={code(x)};\n'
rom+='default:token=0;endcase\n'
if cut>=0:rom+=f'if(layer!=2&&row[{cut}]&&index[{bit}]=={inv})token=0;\n'
rom+='case({|layer,row,index})\n'
for i,x in d['patch'].items():rom+=f'{i}:token={code(x)};\n'
rom+='default:begin end endcase end\nendmodule\n'
s=s[:s.index('module mask')]+rom+s[s.index('module net'):]
s=s.replace(' mask mem(.*);',' wire busy; reg [2:0] bitpos; mask mem(.*);').replace(' reg [2:0] bitpos;\n wire signed','\n wire signed')
s=s.replace('else bitpos<=bitpos+1;', 'else if(!busy)bitpos<=bitpos+1;').replace('end else if(bitpos!=6)acc<=total;', 'end else if(busy)begin end else if(bitpos!=6)acc<=total;')
print(s)
