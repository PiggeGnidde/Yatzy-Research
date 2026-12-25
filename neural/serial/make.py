from compilegp import compilegp
from net import net
from serial import generate
from pathlib import Path
import sys
def chip(program,prec,fold=0):
 pure=program.startswith('raw')
 sv=generate(2).replace('4096','4096')
 # coarser scale, aligned to Q12 wires
 from math import sqrt
 from encode import table
 sums=[sum(i*i for i in range(1,7) if m>>(i-1)&1) for m in range(64)]
 sv=sv.replace(table('recip',[round(4096/sqrt(x+.25)) for x in sums]),table('recip',[16*round(256/sqrt(x+.25)) for x in sums]))
 sv=sv.replace('output reg signed [17:0] prior','output reg signed [23:0] prior').replace('always @* begin\n wr=', '''wire [47:0] raw={wr&&c<6?u[ff][2:0]:3'd0,wr,wr?action[3:0]:4'd0,!wr&&first,wr?18'd0:{u[6][2:0],u[5][2:0],u[4][2:0],u[3][2:0],u[2][2:0],u[1][2:0]},r[5:0],m};
'''+'\n'.join(compilegp(program,True))+'''
always @* begin
 wr=''')
 # separate combinational prior from raw bit extraction
 sv=sv.replace(' prior=sc*1024-base;','').replace('endmodule','always @* prior=sc*1024'+('' if pure else '-base')+'+adjust;\nendmodule')
 ctl=Path('control.sv').read_text().replace('signed [17:0] prior','signed [23:0] prior')
 if pure:
  sv=sv.replace('feature=x[index];','feature=0;')
  ctl=ctl.replace('net nn(.*);',"assign ready=1;assign value=0;assign index=0;").replace('else if(phase==6)state<=2;', 'else state<=2;').replace('else phase<=phase+1;','')
  return sv+ctl
 nn=net(prec,prec+7,1,1,0,1)
 if fold:
  from fold import folded
  nn=folded(nn)
 if fold>=2:
  from lean import lean,simplify
  return lean(sv+simplify(nn,prec)+ctl)
 return sv+nn+ctl
if __name__=='__main__':print(chip(sys.argv[1],int(sys.argv[2]),int(sys.argv[3])))
