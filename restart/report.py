import csv
for g in [300,320,340]:
 (x,y),(a,z)=[list(map(float,l.split()[2:4])) for l in open('slopes') if l.startswith(str(g))]
 p=(z-y)/(a-x);r=x-y/p
 def val(fn,c):
  return next(float(l.split()[4]) for l in open(fn) if l.startswith(f'root {g} ') and int(l.split()[3])==c)-c
 b=val('nodrop',0)
 print(g,'forced',b,'free',r,'saving',1-r/b,'attempts approx',1/p,'rolls/attempt approx',p*r,'cost2',val('drop',2))
 for c in [0,2]:
  data=list(csv.DictReader(open(f'open{g}_{c}.csv')))
  assert len(data)==756
  print(g,c,[sum(float(i['afterRollProbability']) for i in data if int(i['roll'])==k and i['decision']=='restart') for k in [1,2,3]])
  if c==0:
   for row in data[:252]:
    s=row['dice']
    go=max(s.count(i) for i in s)>=3 or s.count('6')>=2 or (g<340 and s.count('5')>=2) or all(i in s for i in '2345')
    assert go==(row['decision']!='restart')
