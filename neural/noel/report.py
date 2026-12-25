from pathlib import Path as P
import re,csv,json
data=[]
def add(group,key,title,ev,lo,hi,cycles,ge=None,method="DP"):
 if ge==None:
  s=P(f'{group}/d{key}/summary').read_text()
  assert 'Networks are equivalent' in s
  ge=sum(int(val)*(9 if gate=='DFF_P' else 1) for val,gate in re.findall(r'(\d+)\s+\$_(DFF_P|NAND|NOT)_',s))
 data.append([group.upper(),key,title,ge,round(ev,7),round(248.439989378-ev,7),cycles,method,lo,hi])
for p in P('a').glob('*.ev'):
 for row in p.read_text().splitlines():
  key,_,_,l,h,*_=row.split();l,h=float(l),float(h)
  add('a',key,'Direkt '+key,(l+h)/2,l,h,10)
for tag in ['2200','4200']:
 lines=P('b/results'+tag).read_text().splitlines()
 if tag=='4200':
  lines+=P('b/odd.log').read_text().splitlines()
  lines+=P('b/adaptive.log').read_text().splitlines()
 for i in range(0,len(lines),2):
  _,t,n,x,se,*_=lines[i].split();adaptive=tag=='4200' and i==len(lines)-2
  if tag=='4200' and t=='5' and not adaptive:_,t,n,x,se,*_=P('b/fixed.log').read_text().splitlines()[0].split()
  x,se=float(x),float(se)
  add('b',tag+'839x'+t+('e' if adaptive else ''),('Stoppregel' if adaptive else 'Omtag '+tag)+' × '+t,x,x-1.96*se,x+1.96*se,6*int(t)+4,method='MC '+n)
for t in [4,10,24]:
 _,_,n,x,se,*_=P('c/res'+str(t)).read_text().split();x,se=float(x),float(se)
 add('c','net'+str(t),'Fri LUT3 × '+str(t),x,x-1.96*se,x+1.96*se,t,method='MC '+n)
for key,title,ge,lo,hi,cycles in [('773','Förra rekordet',9246,241.3314650947,241.3315005286,10),('run0','Neuralt nät',19081,247.4441199492,247.4441730056,None),('small','Hybrid 6',19713,247.4830707691,247.4831248709,None),('run8','Hybrid 8',19868,247.4855058812,247.4855595744,None)]:
 add('ref',key,title,(lo+hi)/2,lo,hi,cycles,ge)
data.sort(key=lambda d:d[3])
with open('pareto.csv','w') as f:
 w=csv.writer(f);w.writerow('group id label NAND2 mean loss max_cycles method lower upper'.split());w.writerows(data)
if P('plot.in').exists():P('/mnt/data/Yatzy-Julfront.html').write_text(P('plot.in').read_text().replace('DATA_JSON',json.dumps(data)))
