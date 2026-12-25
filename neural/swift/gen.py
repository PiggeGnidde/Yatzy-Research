from pathlib import Path
import sys
kind=sys.argv[1]
s=Path('base.sv').read_text()
if 'bonus' in sys.argv:
 numb=8 if 'eight' in sys.argv else 4
 data=[list(map(int,l.split())) for l in Path('b'+str(numb)).read_text().splitlines()[1:]]
 i=s.index('32:begin case')
 j=s.index('38:adj=')
 import re
 old=[int(v) for v in re.findall(r'^[0-5]:adj=(-?\d+);',s[i:j],re.M)]
 assert len(old)==36
 tab=''
 for f in range(6):
  tab+=f'{32+f}:begin case({{u[{f+1}],bucket}})\n'
  for c in range(6):
   for b in range(numb):tab+=f'{numb*c+b}:adj={old[6*f+c]+data[6*f+c][b]};\n'
  tab+='default:adj=0;endcase end\n'
 s=s[:i]+tab+s[j:]
 s=s.replace('reg [5:0] j;', '''integer avail;reg [1:0] bucket;integer gap,left;
 always @* begin
 avail=m[0]+2*m[1]+3*m[2]+4*m[3]+5*m[4]+6*m[5];
 left=avail-row-1;gap=deficit-sc;
 bucket=gap<=0?0:gap>5*left?3:gap>3*left?2:1;
 end
reg [5:0] j;''')
 if numb==8:
  s=s.replace('reg [1:0] bucket','reg [2:0] bucket').replace('gap>5*left?3:gap>3*left?2:1','gap>5*left?7:gap>3*left+5?6:gap>3*left+2?5:gap>3*left?4:gap>3*left-2?3:gap>3*left-5?2:1').replace('signed [12:0] adj','signed [13:0] adj')
if kind=='direct':
 s=s.replace('!wr&&rolls==1',"1'b0")
elif kind=='select':
 s=s.replace('reg [14:0] draw;', '''reg [4:0] pickmask;
 reg [W+13:0] cutoff,leader;
 reg [1:0] passes;
 reg ranking;
 reg [5:0] sampleid;
 reg [14:0] draw;
 wire [W+13:0] quality={peak,~rankkey};
 ''')
 s=s.replace('D=W+13','D=W+6')
 i=s.index('reg [14:0] advance;');j=s.index('wire [3:0] partial',i)
 s=s[:i]+'''integer t,offset;
 reg [14:0] draws;
 always @* begin case(sampleid)
'''+Path('samples.sv').read_text()+'''default:draws=0;endcase
 draw=0;offset=0;
 for(t=0;t<5;t=t+1) if(!outer[t])begin
 draw[3*t+:3]=draws[offset+:3];offset=offset+3;
 end end
''' +s[j:]
 s=s.replace('outer<=rolls==0?',"""leader<=0;cutoff<='1;passes<=0;ranking<=rolls==1;
 outer<=rolls==0?""")
 s=s.replace('if(!wr&&rolls==1)begin','if(!wr&&rolls==1&&!ranking)begin').replace("draw<={5{3'd1}};digits<=5-n","sampleid<=0;digits<=n==4?1:2")
 s=s.replace('draw<=advance;', 'sampleid<=sampleid+1;').replace('if(carry)begin','if(sampleid==(digits==1?5:35))begin')
 s=s.replace('else outer<=outer+1;', '''else if(rolls==1)begin
 if(ranking)begin
 if(outer==30)begin
 ranking<=0;
 if(leader==0)outer<=31;else begin outer<=pickmask;cutoff<=leader;end
 end else outer<=outer+1;
 end else begin
 if(passes==2)outer<=31;
 else begin ranking<=1;outer<=0;passes<=passes+1;leader<=0;end
 end
 end else outer<=outer+1;''')
 s=s.replace('if(candidate>best', '''if(ranking)begin
 if(quality<cutoff&&quality>leader)begin leader<=quality;pickmask<=outer;end
 end else if(candidate>best''')
print(s)
