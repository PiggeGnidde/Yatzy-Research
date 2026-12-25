from pathlib import Path
import csv,sys
values={}
for f in Path('.').glob('*.ev'):
 for line in f.read_text().splitlines():
  r=line.split()
  values[r[3]]=list(map(float,r[6:8]))
ge={s[0]:int(s[1]) for s in map(str.split,open('area.txt'))}
out=csv.writer(sys.stdout)
out.writerow(['id','rules','NAND2eq','cycles','ev_low','ev_high','loss_low','loss_high','pareto_area_EV'])
rows=[('swift_direct','0-0-0',9331,1452036,245.3191783247,245.3199143983)]
for i,s in map(str.split,open('variants')):
 rows.append((i,s,ge[i],46*(31566+sum(map(int,s.split('-')))),*values[s]))
for row in sorted(rows,key=lambda a:a[2]):
 out.writerow([*row,round(248.439989378-row[5],7),round(248.439989378-row[4],7),int(not any(t[2]<=row[2] and t[4]>row[5] for t in rows))])
