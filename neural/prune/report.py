from pathlib import Path
import csv,sys
v={'12-12-12:g64-16pfr':(245.8549246322,245.8558146048)}
for f in Path('.').glob('*.ev'):
 for l in f.read_text().splitlines():
  r=l.split();v[r[3]]=tuple(map(float,r[6:8]))
ge={x[0]:int(x[1]) for x in map(str.split,open('area.txt'))}
rows=[]
for file in ['variants','leanlist','tightlist']:
 for name,spec in map(str.split,open(file)):
  n=52 if spec.endswith(':gn') else 53
  rules=sum(map(int,spec.split(':')[0].split('-')))
  lo,hi=v[spec]
  rows.append((name,spec,ge[name],46*((85*n+4)*7+3+rules),lo,hi))
out=csv.writer(sys.stdout)
out.writerow(['id','model','NAND2eq','cycles','ev_low','ev_high','loss_low','loss_high','possible_area_EV_front'])
for r in sorted(rows,key=lambda a:a[2]):
 out.writerow([*r,round(248.439989378-r[5],8),round(248.439989378-r[4],8),int(not any(t[2]<r[2] and (t[4]>=r[5] or t[1]==r[1]) for t in rows))])
