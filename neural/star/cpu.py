# Assemble four fields (source, shift, predicate, signed second operand) per input.
from pathlib import Path
src=['0'];guards=['1'];words={}
def addr(tab,x):
 if x not in tab:tab.append(x)
 return tab.index(x)
def put(i,a='1',sh=10,cond='1',op=0,mode=0):
 words[64*mode+i]=(addr(src,a),sh,addr(guards,cond),op)
put(0);put(1,'tenth(rows)',0);put(2,'divn(rows)',0);put(3,'root(m[5:0])',0)
put(4,'h',0);put(5,cond='live')
for i in range(6,15):put(i,cond=f'm[{i}]')
put(16,cond='mono');put(17,'1<<(k-2)',10,'mono&&k>=2&&m[14]')
put(18,'s',8,'m[13]',1);put(19,'(k>=2?4:1)*(f-3)',8,'m[6]&&k&&f>3')
put(20,'(f+g-7)*l',8,'m[7]&&k<=2')
put(21,'l*(f+g-6)',8,'m[12]&&n==k+l&&k<=3')
put(22,'mult',0,'m[8]');put(23,'mult',0,'m[9]')
put(24,cond='twos&&m[7]');put(25,'m[10]+m[11]',10,'solo')
put(26,'(l+1)*(f-3)',8,'m[12]&&n==k+l&&k==3')
put(27,'f-4',10,'k==1&&n==1&&m[6]&&f>4')
put(28,'k==3?1:3',10,'m[14]&&k>=3&&mono')
put(29,'f+g',10,'m[7]&&twos',2);put(30,'first?tenth(s):-tenth(s)',0)
put(31,cond='first');put(32,'n',9);put(33,'s',8,'1',1);put(34,'k');put(35,cond='twos&&m[12]')
put(36,'k*f',7);put(37,'f-4',9,'k==1')
for i in [0,1]:
 c=f'solo&&!u[{6-5*i}]&&m[{10+i}]'
 put(38+i,'n==4?3:n==3?1:0',10,c);put(51+i,cond=c+'&&n>=2&&first')
put(40,'hits');put(41,'tot',7);put(42,'k',10,'openface');put(43,'k*f',7,'openface')
put(44,'tb',0,'openface');put(45,'s',8,'solo',1);put(46,'s',8,'m[13]&&first',1)
put(47,'k==2?1:2',10,'m[14]&&k>=2&&mono&&first')
put(48,'f+g',10,'m[7]&&k<=2&&l==1',2);put(49,'f-3',10,'m[7]&&k==2')
put(50,'k+l-2',10,'m[12]&&n==k+l&&k<=3')
put(53,'f+g',10,'m[7]&&k+l==n&&l==1',2)
put(54,cond='mono&&openface');put(55,cond='first&&mono&&openface');put(56,cond='n==0')
put(57,'lc',4);put(58,'tot',6,'1',3);put(59,'x[59]',0);put(61,'sb',0)
put(62,'over36(sm)',0);put(63,'ta',0,'mono&&openface')
for mode in [1,2]:put(15,mode=mode)
def wr(*args,**kwargs):put(*args,mode=1,**kwargs)
wr(16);wr(17,'ff',8);wr(18,'hit?2048:dead?-2048:ta',0)
wr(19,'(y-3)*ff',7);wr(20,'gain>>>2',0);wr(21,cond='hit')
wr(45,'hit?2048:dead?-2048:ta',0,'1',4);wr(46,'y-3');wr(47,'(y-3)*ff',8,'y>3')
wr(48,'tb',0);wr(49,cond='r>0&&hit');wr(50,cond='dead');wr(51,cond='gain==8192')
wr(52,'hit?2048:dead?-2048:ta',0,'live',4);wr(53,cond='r==0')
for i in range(6,15):put(16+i,cond=f'c=={i}',mode=2)
assert len(src)<64 and len(guards)<64
v="""wire [1:0] kind=(index<15||!wr)?0:(c<6?1:2);
reg [5:0] source,guard;
reg [3:0] shift;
reg [2:0] opcode;
reg signed [15:0] busA,busB;
reg allow;
always @* begin
 case({kind,index})
"""
for pc,(a,sh,g,op) in sorted(words.items()):
 v+=f"{pc}:{{source,shift,guard,opcode}}=19'd{(a<<13)+(sh<<9)+(g<<3)+op};\n"
v+="default:{source,shift,guard,opcode}=0;endcase\n case(source)\n"
for i,z in enumerate(src):v+=f'{i}:busA={z};\n'
v+="default:busA=0;endcase\n case(guard)\n"
for i,z in enumerate(guards):v+=f'{i}:allow={z};\n'
v+="""default:allow=0;endcase
 case(opcode)
 1:busB=n<<10;
 2:busB=7168;
 3:busB=$signed(sb)>>>2;
 4:busB=h;
 default:busB=0;
 endcase
end
wire subtract=opcode!=3&&opcode!=0;
reg bitcarry;
reg [15:0] serial;
wire [15:0] shifted=busA<<shift;
wire [1:0] bitresult={1'b0,shifted[step[3:0]]}+(busB[step[3:0]]^subtract)+(step==0?subtract:bitcarry);
always @(posedge clk)if(step<16)begin
 serial<={allow&&bitresult[0],serial[15:1]};bitcarry<=bitresult[1];
end
always @* feature=(($signed(serial)+16)>>>5)<<<5;
"""
s=Path('gold.sv').read_text()
s=s.replace('module encoder(','module encoder(input [4:0] step,').replace(' feature=x[index];','').replace('always @* prior=',v+'always @* prior=')
s=s.replace('module net(','module net(output reg [4:0] step,').replace(' encoder enc(.*);',' wire [4:0] step;encoder enc(.*);')
s=s.replace(' always @(posedge clk) if(go||bitpos==6)bitpos<=0;else bitpos<=bitpos+1;',"""wire stall=layer==0&&step<16;
always @(posedge clk)begin
 if(go||bitpos==6)begin bitpos<=0;step<=0;end
 else if(stall)step<=step+1;
 else bitpos<=bitpos+1;
end""").replace('end else if(bitpos!=6)acc<=total;','end else if(stall)begin end else if(bitpos!=6)acc<=total;')
print(s)
