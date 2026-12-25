from math import comb
from pathlib import Path
import csv
v = [float(line.split()[1]) for line in Path('bank.out').read_text().splitlines()]
assert len(v)==64 and abs(v[0]-248.44)<1e-4
with open('bank.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['mask','faces','EV','gain'])
    for m in range(64):
        w.writerow([m,''.join(str(i+1) for i in range(6) if m>>i&1),v[m],round(v[m]-v[0],6)])
for i in range(6):
    b=1<<i
    gain=[v[m+b]-v[m] for m in range(64) if not m&b]
    assert min(gain)>0
    phi=sum((v[m+b]-v[m])/(6*comb(5,m.bit_count())) for m in range(64) if not m&b)
    print(i+1,*(round(x,4) for x in (gain[0],gain[-1],phi)))
for k in range(7):
    print(k,min((v[m],m) for m in range(64) if m.bit_count()==k),max((v[m],m) for m in range(64) if m.bit_count()==k))
