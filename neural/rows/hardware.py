from pathlib import Path
import sys,re
mode,name=sys.argv[1:3]
s=Path('start.sv' if mode=='direct' else 'p0.sv').read_text()
c=list(map(int,Path(name).read_text().split()))
def replace(m):
 f=len(re.findall(r'^3[2-7]:begin case',s[:m.start()],re.M))-1
 i=int(m[1]);b=int(m[2])
 k=f*24+i if i<24 else 144+i-38
 return f'{i}:adj=(rolls==0?{b+32*c[k]}:{b});' if c[k] else m[0]
s=re.sub(r'^(\d+):adj=(-?\d+);',replace,s,flags=re.M)
print(s)
