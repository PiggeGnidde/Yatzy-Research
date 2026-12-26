from pathlib import Path
import sys
n=sys.argv[1]
g,*w=Path(n+'.net').read_text().splitlines()
h,t,_,_=map(int,g.split())
rom=[]
for i,line in enumerate(w):
 for j,v in enumerate(map(int,line.split())):
  if v and not (t==1 and 45<=i<45+h):rom.append(f'{(16 if h>8 else 8)*((61 if h>8 else 53) if i==45+h else i)+j}:weight={v};')
s=Path('mono.sv').read_text().replace('HEIGHT',str(h)).replace('STEPS',str(t)).replace('ROM','\n'.join(rom))
if h>8:
 s=s.replace("reg [2:0] lane,plane;", "reg [3:0] lane;reg [2:0] plane;").replace("[8:0] address","[9:0] address").replace("6'd53","6'd61").replace("ptr[2:0]","ptr[3:0]").replace("-500000","-900000")
if t>15:s=s.replace('reg [3:0] iter;',f'reg [{t.bit_length()-1}:0] iter;')
print(s)
