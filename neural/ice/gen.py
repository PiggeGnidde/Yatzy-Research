from pathlib import Path
import sys,re
name=sys.argv[1]
s=Path('original.sv').read_text()
if 'scan' in name:
 s=s.replace('action<=rolls==0?32:0;state<=1;slot<=0','action<=rolls==0?32:0;state<=1;slot<=225').replace(' slot<=0;\n if(action==46)',' slot<=225;\n if(action==46)').replace('else if(slot==224)state<=2;', 'else if(slot==224)state<=2;else if(slot>=225)slot<=slot==230?0:slot+1;')
 a=s.index(' n=0;k=');b=s.index(' pick=phase',a)
 s=s[:a]+''' hits=0;tot=0;sm=0;lc=0;
 tr=k>=3?f:0;quad=k>=4?f:0;
 p=k<2?0:l>=2&&g>f?g:f;
 q=l<2?0:g>f?f:g;
 '''+s[b:]
 pre="""wire [2:0] face=slot[2:0];
reg [2:0] count;
integer di;
always @* begin
 count=0;
 for(di=0;di<5;di=di+1)
 if((action[5]||action[di])&&dice[3*di+:3]==face)count=count+1;
end
wire [2:0] oldK=face==1?0:k[2:0];
wire [2:0] oldL=face==1?0:l[2:0];
wire [2:0] oldF=face==1?0:f[2:0];
always @(posedge clk)if(slot>=225&&slot<=230)begin
 u[face]<={1'b0,count};
 n<=(face==1?0:n)+count;
 s<=(face==1?0:s)+face*count;
 if(count!=0&&count>=oldK)begin
  l<=oldK;g<=oldF;k<=count;f<=face;
 end else begin
  k<=oldK;f<=oldF;
  if(count!=0&&count>=oldL)begin l<=count;g<=face;end
  else begin l<=oldL;g<=face==1?0:g;end
 end
end
"""
 s=s.replace('assign correction=',pre+'assign correction=')
if 'bit' in name:
 a=s.index('module mask');b=s.index('module net')
 t=s[a:b].replace('output reg [3:0] token','input [1:0] plane,output reg bitval')
 t=t[:t.index('always @*')]+'always @* begin case({plane,addr})\n'
 for k,v in re.findall(r"(\d+):token=4'b([01]+);",s[a:b]):
  for p,x in enumerate(v[::-1]):t+=f"{int(k)+4096*p}:bitval=1'b{x};\n"
 t+="default:bitval=1'bx;endcase end\nendmodule\n"
 s=s[:a]+t+s[b:]
 s=s.replace(' wire [3:0] token;',""" reg [2:0] buf3;
 reg [1:0] plane;
 wire bitval;
 wire [3:0] token={bitval,buf3};
 always @(posedge clk)begin
 if(go||bitpos==6)plane<=0;
 else if(plane!=3)begin plane<=plane+1;buf3<={bitval,buf3[2:1]};end
 end""").replace('else bitpos<=bitpos+1;', 'else if(plane==3)bitpos<=bitpos+1;').replace('end else if(bitpos!=6)acc<=total;', 'end else if(plane!=3)begin end else if(bitpos!=6)acc<=total;')
if 'fold' in name:
 s=s.replace('224','240') if False else s.replace('slot!=224','slot!=240').replace('slot==224','slot==240')
 s=s.replace('phase==13?', 'phase>=13?').replace('arg=phase==0?mar:', 'arg=phase==14?pick:phase==0?mar:')
 s=s.replace('else if(phase==13)begin writeNorm<=newval;writeGain<=gain;end','else if(phase==13&&action[5])ta<=newval;else if(phase==14&&action[5])tb<=curval;')
 s=s.replace('dead?-2048:writeNorm','dead?-2048:ta').replace('writeGain+2','gain+2').replace('writeGain==8192','gain==8192').replace('(writeGain*ff+8)>>>4','tb')
if 'round' in name:
 for key in ['tenth','fifth','root','divn','over36']:
  s=re.sub(r'('+key+r'=)(\d+);',lambda m:m[1]+str(((int(m[2])+16)//32)*32)+';',s)
if 'bit' in name and name[-1].isdigit():
 import random
 order=list(range(14));random.Random(int(name.split('bit')[-1])).shuffle(order)
 def ren(m):
  key=int(m[1])
  return str(sum(((key>>i)&1)<<k for k,i in enumerate(order)))+':bitval='
 s=re.sub(r'(?m)^(\d+):bitval=',ren,s)
 s=s.replace('case({plane,addr})','case({'+','.join(('plane['+str(i-12)+']' if i>=12 else 'addr['+str(i)+']') for i in order[::-1])+'})')
if 'half' in name:
 a=s.index('module mask');b=s.index('module net')
 t=s[a:b].replace('output reg [3:0] token','input phase2,output reg [1:0] val2')
 t=t[:t.index('always @*')]+'always @* begin case({phase2,addr})\n'
 order=['3210','3120','3021','2130','2031','1032'][int(name[-1])]
 for k,v in re.findall(r"(\d+):token=4'b([01]+);",s[a:b]):
  u=''.join(v[3-int(i)] for i in order)
  for p,x in enumerate([u[2:],u[:2]]):t+=f"{int(k)+4096*p}:val2=2'b{x};\n"
 t+="default:val2=2'bxx;endcase end\nendmodule\n"
 s=s[:a]+t+s[b:]
 token='{'+','.join('joint['+str(3-order.index(i))+']' for i in '3210')+'}'
 s=s.replace(' wire [3:0] token;',""" reg [1:0] buf2;
 reg phase2;
 wire [1:0] val2;
 wire [3:0] joint={val2,buf2};
 wire [3:0] token=ORDER;
 always @(posedge clk)begin
 if(go||bitpos==6)phase2<=0;
 else if(!phase2)begin phase2<=1;buf2<=val2;end
 end""".replace('ORDER',token)).replace('else bitpos<=bitpos+1;', 'else if(phase2)bitpos<=bitpos+1;').replace('end else if(bitpos!=6)acc<=total;', 'end else if(!phase2)begin end else if(bitpos!=6)acc<=total;')
print(s)
