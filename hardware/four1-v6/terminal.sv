// Stable state inputs from start through done. Sample enable on start.
// Enumerate open categories, then compare actual points and encoded continuation values.
module end4(input clk,rst,start,enable,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,
 output reg [11:0] best,output reg use_result,output reg [5:0] pick);
 reg [7:0] rom[0:8191],data;
 initial $readmemh("bonus.hex",rom);
 reg [3:0] row,count;
 reg [12:0] addr;
 reg [3:0] state;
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

 end
 wire [5:0] p=face*n;

 reg [5:0] remaining,basic,step,inc;
 reg [12:0] origin;
 reg [3:0] weight;
 reg [1:0] kind,num;
 reg [3:0] pos,ucount;
 reg [8:0] low;
 reg [7:0] lowrank;
 reg [6:0] immediate,deficit;
 reg [5:0] digit;
 reg [11:0] partial,candidate;
 wire [14:0] rest=m&~(15'b1<<row);
 wire [6:0] needed=upper>=63?0:63-upper;
 wire [6:0] got=row<6?pts[row]:0;
 always @* begin
   `include "pack.vh"
 end
 always @(posedge clk)begin
  data<=rom[addr];
  if(rst)begin state<=0;use_result<=0;end
  else if(start)begin
    state<=enable&&rolls==0?1:0;use_result<=0;
    count<=0;ucount<=0;row<=0;possible<=0;
    pairhi<=0;pairlo<=0;triple<=0;quad<=0;total<=0;pts[14]<=0;
  end else case(state)
   1:begin
    if(m[row])count<=count+1;
    if(row<6)begin
      pts[row]<=p;total<=total+p;present[row]<=n!=0;
      if(m[row])begin possible<=possible+face*5;ucount<=ucount+1;end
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
    row<=0;best<=0;pick<=0;
    state<=count>0&&count<=4&&(ucount<=2||upper>=63||possible<needed)?3:0;
   end
   3:begin
    if(m[row])begin
     remaining<=rest[5:0];low<=rest[14:6];lowrank<=0;pos<=0;num<=0;
     immediate<=pts[row]+((needed!=0&&got>=needed)?50:0);
     deficit<=got>=needed?0:needed-got;
     state<=4;
    end else state<=12;
   end
   4:begin
    if(low[0])begin lowrank<=lowrank+inc;num<=num+1;end
    low<=low>>1;pos<=pos+1;
    if(pos==8)state<=5;
   end
   5:begin
    lowrank<=lowrank+(num==0?0:num==1?1:num==2?10:46);
    addr<=origin;digit<=0;state<=6;
   end
   6:begin
    partial<=immediate*4+((kind==1||kind==2)?(basic+3*weight)*4-32:0);
    if(kind==1)begin
     if(deficit!=0&&digit<6)begin digit<=digit+1;deficit<=deficit>weight?deficit-weight:0;end
     else state<=7;
    end else begin digit<=kind==2?(deficit>=step?step-1:deficit):0;state<=7;end
   end
   7:begin
    if(lowrank!=0)begin lowrank<=lowrank-1;addr<=addr+step;end
    else begin addr<=addr+digit;state<=8;end
   end
   8:state<=9;
   9:begin candidate<=partial+data;state<=10;end
   10:begin if(!pick||candidate>best)begin pick<=32+row;best<=candidate;end state<=12;end
   12:if(row==14)begin state<=0;use_result<=1;end else begin row<=row+1;state<=3;end
   default:state<=0;
  endcase
 end
endmodule
