from pathlib import Path
import csv
with open('results.csv','w') as f:
 w=csv.writer(f)
 w.writerow(['model','cutoff','ev_min','ev_max','loss_min','loss_max'])
 for p in sorted(Path('.').glob('*.dp')):
  if p.stem=='strict':continue
  t=p.read_text().split()
  if not t:continue
  l,r=map(float,t[6:8])
  w.writerow([p.stem,t[4],l,r,round(248.439989378-r,10),round(248.439989378-l,10)])
