import sys
n,t=sys.argv[1].rstrip('e').split('x');t=int(t)
print('''module chip(input clk,start,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,output [5:0] choice,output done);
reg [3:0] phase,p;
reg [5:0] kept,one;
wire [5:0] r=upper>=63?0:63-upper;
wire [2:0] i=5-phase;
wire [2:0] c[0:5];
wire [4:0] mask;
''')
for i in range(6):print('assign c[%s]='%i+'+'.join(f'(dice[{j*3}+:3]=={i+1})' for j in range(5))+';')
for j in range(5):
 print(f'wire [2:0] v{j}=dice[{3*j}+:3]-1;')
 unique=''.join(f'&&(v{j}!=v{l})' for l in range(j))
 print(f'assign mask[{j}]=kept[v{j}]&&(!one[v{j}]||(1{unique}));')
base=[f'm[{j}]' for j in range(15)]+['r','rolls']+[f'c[{j}]' for j in range(6)]
def emit(name,x,bits):
 rows=[list(map(int,l.split())) for l in open(name).readlines()[1:]]
 for j,(f,t,l,h,v) in reversed(list(enumerate(rows))):
  val=str(v) if l<0 else f'({x[f]}<={t})?{name}x{l}:{name}x{h}'
  print(f'wire [{bits-1}:0] {name}x{j}={val};')
 return name+'x0'
h=emit('h'+n,base+['i','c[i]','m[i]']+[f'kept[{j}]' for j in range(6)],2)
print(f'''wire [1:0] h={h};
assign choice=rolls!=0 && mask!=31 ? {{1'b0,mask}} : {{2'b10,p}};
assign done=phase==10;
wire [15:0] sub={{1'b0,m}}>>p;
''')
branch=[]
for z in range(4):
 v=emit('r'+n+'_'+str(z),base+[f'p[{j}]' for j in range(4)],1)
 b=1<<z
 branch.append(f"if(phase=={9-z})p[{z}]<= (|sub[{2*b-1}:{b}]) && ((~|sub[{b-1}:0]) || {v});")
stop="1'b0"
if sys.argv[1].endswith('e'):
 bits=''.join(row.split()[-1] for row in open("stop.dat"))[::-1]
 print(f"wire [127:0] stop=128'b{bits};")
 stop="stop[{rolls==2,kept[5:1],keep}]"
print(f"""reg [{max(1,(t-1).bit_length())-1}:0] pass;
reg changed;
wire keep=c[i]!=0 && h!=0;
wire singleonly=c[i]>1 && h==1;
wire diff=keep!=kept[i] || singleonly!=one[i];
always @(posedge clk)
if(start) begin phase<=rolls==0?6:0;p<=0;kept<=0;one<=0;pass<=0;changed<=0;end
else if(!done) begin
 phase<=phase+1;
 if(phase<6)begin
 kept[i]<=keep;one[i]<=singleonly;
 changed<=changed||diff;
 if(phase==5)begin
 if(pass<{t-1} && (pass==0 ? !{stop} : {'0' if t==2 else 'changed || diff'}))begin phase<=0;pass<=pass+1;end
 changed<=0;end
 end
""",*branch,"end endmodule",sep='\n')
