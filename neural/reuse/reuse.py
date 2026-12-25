from pathlib import Path
import sys
n=int(sys.argv[1]);direct=len(sys.argv)>2
s=Path('start.sv' if direct else 'p0.sv').read_text()
def pos(r):return 'slot<='+r if direct else 'scan<={2\'b10,'+r+'}'
pre="""reg [1:0] passno;
wire [14:0] excludeRows=(passno==0?15'd0:acc[14:0])|(15'b1<<choice[3:0]);
wire [62:0] feedback;
assign feedback[20:0]={deficit,m};
assign feedback[35:21]=15'b1<<row;
assign feedback[41:36]=sc[5:0];
wire signed [31:0] balance=$signed({1'b0,deficit})-3*avail;
wire signed [31:0] afterRow=row<6?delta:balance;
assign feedback[50]=row<6;
assign feedback[51]=deficit==0;
assign feedback[52]=deficit>5*avail;
assign feedback[53]=sc==0;
assign feedback[54]=balance>0;
assign feedback[55]=row<6&&gap<=0;
assign feedback[56]=row<6&&gap>5*left;
assign feedback[60:57]=row;
assign feedback[61]=sc>=15;
assign feedback[62]=balance<=-4;
"""
for t in range(8):pre+=f'assign feedback[{42+t}]=afterRow>{t-4};\n'
pre+='reg signed [6:0] offset3;always @* begin case(j)\n'
for k,line in enumerate(Path(f'f{n}.lut').read_text().splitlines()):
 a,b,c,o,v=map(int,line.split())
 pre+=f"{k}:offset3=((8'd{o}>>{{feedback[{a}],feedback[{b}],feedback[{c}]}})&1)?{v}:0;\n"
pre+='default:offset3=0;endcase end\n'
s=s.replace('wire signed [19:0] src=',pre+'wire signed [19:0] src=')
s=s.replace('term=i==85?', 'term=i==91?($signed(offset3)<<<5):i==85?').replace('token[4]?','(token[4]&&i!=91)?')
s=s.replace('else if(start)begin','else if(start)begin passno<=0;')
s=s.replace('if(wr&&!m[row])','if(wr&&(!m[row]||(passno!=0&&acc[row])))')
s=s.replace('else if(wr)begin done<=1;i<=127;end',"""else if(wr)begin
 if(!choice[5])begin done<=1;i<=127;end
 else begin
 acc[14:0]<=excludeRows;
 POS;passno<=passno+1;
 sum<={{5{~best[10]}},best[9:0],5'b0};j<=0;i<=91;end
 end""".replace('POS',pos('choice[3:0]')))
s=s.replace('else if(i==87)begin',"""else if(i==91)begin
 sum<=total;
 if(j==LAST)i<=92;else j<=j+1;
 end else if(i==92)begin
 if(passno==3||!(|(m&~acc[14:0])))begin
 done<=1;i<=127;
 if(passno==1||candidate>peak)best<=candidate;
 else begin choice<={2'b10,draw[3:0]};best<=peak;end
 end else begin
 if(passno==1||candidate>peak)begin peak<=candidate;draw[3:0]<=choice[3:0];end
 best<=0;tiekey<='1;POS;i<=83;
 end
 end else if(i==87)begin""".replace('LAST',str(n-1)).replace('POS',pos("4'd0")))
print(s)
