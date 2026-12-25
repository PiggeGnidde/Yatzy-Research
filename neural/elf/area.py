from pathlib import Path
import re
for p in sorted(Path('.').glob('d*/summary')):
 t=p.read_text()
 if 'Networks are equivalent' not in t:continue
 out=[]
 for label in ('encoder','mask','net','control','design hierarchy'):
  s=t.split('=== '+label+' ===')[-1].split('===')[0]
  d,n,i=[int((re.findall(r'(\d+)\s+\$_'+cell+'_',s)or[0])[0])for cell in ['DFF_P','NAND','NOT']]
  out.append(9*d+n+i)
 assert sum(out[:4])==out[-1]
 print(p.parent.name[1:],*out,d,n,i)
