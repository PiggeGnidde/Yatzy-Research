from pathlib import Path
from feedback import feedback
import sys
def combine(kill,coarse,sharing,fb):
 s=Path('plus1/chip.sv').read_text()
 if fb>=0:s=feedback(s,fb)
 changes=''
 for i in range(64):
  if kill>>i&1:changes+=f'x[{i}]=0;'
  if coarse>>i&1:changes+=f'x[{i}]=((x[{i}]+128)>>>8)<<<8;'
 s=s.replace('for(i=0;i<64;i=i+1)x[i]=((x',changes+'\n for(i=0;i<64;i=i+1)x[i]=((x')
 if sharing&1:
  s=s.replace('module net(', 'module net(input signed [23:0] prior,').replace('score=value+prior','score=value').replace('assign value=finalsum;','assign value=total;').replace('(bitpos==0?base:acc)+(minus?-prod:prod)','(ready?finalsum:bitpos==0?base:acc)+(ready?$signed(prior):(minus?-prod:prod))')
 if sharing&2:
  s=s.replace('module net(', 'module net(input [7:0] slot,input signed [11:0] clipped,output signed [11:0] partial,').replace('module encoder(', 'module encoder(input signed [11:0] partial,output signed [11:0] clipped,').replace(' reg signed [11:0] partial;','').replace('wire signed [11:0] clipped=', 'assign clipped=').replace('always @(posedge clk) partial<=clipped;', '').replace('wire go,ready;', 'wire signed [11:0] partial,clipped;wire go,ready;').replace('mask mem(.*);','mask mem(.*);assign partial=tmp;').replace('if(rst)layer<=3;', 'if(rst)layer<=3;else if(slot!=224)tmp<=clipped;')
 if sharing&4:
  assert not sharing&2
  s=s.replace('module net(', 'module net(input [7:0] slot,input signed [8:0] addend,output signed [20:0] curval,').replace('module encoder(', 'module encoder(output signed [8:0] addend,input signed [20:0] curval,').replace(' reg signed [11:0] partial;','').replace('wire signed [12:0] curval=(slot[3:0]==0?0:($signed(partial)<<<1))+(gain[13-slot[3:0]]?$signed(arg):0);','assign addend=gain[13-slot[3:0]]?arg:0;').replace('always @(posedge clk) partial<=clipped;', '').replace('wire go,ready;', 'wire signed [8:0] addend;wire signed [20:0] curval;wire go,ready;').replace('mask mem(.*);','mask mem(.*);').replace('if(rst)layer<=3;', 'if(rst)layer<=3;else if(slot!=224)acc<=total;')
  i=s.index('wire signed [A-1:0] total=');j=s.index(';',i)
  a,b=s[i:j].split('=',1)[1].split(')+(')
  s=s[:i]+f'''wire signed [A-1:0] total=(slot!=224?(slot[3:0]==0?0:($signed(acc)<<<1)):{a}))+(slot!=224?$signed(addend):({b});
 assign curval=total'''+s[j:]
 return s
if __name__=='__main__':print(combine(int(sys.argv[1],16),int(sys.argv[2],16),*map(int,sys.argv[3:])))
