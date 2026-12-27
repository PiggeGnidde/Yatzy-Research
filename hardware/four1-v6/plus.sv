module forest(input clk,rst,go,mid,input [95:0] signals,output reg signed [14:0] delta);
 reg [7:0] rom[0:3071],q;
 initial $readmemh("res.hex",rom);
 reg [5:0] tree,node;
 reg [1:0] state;
 reg [95:0] bits;
 always @(posedge clk)begin
  q<=rom[{tree,node}];
  if(rst)state<=0;
  else if(go)begin bits<=signals;tree<=0;node<=1;delta<=0;state<=1;end
  else case(state)
   1:state<=2;
   2:begin
    if(node[5])begin
     delta<=delta+{{6{q[7]}},q,1'b0};
     tree<=tree+1;node<=1;state<=(tree==47||(tree==39&&!mid))?0:1;
    end else begin node<={node[4:0],bits[q[6:0]]};state<=1;end
   end
  endcase
 end
endmodule

module helper(input clk,rst,start,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,input [1:0] enable,
 output reg valid,output reg [5:0] answer);
 reg [14:0] hands[0:511],hand;
 reg [8:0] edges[0:2047],child;
 reg [15:0] v[0:511],q;
 initial begin $readmemh("hands.hex",hands);$readmemh("edges.hex",edges);end
 reg [8:0] j;
 reg [2:0] f;
 reg [5:0] state;
 reg [18:0] sum;
 reg [15:0] src,best;
 reg second,spread;
 reg [10:0] cnt;
 wire [11:0] value;
 wire active;
 wire [5:0] pick;
 wire first=state==1;
 wire [14:0] d=(first||state==2)?dice:hand;
 wire kick=first||state==4;
 end4 evalrow(clk,rst,kick,1'b1,m,d,upper,2'd0,value,active,pick);
 reg [4:0] taken;
 reg [14:0] pending;
 reg good;
 wire [4:0] eq;
 genvar ii;
 generate for(ii=0;ii<5;ii=ii+1)begin
 assign eq[ii]=!taken[ii]&&dice[3*ii+:3]==pending[2:0];
 end endgenerate
 wire [4:0] one=eq&(~eq+1'b1);
 wire [8:0] readaddr=state==9?child:j;
 wire [8:0] dest=spread?child:j;
 wire [15:0] result=state==5?{value,4'b0}:spread?src:sum[15:0];
 wire write=(state==5&&active)||(state==11&&spread&&src>q)||state==14;
 reg [4:0] shift;
 wire [3:0] part={sum[18:15]};
 always @(posedge clk)begin
  hand<=hands[j];child<=edges[{j[7:0],f}];q<=v[readaddr];
  if(write)v[dest]<=result;
  if(rst)begin state<=0;valid<=0;end
  else if(start)begin valid<=0;state<=(rolls==0?enable[0]:enable[1])?1:0;second<=0;spread<=0;end
  else case(state)
   1:begin cnt<=0;state<=2;end
   2:if(active)begin
     answer<=pick;best<={value,4'b0};
     if(rolls==0)begin valid<=1;state<=0;end
     else begin j<=210;state<=3;end
    end else if(cnt==1000)state<=0;else cnt<=cnt+1;
   3:state<=4;
   4:state<=5;
   5:if(active)begin
     if(j==461)begin state<=6;j<=209;end
     else begin j<=j+1;state<=3;end
    end
   6:begin f<=0;sum<=3;state<=7;end
   7:begin src<=q;state<=9;end
   9:state<=11;
   11:begin
    if(!spread)sum<=sum+q;
    if(f<5)begin f<=f+1;state<=8;end
    else if(!spread)begin state<=13;shift<=0;end
    else begin
     if(j==209)begin spread<=0;second<=1;end else j<=j+1;
     state<=6;
    end
   end
   8:state<=9;
   13:begin
    sum<={part>=6?part[2:0]-3'd6:part[2:0],sum[14:0],part>=6};
    if(shift==15)state<=14;else shift<=shift+1;
   end
   14:begin
    if(j!=0)begin j<=j-1;state<=6;end
    else if(rolls==2&&!second)begin spread<=1;state<=6;end
    else state<=15;
   end
   15:state<=16;
   16:begin pending<=hand;taken<=0;good<=1;state<=17;end
   17:if(pending[2:0]==0)begin
     if(good&&q>best)begin best<=q;answer<={1'b0,taken};end
     if(j==209)begin valid<=1;state<=0;end
     else begin j<=j+1;state<=15;end
    end else begin
     if(!eq)good<=0;
     taken<=taken|one;pending<=pending>>3;
    end
  endcase
 end
endmodule
module top #(parameter HOLD=1,RES=1)(input clk,rst,start,input [3:0] mode,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,output [5:0] choice,output done);
 wire [5:0] corepick,hint;
 wire signed [23:0] winner;
 wire valid;
 reg en,special;
 always @(posedge clk)if(start)begin en<=mode[2]&&RES;special<=mode[3];end
 chip core(.middle(special),.residual(en),.choice(corepick),.*);
 helper aux(.enable({mode[1]&&HOLD,mode[0]}),.answer(hint),.*);
 assign choice=valid?hint:corepick;
endmodule
