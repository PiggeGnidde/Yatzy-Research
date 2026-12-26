from pathlib import Path
import sys
a={p[0]:int(p[1]) for p in (l.split() for l in Path('area.txt').read_text().splitlines())}
s={}
for fn in ['screen','loops','wide.ev']+sys.argv[1:]:
 for line in Path(fn).read_text().splitlines():
  p=line.split();n=p[0]
  if n in a and a[n]<10000:s[n]=float(p[2])+.002*a[n]
winner=min(s,key=s.get)
print(winner,s[winner],a[winner])
if len(sys.argv)==1:
 h,t,f,k=map(int,Path(winner+'.net').read_text().splitlines()[0].split())
 for j,(dt,df,dk) in enumerate([(0,2,0),(0,0,1),(-1,0,0),(0,-2,7),(1,0,0)]):
  print('child'+str(j),h,max(2,t+dt),min(h,max(1,f+df)),k+dk)
