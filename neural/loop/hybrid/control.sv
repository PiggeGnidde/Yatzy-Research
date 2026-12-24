module control(input clk,rst,start,input [14:0] m,input [1:0] rolls,
 input ready,input signed [23:0] value,input signed [17:0] prior,input [21:0] rankkey,
 output reg [5:0] action,choice,output reg signed [23:0] winner,output reg done,
 output reg [2:0] phase,output go);
 reg [1:0] state;
 reg [21:0] tiekey;
 wire signed [23:0] score=value+prior;
 assign go=state==1&&phase==6;
 always @(posedge clk)begin
 done<=0;
 if(rst)state<=0;
 else case(state)
 0:if(start)begin
 action<=rolls==0?32:0;state<=1;phase<=0;winner<=-8000000;tiekey<=0;
 end
 1:if(action[5]&&!m[action[3:0]])state<=3;
   else if(phase==6)state<=2;
   else phase<=phase+1;
 2:if(ready)begin
 if(score>winner||(score==winner&&rankkey<tiekey))begin
 choice<=action;winner<=score;tiekey<=rankkey;
 end
 state<=3;end
 3:begin
 phase<=0;
 if(action==46)begin done<=1;state<=0;end
 else begin state<=1;action<=action==30?32:action+1;end
 end
 endcase
 end
endmodule

module chip(input clk,rst,start,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,
 output [5:0] choice,output signed [23:0] winner,output done);
 wire [5:0] action,index;
 wire signed [17:0] prior;
 wire signed [15:0] feature;
 wire [21:0] rankkey;
 wire [2:0] phase;
 wire signed [23:0] value;
 wire go,ready;
 encoder enc(.*);
 net nn(.*);
 control ctl(.*);
endmodule
