import sys,subprocess
s=subprocess.check_output([sys.executable,'skip.py',sys.argv[1]],text=True)
q=int(sys.argv[2])
assert q in (216,36)
limit=3 if q==216 else 2
i=s.index('reg [14:0] advance;');j=s.index('localparam E=',i)
s=s[:i]+'''reg [14:0] advance, hand;
reg carry;
integer t,ix;
wire [4:0] dx=draw[2:0], dy=draw[5:3], dz=draw[8:6];
function [2:0] mod6(input [4:0] v);
begin mod6=v>=12?v-11:v>=6?v-5:v+1;end
endfunction
wire [14:0] faces={mod6(dx+9-dy),mod6('''+('dx+dy+dz+1' if q==216 else 'dx+dx+dy+2')+'''),'''+('draw[8:6]+3\'d1' if q==216 else 'mod6(dx+dy+1)')+''',draw[5:3]+3'd1,draw[2:0]+3'd1};
always @* begin
 carry=1;advance=draw;hand=dice;ix=0;
 for(t=0;t<3;t=t+1)if(t<digits&&carry)begin
 carry=draw[3*t+:3]==5;
 advance[3*t+:3]=carry?0:draw[3*t+:3]+1;
 end
 for(t=0;t<5;t=t+1)if(!outer[t])begin
 if(inner&&i!=87)hand[3*t+:3]=faces[3*ix+:3];ix=ix+1;
 end
end
wire [3:0] partial={rem,acc[D-1]};
''' +s[j:]
s=s.replace("draw<={5{3'd1}};digits<=5-n;",f"draw<=0;digits<=5-n>{limit}?{limit}:5-n;")
if q==216:
 s=s.replace('reg inner,review;', '''reg inner,review,pre;
 wire [5:0] smaller={1'b0,acc[23:19]};''').replace('review<=0;acc<=64;', 'review<=0;pre<=0;acc<=64;')
 s=s.replace("leader<=best<width?0:best-width;outer<=0;best<=0;tiekey<='1;",'''leader<=best<width?0:best-width;outer<=0;pre<=1;
 acc[23:18]<=width;acc[17:7]<=0;''')
 s=s.replace('else if(outer==30&&rolls', 'else if(outer==30&&pre)i<=91;\n else if(outer==30&&rolls')
 s=s.replace('end else if(i==89)begin i<=83;',"""end else if(i==91)begin
 i<=83;outer<=0;acc[17:7]<=0;
 if(acc[17:7]<=(rolls==2?160:640))begin pre<=0;best<=0;tiekey<='1;end
 else if(smaller==0||acc[6:0]>smaller)begin pre<=0;outer<=31;end
 else begin acc[23:18]<=smaller;leader<=best<smaller?0:best-smaller;end
 end else if(i==89)begin i<=83;""")
 s=s.replace('if(direct>=leader)i<=88;', '''if(pre)begin
 if(direct>=leader)acc[17:7]<=acc[17:7]+(n==4?1:n==3?6:36);
 i<=84;end else if(direct>=leader)i<=88;''')
print(s)
