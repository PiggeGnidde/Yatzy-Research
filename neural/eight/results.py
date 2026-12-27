from pathlib import Path
import csv
ge={x[0]:x[1:] for l in Path('area.txt').read_text().splitlines() if (x:=l.split())}
ge['replay']=[22444,302,13920,5806]
with open('results.csv','w') as f:
 out=csv.writer(f)
 out.writerow(['model','GE','DFF','NAND','NOT','EV_min','EV_max','loss_min','loss_max','mean_game_s','longest_observed_clocks'])
 for file in sorted(Path('.').glob('*.dp')):
  t=file.read_text().split()
  if not t:continue
  l,r=map(float,t[6:8])
  out.writerow([file.stem,*ge.get(file.stem,['']*4),l,r,round(248.439989378-r,10),round(248.439989378-l,10),t[16],t[18]])
