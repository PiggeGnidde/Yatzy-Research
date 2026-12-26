import sys
from pathlib import Path
prog=list(map(int,Path('programs').read_text().splitlines()[int(sys.argv[1])].split()))
s=Path('source.sv').read_text()
s=s.replace('reg inner,review,closegap;', 'reg inner,review;')
i=s.index('wire [10:0] MARGIN');j=s.index('\n',i)
s=s[:i]+s[j:]
i=s.index('always @(posedge clk)')
s=s[:i]+'''wire [26:0] conds={best>=1008,best[10],tiekey[12:10],rolls==2,deficit,m};
wire [10:0] diff=(candidate>best)?candidate-best:best-candidate;
wire [6:0] gap2=diff>63?64:diff[6:0];
reg flag;reg [5:0] width;
always @* begin
 flag=0;width=0;
 case(j[3:0])
'''+''.join(f'{a}:flag=conds[{b}];\n' if a<7 else f'{a}:width={(1<<b)-1};\n' for a,b in enumerate(prog))+'''default:width=0;endcase
end
'''+s[i:]
s=s.replace('closegap<=0;outer','acc<=64;outer')
i=s.index('else if(outer==30');j=s.index(' end else if(i==89)',i)
s=s[:i]+'''else if(outer==30&&rolls!=0&&!review)begin i<=90;j<=0;end
 else outer<=outer+1;
 end else if(i==90)begin
 if(j<7)j<=2*j+1+flag;
 else begin
 i<=83;
 if(width!=0&&acc[6:0]<=width)begin
 review<=1;leader<=best<width?0:best-width;outer<=0;best<=0;tiekey<='1;end
 else outer<=31;
 end
'''+s[j:]
s=s.replace('if(direct+MARGIN>=leader)','if(direct>=leader)')
s=s.replace('if(candidate>best+MARGIN)closegap<=0;\n else if(candidate+MARGIN>=best)closegap<=1;',"""if(tiekey!='1&&(candidate>best||gap2<acc[6:0]))acc[6:0]<=gap2;""")
print(s)

