from pathlib import Path
import sys
n=int(sys.argv[1])
s=Path('start.sv').read_text()
jump='if(i==45&&!wr)i<=64;'
if n>=1:jump+='else if(i==20&&wr&&row>=6)i<=46;'
if n>=2:jump+='else if(i==20&&wr)i<=21+4*row;else if(wr&&i>=21&&i<45&&i[1:0]==0)i<=46;'
if n>=3:jump+='else if(wr&&i>=46&&i<61)i<=61;'
print(s.replace('else if(i<80)begin h<=total;i<=i+1;end','else if(i<80)begin h<=total;'+jump+'else i<=i+1;end'))
