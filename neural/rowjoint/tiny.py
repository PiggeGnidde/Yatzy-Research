import sys,subprocess
from pathlib import Path
s=subprocess.check_output([sys.executable,'exact.py',sys.argv[1]],text=True)
k=int(sys.argv[2]);v=list(map(int,Path('cal'+str(k)).read_text().split()))
code='reg signed [6:0] adjust;always @* begin case(row)\n'
for i in range(15):
 code+=str(i)+':'
 if k==0:code+='adjust='+str(v[i])+';\n';continue
 index=f'u[{i+1}]' if i<6 else "3'd0"
 if k==2:index='{'+index+','+('bucket' if i<6 else 'deficit==0?2\'d0:deficit>5*avail?2\'d3:deficit>3*avail?2\'d2:2\'d1')+'}'
 code+='begin case('+index+')\n'
 for j in range((6 if i<6 else 1)*(4 if k==2 else 1)):
  code+=f'{j}:adjust={v[(i*6 if i<6 else i+30)*(4 if k==2 else 1)+j]};\n'
 code+='default:adjust=0;endcase end\n'
code+='default:adjust=0;endcase end\n'
s=s.replace('reg signed [6:0] tweak;',code+'reg signed [6:0] tweak;').replace('0:tweak=(!wr&&(rolls==2&&!inner)&&((8\'d53','0:tweak=(wr&&rolls==0)?adjust:(!wr&&(rolls==2&&!inner)&&((8\'d53')
print(s)
