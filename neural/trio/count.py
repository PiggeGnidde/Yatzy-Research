from pathlib import Path
import re
for p in sorted(Path('.').glob('*/summary')):
 if not re.fullmatch('plus1|share.|omit|regen|joint.*|round.*|sub2.|four.|folded.*',p.parent.name):continue
 s=p.read_text().split('=== design hierarchy ===')[-1]
 if 'Networks are equivalent' not in s: continue
 d,n,i=[int(re.search(r'(\d+)\s+\$_'+cell+'_',s)[1]) for cell in ['DFF_P','NAND','NOT']]
 print(p.parent.name,9*d+n+i,d,n,i)
