from pathlib import Path
import sys
name=sys.argv[1]
s=Path('p0.sv').read_text()
nodes=[list(map(int,l.split())) for l in Path(name).read_text().splitlines()]
def expr(i):
 a,b,l,r=nodes[i]
 if a<0:return "1'b"+str(b)
 if a<4:c=['rowGap','firstRow','nextRow','deficit'][a]+'<='+str(b)
 elif a<19:c=f'!m[{a-4}]'
 elif a<49:c=('firstRow' if a<34 else 'nextRow')+'!='+str((a-19)%15)
 else:raise ValueError(a)
 return f'(({c})?{expr(l)}:{expr(r)})'
s=s.replace('assign winner=best;',"""reg [10:0] firstVal,nextVal;
reg [3:0] firstRow,nextRow;
wire [10:0] rowGap=firstVal-nextVal;
wire flip=choice[5]&&nextRow!=15&&rowGap<=128&&"""+expr(0)+""";
assign winner=best;""")
s=s.replace('else if(start)begin','else if(start)begin firstVal<=0;nextVal<=0;firstRow<=15;nextRow<=15;')
s=s.replace('if(candidate>best||','''if(wr&&!inner)begin
 if(candidate>firstVal||firstRow==15)begin
 nextVal<=firstVal;nextRow<=firstRow;firstRow<=slot;firstVal<=candidate;end
 else if(candidate>nextVal||nextRow==15)begin nextRow<=slot;nextVal<=candidate;end
 end
 if(candidate>best||''')
s=s.replace('else if(wr)begin done<=1;', 'else if(wr)begin if(flip)begin choice<={2\'b10,nextRow};best<=nextVal;end done<=1;')
print(s)
