from pathlib import Path
import re
for p in sorted(Path('.').glob('d*/summary')):
 s=p.read_text().split('=== chip ===')[-1]
 if 'Networks are equivalent' not in s: continue
 if '$lut' in s:continue
 d,n,i=[int(re.search(r'(\d+)\s+\$_'+cell+'_',s)[1]) for cell in ['DFF_P','NAND','NOT']]
 print(p.parent.name[1:],9*d+n+i,d,n,i)

