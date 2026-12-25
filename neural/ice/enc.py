from pathlib import Path
s=Path('dfoldround/pair.sv').read_text()
s=s[:s.index('module old_mask')]+s[s.index('module encoder'):s.index('module mask')]
s+="""
module both(input clk,input [7:0] slot,input [14:0] dice,m,input [6:0] upper,input [1:0] rolls,input [5:0] action,index,
 output [15:0] a,b,output mismatch);
wire signed [8:0] aa,ab;
wire signed [23:0] pa,pb;
wire [13:0] ra,rb;
wire [2:0] ca,cb;
reg signed [20:0] xa,xb;
wire signed [20:0] va=(slot[3:0]==0?0:xa<<<1)+$signed(aa);
wire signed [20:0] vb=(slot[3:0]==0?0:xb<<<1)+$signed(ab);
always @(posedge clk)begin xa<=va;xb<=vb;end
old_encoder A(aa,va,ca,clk,slot>=224?8'd224:slot,dice,m,upper,rolls,action,index,a,pa,ra);
encoder B(ab,vb,cb,clk,slot,dice,m,upper,rolls,action,index,b,pb,rb);
assign mismatch=pa!=pb||ra!=rb||ca!=cb||a!=b;
endmodule
"""
Path('both.sv').write_text(s)
