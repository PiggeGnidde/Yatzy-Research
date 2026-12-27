// Stable state inputs from start through done. Sample enable on start.
// Enumerate open categories, then compare actual points and encoded continuation values.
module end4(input clk,rst,start,enable,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,
 output reg use_result,output reg [5:0] pick);
 reg [31:0] rom[0:2047],data;
 initial $readmemh("offset.hex",rom);
 reg [3:0] row,count;
 reg [10:0] addr,inc;
 reg [2:0] state;
 reg [6:0] possible;
 reg [5:0] pts[0:14];
 reg [3:0] pairhi,pairlo,triple,quad;
 reg [5:0] present;
 reg [5:0] total;
 reg [2:0] n;
 wire [3:0] face=row+1;
 integer j;
 always @* begin
   n=0;
   for(j=0;j<5;j=j+1) n=n+(dice[3*j+:3]==face);
   `include "rank.vh"
 end
 wire [5:0] p=face*n;
 wire [8:0] candidate={pts[row],2'b0}+data[7:0];
 reg [8:0] best;
 always @(posedge clk)begin
  if(rst)begin state<=0;use_result<=0;end
  else if(start)begin
    state<=enable&&rolls==0?1:0;use_result<=0;
    count<=0;addr<=0;row<=0;possible<=0;
    pairhi<=0;pairlo<=0;triple<=0;quad<=0;total<=0;pts[14]<=0;
  end else case(state)
   1:begin
    if(m[row])begin count<=count+1;addr<=addr+inc;end
    if(row<6)begin
      pts[row]<=p;total<=total+p;present[row]<=n!=0;
      if(m[row])possible<=possible+face*5;
      if(n>=2)begin pairlo<=pairhi;pairhi<=face;end
      if(n>=3)triple<=face;
      if(n>=4)quad<=face;
      if(n==5)pts[14]<=50;
    end
    if(row==14)state<=2;else row<=row+1;
   end
   2:begin
    pts[6]<=pairhi*2;pts[7]<=pairlo?(pairhi+pairlo)*2:0;
    pts[8]<=triple*3;pts[9]<=quad*4;
    pts[10]<=(&present[4:0])?15:0;pts[11]<=(&present[5:1])?20:0;
    pts[12]<=triple&&pairlo?total:0;pts[13]<=total;
    addr<=addr+(count==4?575:count==3?120:count==2?15:0);
    state<=count>0&&count<=4&&(upper>=63||({1'b0,upper}+possible<63))?3:0;
   end
   3:begin data<=rom[addr];row<=0;best<=0;pick<=0;state<=4;end
   4:begin
     if(m[row])begin
       if(!pick||candidate>best)begin pick<=32+row;best<=candidate;end
       data<=data>>8;
     end
     if(row==14)begin state<=0;use_result<=1;end else row<=row+1;
   end
   default:state<=0;
  endcase
 end
endmodule

module top #(parameter ADDON=1)(input clk,rst,start,enable,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,
 output [5:0] choice,output signed [23:0] winner,output done,overridden);
 wire [5:0] original;
 chip core(.choice(original),.*);
 // winner is always the core diagnostic, not the adjusted action's value.
 if(ADDON)begin: ext
   wire [5:0] pick;wire use_result;
   end4 helper(.*);
   assign choice=use_result?pick:original;
   assign overridden=done&&use_result&&pick!=original;
 end else begin
   assign choice=original;assign overridden=0;
 end
endmodule
