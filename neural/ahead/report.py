from pathlib import Path as P
import subprocess,csv
with open('area.csv','w') as f:
 w=csv.writer(f);w.writerow('id GE DFF NAND2 INV'.split())
 for s in subprocess.check_output(['python','area.py']).decode().splitlines():w.writerow(s.split())
with open('policies.csv','w') as f:
 w=csv.writer(f);w.writerow('run stages parameter model cutoff states EV_min EV_max dropped total'.split())
 for p in sorted(P('.').glob('*.ev')):
  for s in p.read_text().splitlines():w.writerow([p.stem]+s.split())
with open('timing.csv','w') as f:
 w=csv.writer(f);w.writerow(['open','stream','cache'])
 for m in range(1,16):
  # Cache worst case for m open rows is obtained by opening upper rows first
  w.writerow([m,16806*(30+31563*m)+30+31564*m+2013,16806*(30+m)+30+2*m+31563*(m+5*min(m,6))+2013])
with open('rounds.csv','w') as f:
 w=csv.writer(f);w.writerow(['round','low_loss','high_loss','EV_min_perfect_tail','EV_max_perfect_tail'])
 low=high=248.439989378
 for l in P('rounds.log').read_text().splitlines()[:15]:
  r,x,y=map(float,l.split());w.writerow([int(r),low-y,high-x,x,y]);low=x;high=y
with open('ceilings.csv','w') as f:
 w=csv.writer(f);w.writerow(['optional_rows','EV'])
 for p in sorted(P('.').glob('mask*.log')):
  if not p.stat().st_size:continue
  x,y,_,_,a,b=p.read_text().split()
  for m,t in [(int(x),a),(int(y),b)]:w.writerow([' '.join(str(i+1) for i in range(6) if m>>i&1),t])
