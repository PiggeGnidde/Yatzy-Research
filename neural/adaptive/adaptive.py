from pathlib import Path
import sys
cap,limit=map(int,sys.argv[1:3])
s=Path('start.sv').read_text()
s=s.replace('reg inner;',f'''reg inner,review,closegap;
reg [W-1:0] leader;
localparam MARGIN={cap};''')
s=s.replace('wire [W-1:0] candidate=', 'wire [W-1:0] direct=')
s=s.replace('wire [5:0] result=', '''wire [W-1:0] candidate=inner?acc[W-1:0]:direct;
wire [5:0] result=''')
s=s.replace('outer<=rolls==0?', 'review<=0;closegap<=0;outer<=rolls==0?')
s=s.replace('if(1\'b0)begin','if(i==88)begin')
i=s.index(' end else if(i==83)begin');j=s.index('if(wr&&!m[row])',i)
s=s[:i]+''' end else if(i==88)begin
 inner<=1;draw<={5{3'd1}};digits<=5-n;peak<=0;acc<=0;i<=83;
 end else if(i==83)begin
 '''+s[j:]
s=s.replace('if(k==6)begin\n i<=87;', 'if(k==6)begin\n if(inner)begin if(val>peak)peak<=val;i<=84;end else i<=87;')
s=s.replace('else outer<=outer+1;',"""else if(outer==30&&rolls==1&&!review&&closegap)begin
 review<=1;leader<=best;outer<=0;best<=0;tiekey<='1;end
 else outer<=outer+1;""")
s=s.replace('if(candidate>best||', '''if(review&&!wr&&!inner)begin
 if(direct+MARGIN>=leader)i<=88;else i<=84;
 end else begin
 if(!review&&!wr&&key!=tiekey)begin
 if(candidate>best+MARGIN)closegap<=0;
 else if(candidate+MARGIN>=best)closegap<=1;
 end
 if(candidate>best||''').replace('inner<=0;i<=84;','inner<=0;i<=84;end')
if limit==35:
 s=s.replace("if(outer==30", "if(($countones(m)<=5)&&outer==30")
if limit in (35,36):
 s=s.replace('D=W+13','D=W+6').replace('reg [14:0] draw;', 'reg [5:0] sampleid;reg [14:0] draw;')
 i=s.index('reg [14:0] advance;');j=s.index('wire [3:0] partial',i)
 s=s[:i]+'''integer t,offset;reg [14:0] draws;
 always @* begin case(sampleid)
'''+Path('samples.sv').read_text()+'''default:draws=0;endcase
 draw=0;offset=0;
 for(t=0;t<5;t=t+1) if(!outer[t])begin
 draw[3*t+:3]=draws[offset+:3];offset=offset+3;
 end end
''' +s[j:]
 s=s.replace("draw<={5{3'd1}};digits<=5-n","sampleid<=0;digits<=n==4?1:2")
 s=s.replace('draw<=advance;', 'sampleid<=sampleid+1;').replace('if(carry)begin','if(sampleid==(digits==1?5:35))begin')
print(s)
