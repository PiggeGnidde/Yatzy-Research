from pathlib import Path as P
import csv,subprocess
def records(names):
 d={}
 for n in names.split():
  for l in P(n).read_text().splitlines():
   key,*v=l.split();d[key]=v
 return d
sim=records('screen cal.screen wide.screen adjust.screen both.screen')
dp=records('duo.ev cal.ev other.ev counts.ev both.ev winner.ev')
area={a[0]:a[1:] for l in subprocess.check_output(['python','area.py']).decode().splitlines() if (a:=l.split())}
with open('results.csv','w') as f:
 w=csv.writer(f);w.writerow('id GE DFF NAND2 INV games estimate SE loss1 loss2 loss3 raw lower upper rtl'.split())
 for k,v in sorted(sim.items()):
  for key in [k,'t'+k]:
   if key not in area:continue
   p=P('d'+key+'/test.log')
   w.writerow([key,*area[key],*v,*(dp[k][2:4] if k in dp else ['','']),p.read_text().strip() if p.exists() else ''])
with open('diagnosis.csv','w') as f:
 w=csv.writer(f);w.writerow('id games estimate SE after1 after2 after3 keep write switch'.split()+['round'+str(i) for i in range(1,16)])
 for k,v in records('diag diagq diagj diagc').items():w.writerow([k]+v)
