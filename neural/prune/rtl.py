import subprocess,sys
from pathlib import Path
name=sys.argv[1]
s=subprocess.check_output([sys.executable,'gen.py','direct','bonus'],text=True)
decl="""reg [62:0] sig;
integer delta;
always @* begin
 sig=0;sig[20:0]={deficit,m};
 sig[45]=rolls==2;sig[48:46]=wr?u[row+1]:n;sig[51:49]=top;
 delta=gap-3*left;
 sig[61]=deficit>3*avail;sig[62]=deficit==0;
"""
for f in range(6):
 for c in range(4):
  decl+=f"sig[{21+4*f+c}]=wr?(row=={f}&&{int(c==0)}):u[{f+1}]>{c};\n"
for i in range(8):decl+=f"sig[{53+i}]=delta>{i-4};\n"
decl+='end\nreg signed [6:0] tweak;always @* begin case(j)\n'
idx=0
split=int(name.split('-')[0])>0
for count,file,cond in zip(map(int,name.split('-')),['first','both','bonus'],['!wr&&rolls==2','!wr&&rolls==1' if split else '!wr','wr&&row<6']):
 lines=Path(file).read_text().splitlines()+Path(file+'.extra').read_text().splitlines()
 assert len(lines)>=count
 for line in lines[:count]:
  a,b,c,op,v=map(int,line.split())
  decl+=f"{idx}:tweak=({cond}&&((8'd{op} >> {{sig[{a}],sig[{b}],sig[{c}]}})&1))?{v}:0;\n"
  idx+=1
decl+='default:tweak=0;endcase end\n'
s=s.replace('wire signed [22:0] src',decl+'wire signed [22:0] src').replace('term=i<=80?', 'term=i==85?($signed(tweak)<<<5):i<=80?')
s=s.replace('else begin i<=0;j<=0;k<=0;', 'else begin i<=85;j<=0;k<=0;').replace('end else if(i<80)begin',f'end else if(i==85)begin sum<=total;if(j=={idx-1})begin i<=0;j<=0;end else j<=j+1;end else if(i<80)begin')
print(s)
