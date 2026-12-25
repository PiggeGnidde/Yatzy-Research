from rom import rom,weights
def activation(mode):
 def val(v):
  x=abs(v);c=max(0,118-(x*3>>3),96-(x*3>>4),67-(x*5>>6),42-(x*7>>8),23-(x>>7),12-(x>>9),6-(x>>11),3-(x>>13))
  if (mode==1 and x>=1024) or (mode==2 and x>=512) or (mode==3 and x>=2048) or (mode==4 and v<0 and x>1024):c=0
  return (v if v>=0 else v>>4)+c
 def chunks(sign):
  out=[];lo,hi=0,127
  for x in range(32769):
   v=sign*x
   u=((val(v)+16)&-32)-max(v,v>>4)-16
   l,h=max(lo,u),min(hi,u+31)
   if l>h:out.append((x,lo));lo,hi=max(0,u),min(127,u+31)
   else:lo,hi=l,h
  return ''.join(f'(x<{lim})?{c}:' for lim,c in out)+str(lo)
 return f"""wire neg=total<0;
 wire [A-1:0] x=neg?~total:total;
 wire signed [7:0] delta=neg?({chunks(-1).replace('x<','x+1<')}):({chunks(1)});
 wire signed [A-1:0] activated=((neg?$signed(total)>>>4:$signed(total))+delta+16)>>>5;
 """
def core(code,w1=12,w2=12,mode=0,serial=0):
 g=list(map(int,code));order=g[4:]
 scale=[0,2,5,10,18,30,50,86]
 # exact accumulator limits with symmetric absolute bounds
 bound=max(max(sum(scale[weights[start+i*h+j]&7] for i in range(n)) for j in range(h))*(1<<(w-1)) for start,h,n,w in [(0,23,64,10),(1472,21,23,w1),(1955,1,21,w2)])
 A=bound.bit_length()+1
 s=rom(g)+f"""
module net(input clk,rst,go,input signed [15:0] feature,output reg [5:0] index,
 output reg ready,output signed [23:0] value);
 localparam A={A}, W={max(w1,w2)}, W1={w1}, W2={w2};
 reg [1:0] layer;
 reg [4:0] unitid,outid;
 reg signed [W-1:0] tmp;
 reg signed [A-1:0] acc,subtotal,finalsum;
 wire [3:0] token;
 mask mem(.*);
 reg [6:0] mag;
 reg invert;
 always @* begin case(token[2:0])
 """+''.join(f"{order[i]}:begin mag={scale[i]};invert={g[2]>>i&1};end\n" for i in range(8))+"""endcase end
 wire minus=token[3]^invert;
 wire signed [15:0] scaled=($signed(feature)+16)>>>5;
 wire signed [9:0] inp=scaled>511?511:scaled< -512?-512:scaled;
 wire signed [W-1:0] src=layer==0?$signed(inp):$signed(tmp);
 wire signed [A-1:0] base=layer==0?acc:layer==1?subtotal:finalsum;
 """
 if not serial:s+="""wire signed [A-1:0] prod=src*$signed({1'b0,mag});
 wire signed [A-1:0] total=base+(minus?-prod:prod);
 """
 else:s+="""reg [2:0] bitpos;
 wire signed [A-1:0] prod=mag[bitpos]?($signed(src)<<<bitpos):0;
 wire signed [A-1:0] total=(bitpos==0?base:acc)+(minus?-prod:prod);
 always @(posedge clk) if(go||bitpos==6)bitpos<=0;else bitpos<=bitpos+1;
 """
 s+=activation(mode)+"""
 wire signed [A-1:0] hi=layer==0?(1<<(W1-1))-1:(1<<(W2-1))-1;
 wire signed [W-1:0] neuron=activated>hi?hi:activated< ~hi?~hi:activated;
 assign value=finalsum;
 always @(posedge clk)begin
 ready<=0;
 if(rst)layer<=3;
 else if(go)begin
 layer<=0;index<=0;unitid<=0;outid<=0;acc<=0;subtotal<=0;finalsum<=0;
 end else """+("if(bitpos!=6)acc<=total;else " if serial else "")+"""case(layer)
 0:begin
 if(index==63)begin
 tmp<=neuron;index<=unitid;layer<=1;acc<=0;
 end else begin index<=index+1;acc<=total;end
 end
 1:begin
 acc<=0;
 if(unitid==22)begin
 tmp<=neuron;layer<=2;index<=outid;unitid<=0;subtotal<=0;
 end else begin subtotal<=total;unitid<=unitid+1;index<=0;layer<=0;end
 end
 2:begin
 acc<=0;finalsum<=total;
 if(outid==20)begin
 ready<=1;layer<=3;
 end else begin outid<=outid+1;index<=0;layer<=0;end
 end
 default:layer<=3;
 endcase
 end
endmodule
"""
 if serial>=2:
  pred="bitpos==6||src==0||mag==0" if serial==2 else "(src==0)||((mag>>bitpos)<=1)"
  s=s.replace("always @(posedge clk) if(go||bitpos==6)","wire finish="+pred+";\n always @(posedge clk) if(go||finish)").replace("if(bitpos!=6)","if(!finish)")
 return s
