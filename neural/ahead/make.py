from pathlib import Path
import sys
w=int(sys.argv[1]);s=Path('base.sv').read_text()
s=s.replace('reg signed [22:0] best;assign winner=best;',f'''localparam W={w}, D=W+13;
reg [W-1:0] best,peak;
assign winner=best;
reg [4:0] outer;
reg [14:0] draw;
reg [D-1:0] acc;
reg inner;
wire [5:0] action=inner?{{2'b10,slot}}:outer==31?{{2'b10,slot}}:{{1'b0,outer}};
reg [3:0] slot;
reg [2:0] digits,rem;
reg [4:0] steps;
reg [14:0] advance;
reg carry;
integer t;
always @* begin
 carry=1;advance=draw;
 for(t=0;t<5;t=t+1) if(!outer[t]&&carry)begin
 carry=draw[3*t+:3]==6;
 advance[3*t+:3]=carry?1:draw[3*t+:3]+1;
 end
end
wire [3:0] partial={{rem,acc[D-1]}};
wire [14:0] hand;
'''+''.join(f'assign hand[{3*b}+:3]=inner&&!outer[{b}]?draw[{3*b}+:3]:dice[{3*b}+:3];\n' for b in range(5)))
s=s.replace('reg [5:0] action,j;', 'reg [5:0] j;').replace('&&dice[3*b','&&hand[3*b')
i=s.index('always @(posedge clk)');j=s.index(' end else if(i<80)',i)
q=s[j:s.index(' if(k==15)begin',j)]
s=s[:i]+'''wire [W-1:0] val=total< -32768?0:total>=32768?{W{1'b1}}:(total+32768)>>(16-W);
wire [W-1:0] candidate=inner?acc[W-1:0]:val;
wire [5:0] result=inner?{1'b0,outer}:action;
wire [13:0] key=inner?held:rankkey;
reg [13:0] held;
always @(posedge clk)begin
 done<=0;
 if(rst)i<=127;
 else if(start)begin
 outer<=rolls==0?31:0;slot<=0;inner<=0;best<=0;tiekey<='1;i<=83;
 end else if(i==83)begin
 if(!wr&&rolls==1)begin
 inner<=1;draw<={5{3'd1}};held<=rankkey;digits<=5-n;peak<=0;acc<=0;i<=83;
 end else if(wr&&!m[row])i<=84;
 else begin i<=0;j<=0;k<=0;bitpos<=0;h<=0;z<=0;sum<=sc*512+$signed(adj);end
'''+q+''' if(k==15)begin
 if(inner)begin if(val>peak)peak<=val;i<=84;end else i<=87;
 end else i<=0;end end
 else if(i==84)begin
 i<=83;
 if(wr&&slot!=14)slot<=slot+1;
 else if(inner)begin
 acc<=acc+peak;slot<=0;draw<=advance;peak<=0;
 if(carry)begin i<=86;steps<=D;rem<=0;end end
 else if(wr)begin done<=1;i<=127;end
 else outer<=outer+1;
 end else if(i==86)begin
 acc<={acc[D-2:0],partial>=6};rem<=partial>=6?partial-6:partial;
 steps<=steps-1;
 if(steps==1)begin rem<=0;steps<=D;digits<=digits-1;if(digits==1)i<=87;end
 end else if(i==87)begin
 if(candidate>best||(candidate==best&&key<tiekey))begin best<=candidate;choice<=result;tiekey<=key;end
 inner<=0;i<=84;
 end
end
endmodule'''
if len(sys.argv)>2:exec(Path("lean").read_text())
if "cache" in sys.argv:exec(Path("cache").read_text())
print(s)
