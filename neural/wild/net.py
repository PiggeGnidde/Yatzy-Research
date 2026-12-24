from pathlib import Path
from encode import table

def net(F,W,layout,rotate,mul,code):
 b=Path("b6.bin").read_bytes()
 assert b[:11]==bytes([28,23,21]+[255]*8)
 data=[(v>>s)&15 for v in b[11:] for s in (0,4)]
 # Encoding permutations affect ROM switching and the decoder cost.
 order=[[0,1,2,3,4,5,6,7],[0,1,3,2,6,7,5,4],[7,3,2,0,1,5,4,6]][code]
 rom={}
 for layer,(base,h,n) in enumerate([(0,23,64),(1472,21,23),(1955,1,21)]):
  for o in range(h):
   for j in range(n):
    v=data[base+j*h+o]
    addr=[base+o*n+j,layer*2048+o*64+j,layer*2048+j*32+o][layout]
    rom[addr]=(v&8)|order[v&7]
 scale=[0,4,10,20,36,60,100,172]
 weights=[scale[order.index(i)] for i in range(8)]
 return f'''module net(input clk,rst,go,input signed [15:0] feature,output reg [5:0] index,
 output reg ready,output reg signed [23:0] value);
 localparam F={F},W={W},D=10-F;
 reg [1:0] layer;
 reg [4:0] unitid;
 reg [10:0] linear;
 reg signed [W-1:0] bank[0:22],tmp;
 reg signed [30:0] acc,finalsum;
 wire [12:0] addr={["linear","{layer,(layer==2?5'd0:unitid),index}","{layer,index,(layer==2?5'd0:unitid)}"][layout]};
 reg [3:0] token;
 always @* begin case(addr)
''' + ''.join(f"{i}:token={v};\n" for i,v in sorted(rom.items()))+'''default:token=0; endcase end
 function automatic signed [31:0] mx(input signed [31:0] a,b);
 mx=a>b?a:b;
 endfunction
 function automatic signed [31:0] act(input signed [31:0] v);
 reg signed [31:0] x,c;begin
 x=v<0?-v:v;
 c=mx(0,118-((x*3)>>>3));c=mx(c,96-((x*3)>>>4));c=mx(c,67-((x*5)>>>6));c=mx(c,42-((x*7)>>>8));
 c=mx(c,23-(x>>>7));c=mx(c,12-(x>>>9));c=mx(c,6-(x>>>11));c=mx(c,3-(x>>>13));
 act=mx(v,v>>>4)+c;end
 endfunction
 function automatic signed [W-1:0] quant(input signed [31:0] v);
 reg signed [31:0] a;begin
 a=(v+((1<<D)>>1))>>>D;
 quant=a>=(1<<(W-1))?(1<<(W-1))-1:a< -(1<<(W-1))?-(1<<(W-1)):a;
 end endfunction
 wire signed [W-1:0] src=layer==0?quant(feature):layer==1?''' + ('bank[0]' if rotate else 'bank[index]')+''':tmp;
 reg signed [30:0] prod;
''' + (table('coef',weights,10)+'''always @* prod=src*coef(token[2:0]);''' if not mul else '''always @* begin case(token[2:0])
''' +''.join(f'{i}:prod=src*{v};\n' for i,v in enumerate(weights))+'''endcase end''')+'''
 wire signed [30:0] term=token[3]?-prod:prod;
 wire signed [30:0] total=acc+term;
 wire signed [30:0] result=finalsum+term;
 wire signed [W-1:0] neuron=quant(act(((total<<<D)+32)>>>6));
 integer t;
 always @(posedge clk)begin
 ready<=0;
 if(rst) layer<=3;
 else if(go)begin layer<=0; index<=0;unitid<=0;linear<=0;acc<=0;finalsum<=0;end
 else if(layer!=3)begin
 index<=index+1;acc<=total;linear<=linear+1;
''' + (''' if((layer==0&&index==63)||layer==1)begin
 for(t=0;t<22;t=t+1)bank[t]<=bank[t+1];
 bank[22]<=layer==0?neuron:bank[0];end
''' if rotate else ''' if(layer==0&&index==63)bank[unitid]<=neuron;
''')+'''
 if(layer==0&&index==63)begin
 acc<=0;unitid<=unitid+1;
 if(unitid==22)begin layer<=1;unitid<=0;end end
 if(layer==1&&index==22)begin
 tmp<=neuron;acc<=0;layer<=2;index<=unitid;linear<=1955+unitid;end
 if(layer==2)begin
 finalsum<=result;acc<=0;index<=0;unitid<=unitid+1;layer<=1;
 linear<=1472+(unitid+1)*23;
 if(unitid==20)begin value<=((result<<<D)+32)>>>6;ready<=1;layer<=3;end
 end
 end
 end
endmodule
'''
if __name__=='__main__':
 import sys
 print(net(*map(int,sys.argv[1:])))
