from pathlib import Path
import sys
n=sys.argv[1]
s=Path('gold.sv').read_text()
if n[0] in "gp":
 b=int(n[1])
 lut=list(map(int,Path(("weights" if n[0]=="g" else "paired")+str(b)).read_text().split()))
 grid=[0,-2,10,-5,86,50,18,30]
 rom="""module mask(input clk,go,input [2:0] bitpos,input [1:0] layer,input [4:0] unitid,outid,input [5:0] index,output reg [3:0] token,output busy);
 wire [4:0] row=layer==0?unitid:layer==1?outid:5'd21;
 reg [2:0] phase;
 reg [SIZE:0] state;
 assign busy=phase!=4;
 always @(posedge clk)begin
 if(go||bitpos==6)phase<=0;
 else if(busy)begin
 phase<=phase+1;
 if(!phase)state<={|layer,row};
 else state<=(state<<1)^(state[SIZE]?3:0);
 end
 end
 wire [SIZE:0] key=state^index;
 always @* begin case(key)
""".replace('SIZE',str(b-1))
 for i,x in enumerate(lut):
  k=list(map(abs,grid)).index(abs(x))
  rom+=f'{i}:token={k+(8 if grid[k]!=x else 0)};\n'
 rom+='default:token=0;endcase end\nendmodule\n'
 s=s[:s.index('module mask')]+rom+s[s.index('module net'):]
 s=s.replace(' mask mem(.*);',' wire busy; reg [2:0] bitpos; mask mem(.*);').replace(' reg [2:0] bitpos;\n wire signed','\n wire signed')
 s=s.replace('else bitpos<=bitpos+1;', 'else if(!busy)bitpos<=bitpos+1;').replace('end else if(bitpos!=6)acc<=total;', 'end else if(busy)begin end else if(bitpos!=6)acc<=total;')
if 'micro' in n:
 a=s.index(' always @(posedge clk)if(strobe)begin')
 b=s.index(' reg signed [14:0] gain',a)
 s=s[:a]+""" // Four micro-operations per open face, sharing one accumulator adder
 wire [1:0] op=slot[1:0];
 wire [9:0] lhs=op==0?sq:op==1?lin:op==2?wt:cnt;
 wire [9:0] rhs=op==0?mom[22:13]:op==1?mom[12:5]:op==2?mom[4:0]:u[pick][2:0];
 wire [9:0] accum=lhs+rhs;
 always @(posedge clk)begin
 if(slot==0)begin sq<=0;lin<=0;wt<=0;cnt<=0;end
 else if(phase<=11&&phase[0]&&slot[3:2]==0&&m[pick-1])case(op)
 0:sq<=accum;1:lin<=accum;2:wt<=accum;3:cnt<=accum;
 endcase
 end
"""+s[b:]
if 'alu' in n:
 w=int(n.split("alu")[-1][0])
 a=s.index(' wire signed [A-1:0] total=')
 b=s.index(' wire neg=',a)
 s=s[:a]+""" reg [4:0] digit;
 reg carry;
 wire [20:0] operand=(digit==0&&bitpos==0)?base:acc;
 wire [DW-1:0] part=(prod>>(digit*DW));
 wire [DW:0] chunk={1'b0,operand[DW-1:0]}+{1'b0,(part^{DW{minus}})}+(digit==0?minus:carry);
 wire [20:0] rotated={chunk[DW-1:0],operand[20:DW]};
 wire signed [20:0] other=(slot!=240?(slot[3:0]==0?0:($signed(acc)<<<1)):finalsum)+(slot!=240?$signed(addend):$signed(prior));
 wire signed [20:0] total=slot!=240||ready?other:rotated;
 assign curval=total;
 always @(posedge clk)begin
 carry<=chunk[DW];
 if(go)begin bitpos<=0;digit<=0;end
 else if(!WAIT)begin
 if(digit==LAST)begin digit<=0;bitpos<=bitpos==6?0:bitpos+1;end
 else digit<=digit+1;
 end
 end
""".replace('DW',str(w)).replace('LAST',str(21//w-1)).replace('WAIT','busy' if n[0] in "gp" else "1'b0")+s[b:]
 s=s.replace('else if(bitpos!=6)acc<=total;',f'else if(bitpos!=6||digit!={21//w-1})acc<=total;')
 if n[0] in "gp":
  s=s.replace('input clk,go,input [2:0] bitpos','input clk,go,last,input [2:0] bitpos').replace('go||bitpos==6','go||last').replace('wire busy;',f'wire last=bitpos==6&&digit=={21//w-1};wire busy;')
if 'tiny' in n:
 s=s.replace('wire [1-1:0] part=(prod>>(digit*1));',"""wire [4:0] pos=digit-bitpos;
 wire part=mag[bitpos]&&!pos[4] ? src[pos>11?11:pos] : mag[bitpos]&&digit>=16+bitpos&&src[11];""")
if 'wide' in n:
 a=s.index(' // Four micro')
 b=s.index(' reg signed [14:0] gain',a)
 s=s[:a]+""" // Hardwired instruction decoder for each normalization phase
 wire [3:0] op5=slot[3:0];
 wire faceActive=phase>0&&phase<=12&&m[pick-1];
 wire [14:0] operand1=op5==0?sq:op5==1?lin:op5==2?wt:op5==3?cnt:phase[0]?sa:sb;
 wire signed [14:0] ext=diff;
 wire [14:0] operand2=op5==0?mom[22:13]:op5==1?mom[12:5]:op5==2?mom[4:0]:op5==3?u[pick][2:0]:ext;
 wire [14:0] result=operand1+operand2;
 always @(posedge clk)begin
 if(slot==0)begin sq<=0;lin<=0;wt<=0;cnt<=0;end
 else if(faceActive&&phase[0])case(op5)
 0:sq<=result;1:lin<=result;2:wt<=result;3:cnt<=result;
 default:begin end
 endcase
 end
"""+s[b:]
 s=s.replace('sa<=sa+diff','sa<=result').replace('sb<=sb+diff','sb<=result')
if 'swap' in n:
 s=s.replace('if(phase[0])begin sa<=sa+diff;if(pick==f)ta<=diff;end\n else begin sb<=sb+diff;if(pick==f)tb<=diff;end','''sa<=sb;sb<=sa+diff;
 if(pick==f)begin if(phase[0])ta<=diff;else tb<=diff;end''')
 assert 'sa<=sb;' in s
print(s)
