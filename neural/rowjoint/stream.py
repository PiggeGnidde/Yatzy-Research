import os,subprocess,sys
from pathlib import Path
s=subprocess.check_output([sys.executable,'chip.py',sys.argv[1],sys.argv[2]],text=True)
s=s.replace('vec2[0:63];','tmpact;reg signed [39:0] outsum;reg stream;')
s=s.replace('coef=rom[pc]',"coef=rom[stream?14'd11136+dst:pc]").replace("pc<11136?{1'b0,vec1[srcid]}:{1'b0,vec2[srcid[5:0]]}","stream?{1'b0,tmpact}:{1'b0,vec1[srcid]}")
s=s.replace('nxt=mac+operand*coef','nxt=(stream?outsum:mac)+operand*coef')
s=s.replace('i<=93;mac<=0;', 'i<=93;stream<=0;outsum<=0;mac<=0;')
s=s.replace('if(pc==11199)begin','if(stream&&dst==63)begin')
s=s.replace('end else begin\n pc<=pc+1;', '''end else if(stream)begin
 stream<=0;outsum<=nxt;dst<=dst+1;
 end else begin
 pc<=pc+1;''')
s=s.replace('if(pc<4992)vec1[dst]<=act;else vec2[dst[5:0]]<=act;', '''if(pc<4992)vec1[dst]<=act;else begin tmpact<=act;stream<=1;end''')
s=s.replace('dst<=pc==4991?0:dst+1;', 'if(pc<4992)dst<=pc==4991?0:dst+1;')
print(s)
