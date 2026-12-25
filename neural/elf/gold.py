from pathlib import Path
import re
for addr,token in re.findall(r"(\d+):token=4'b([01]+);",Path('gold.sv').read_text()):
 k=int(token,2)
 print([0,-2,10,-5,86,50,18,30][k%8]*(-1 if k>=8 else 1))
