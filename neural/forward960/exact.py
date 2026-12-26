from pathlib import Path
import math,sys,subprocess
s=subprocess.check_output([sys.executable,'bounded.py',sys.argv[1],'216'],text=True)
old=Path('source.sv').read_text()
s=s[:s.index('reg [14:0] advance')]+old[old.index('reg [14:0] advance'):old.index('localparam E=')]+s[s.index('localparam E='):]
cases=[]
for d in range(1,6):
 for mask in range(1<<(d-1)):
  rep=[1]
  for bit in reversed(range(d-1)):
   if mask>>bit&1:rep[-1]+=1
   else:rep.append(1)
  weight=math.factorial(d)//math.prod(map(math.factorial,rep))
  cases.append(f"{16*d+mask}: weight={weight};")
s=s.replace('localparam E=', '''reg ordered;
reg [2:0] prevdie;
reg [3:0] same;
reg [6:0] weight;
integer pos;
always @* begin
 ordered=1;prevdie=0;same=0;
 for(pos=0;pos<5;pos=pos+1) if(!outer[pos])begin
 if(draw[3*pos+:3]<prevdie)ordered=0;
 same={same[2:0],draw[3*pos+:3]==prevdie};
 prevdie=draw[3*pos+:3];
 end
 case({digits,same})
'''+'\n'.join(cases)+'''
 default:weight=1;endcase
end
wire [8:0] leaves=n==4?6:n==3?21:n==2?56:n==1?126:252;
localparam E=''')
s=s.replace('draw<=0;digits<=5-n>3?3:5-n;peak<=0;acc<=0;i<=83;',"""draw<={5{3'd1}};digits<=5-n;peak<=0;acc<=0;i<=92;""")
s=s.replace('else if(inner)i<=89;', 'else if(inner)begin i<=89;j<=0;k<=0;end')
s=s.replace('(rolls==2?160:640)','(rolls==2?960:1682)').replace('acc[17:7]+(n==4?1:n==3?6:36)','acc[17:7]+leaves')
i=s.index('end else if(i==89)begin i<=83;');j=s.index('end else if(i==86)',i)
s=s[:i]+'''end else if(i==92)begin
 if(ordered)i<=83;else draw<=advance;
 end else if(i==89)begin
 acc<=shared_sum;
 if({k[0],j}==weight-1)begin
 scan<=carry?32:rolls==2?0:32;draw<=advance;peak<=0;i<=92;
 if(carry)begin i<=86;j<=D;h<=0;end
 end else {k[0],j}<={k[0],j}+1;
 '''+s[j:]
print(s)
