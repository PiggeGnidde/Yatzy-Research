from pathlib import Path
import re
print('Build | NAND2 | INV | DFF | NAND2 equivalents excluding macros')
for name,file in [('v5 flat','v5.log'),('v6 flat','mapfull.log'),('v6 external working RAM','ram.log'),('v6 external working RAM and four ROMs','ramrom.log')]:
 s=Path(file).read_text().split('=== top ===')[-1]
 n,i,d=[int(re.search(r'(\d+)\s+\$_'+cell+'_',s)[1]) for cell in ['NAND','NOT','DFF_P']]
 print(name,n,i,d,n+i+9*d,sep=' | ')
