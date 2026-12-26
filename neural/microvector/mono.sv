module chip(input clk,rst,start,input [14:0] dice,m,input [6:0] upper,input [1:0] rolls,
output reg [5:0] choice,output reg signed [20:0] winner,output reg done);
localparam H=HEIGHT,T=STEPS;
reg [5:0] action,ptr;
reg [2:0] lane,plane;
reg [3:0] iter;
reg [2:0] state;
localparam IDLE=0,DOT=1,RAW=2,STORE=3,OUT=4;
reg [8*H-1:0] mem,scratch;
reg signed [20:0] acc;
wire wr=action[5];
wire [3:0] row=action[3:0];
wire [5:0] deficit=upper>=63?0:63-upper;
wire [37:0] protocol={wr?(15'd1<<row):15'd0,wr,!wr&&rolls==2,deficit,m};
wire [2:0] die=ptr-38;
wire [2:0] face=dice[3*die+:3];
wire [5:0] pin=ptr<38?ptr:ptr==43?44:37+face;
wire enabled=ptr<38?protocol[ptr]:ptr==43||wr||action[die];
wire [8:0] address=state==OUT?{6'd53,ptr[2:0]}:state==RAW?{pin,lane}:{(6'd45+ptr),lane};
reg signed [7:0] weight;
always @* begin case(address)
ROM
default:weight=0;endcase end
wire biton=state==RAW?enabled:mem[{ptr[2:0],plane}];
wire signed [20:0] ext=weight;
wire signed [20:0] partial=state==RAW?ext<<<5:ext;
wire signed [20:0] base=(state!=RAW&&ptr==0)?acc<<<1:acc;
wire signed [20:0] total=base+(biton?partial:21'sd0);
wire [7:0] clipped=acc<0?0:acc>=8192?255:acc[12:5];
wire [8*H-1:0] joined={clipped,scratch[8*H-1:8]};
integer i,j,n,p,q,tr,quad,sum,sc;reg [2:0] u[1:6];reg five;
always @* begin
 p=0;q=0;tr=0;quad=0;sum=0;five=0;
 for(i=1;i<=6;i=i+1)begin
 n=0;for(j=0;j<5;j=j+1)if(dice[3*j+:3]==i)n=n+1;
 u[i]=n;sum=sum+i*n;
 if(n>=2)begin q=p;p=i;end
 if(n>=3)tr=i;if(n>=4)quad=i;if(n==5)five=1;
 end
 case(row)
 6:sc=2*p;7:sc=q?2*(p+q):0;8:sc=3*tr;9:sc=quad*4;
 10:sc=(!p&&!u[6])?15:0;11:sc=(!p&&!u[1])?20:0;
 12:sc=tr&&q?sum:0;13:sc=sum;14:sc=five?50:0;
 default:sc=u[row+1]*(row+1);
 endcase
end
wire signed [20:0] value=total+(wr?sc*128:0);
always @(posedge clk)begin
 done<=0;
 if(rst)state<=IDLE;
 else case(state)
 IDLE:if(start)begin
 action<=rolls==0?32:0;winner<=-500000;mem<=0;state<=DOT;ptr<=0;lane<=0;iter<=0;plane<=7;acc<=0;
 end
 DOT,OUT:begin
 acc<=total;
 if(ptr==H-1)begin ptr<=0;plane<=plane-1;
 if(plane==0)begin
 if(state==DOT)state<=RAW;
 else begin
 if((!wr||m[row])&&value>winner)begin winner<=value;choice<=action;end
 if(action==46)begin done<=1;state<=IDLE;end
 else begin action<=action==30?32:action+1;state<=DOT;mem<=0;iter<=0;lane<=0;acc<=0;end
 end
 end
 end else ptr<=ptr+1;
 end
 RAW:begin
 if(ptr==43)begin state<=STORE;ptr<=0;acc<=total+16;end
 else begin ptr<=ptr+1;acc<=total;end
 end
 STORE:begin
 scratch<=joined;acc<=0;
 if(lane==H-1)begin
 mem<=joined;lane<=0;iter<=iter+1;state<=iter==T-1?OUT:DOT;
 end else begin lane<=lane+1;state<=DOT;end
 end
 endcase
end
endmodule

