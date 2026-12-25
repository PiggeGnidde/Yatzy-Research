from rom import rom
from pathlib import Path
import re,sys
def feedback(s,k):
 # Feedback on the previous code word within a row. Reset on each new hidden neuron.
 def rotate(v):return ((v<<k)|(v>>(4-k)))&15
 a,b=s.split('module mask(',1);b,c=b.split('endmodule',1)
 b=b.replace('input [1:0] layer','input clk,input [2:0] bitpos,input [1:0] layer').replace('output reg','output').replace('always @*',f'''reg [3:0] prev,residue;
 wire [3:0] pred=(layer==0&&index==0)?0:((prev<<{k})|(prev>>{4-k}));
 assign token=pred^residue;
 always @(posedge clk)if(bitpos==6)prev<=token;
 always @*''')
 lines=b.splitlines();old=0;ends={}
 for i,line in enumerate(lines):
  m=re.match(r"(\d+):token=4'b([01]+);",line)
  if not m:continue
  addr,v=int(m[1]),int(m[2],2);row=(addr>>6)&31;j=addr&63
  if addr<2048:
   if not j:old=0
   if j==63:ends[row]=v
  elif row!=21:
   old=ends[j]
   if j==22:ends[32+row]=v
  else:old=ends[32+j]
  lines[i]=f'{addr}:residue={v^rotate(old)};';old=v
 return a+'module mask('+'\n'.join(lines).replace('default:token','default:residue')+'\nendmodule'+c
if __name__=='__main__':
 for k in range(4):
  d=Path('fb'+str(k));d.mkdir(exist_ok=True)
  (d/'rom.sv').write_text(feedback(rom(list(map(int,'007101326754'))),k))
