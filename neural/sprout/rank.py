from pathlib import Path
import csv,subprocess
scores={}
for f in ['select','selectG','selectP','selectF','selectR','selectC']:
 for row in Path(f).read_text().splitlines():
  name,n,ev,se,*parts=row.split()
  scores[name]=[ev,se]+parts[:3]
dp={}
for f in ['front.ev','winner.ev','repeat.ev','control.ev','tight.ev']:
 for row in Path(f).read_text().splitlines():
  a=row.split();dp[a[0]]=a[3:5]
items=[]
for row in subprocess.check_output(['python','area.py']).decode().splitlines():
 name,area,d,n,i=row.split()
 ev=float(scores[name][0])
 fit=ev-.00025*int(area) if int(area)<10000 else -1e9
 t=Path('d'+name+'/test.log')
 items.append([name,int(area),d,n,i,*scores[name],round(fit,6),*dp.get(name,['','']),t.read_text().strip() if t.exists() else ''])
assert len(items)==len(scores)
with open('results.csv','w') as f:
 w=csv.writer(f);w.writerow('id GE DFF NAND2 INV MC_EV SE loss_roll1 loss_roll2 loss_roll3 fitness DP_low DP_high RTL'.split())
 w.writerows(sorted(items,key=lambda t:t[1]))
print('winner',max(items,key=lambda t:t[10]))
