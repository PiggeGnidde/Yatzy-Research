# Proxy GE from Yosys stat (NAND, NOT, positive-edge DFF)
from math import sqrt
counts=[(8532,3570,246),(10877,4813,682),(20048,7681,910)]
ge=[n+i+9*d for n,i,d in counts]
print('dbit, ice5, ice5+End4 (ROM flattened)',ge)
for node,cell in [('SKY130 HD',3.7536),('28',1/3.9),('N7',.057*.240*4),('N5',.051*.210*3),('N3',.03213/1.6),('N2',.03213/1.6/1.15)]:
 print(node,*(f'{g*cell/.65:.1f} um2 ({sqrt(g*cell/.65):.1f} um side)' for g in ge))
