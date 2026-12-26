from pathlib import Path
import subprocess,sys
s=Path('start.sv').read_text() if sys.argv[1]=='direct' else subprocess.check_output([sys.executable,'micro.py',sys.argv[1]],text=True)
s=s.replace('else if(i<80)begin h<=total;i<=i+1;end','''else if(i<80)begin h<=total;
 if(i==45&&!wr)i<=64;
 else if(wr&&i==20)i<=row<6?21+4*row:46+row;
 else if(wr&&i>=21&&i<45&&i[1:0]==0)i<=46+row;
 else if(wr&&i>=46&&i<61)i<=row<6?61:64;
 else if(wr&&i==61)i<=64;
 else i<=i+1;end''')
print(s)

