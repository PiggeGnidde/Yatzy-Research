from search import *
from bound import tails
import csv,json
rows='Ettor,Tvåor,Treor,Fyror,Femmor,Sexor,Par,Två par,Tretal,Fyrtal,Liten stege,Stor stege,Kåk,Chans,Yatzy'.split(',')
names=lambda x:' → '.join(rows[ord(c)-97] for c in x)
T=tails()
def complete(x):return ''.join(c for c in a if c not in x)+x
d=read('random.txt')|read('seed.txt')|read('universal.txt')
if os.path.exists('extra.txt'):d.update(read('extra.txt'))
assert all(np.all(np.diff(v)>0) for v in d.values())
def nine():
 z=np.empty(3603600)
 mn=300;mx=0
 for i,line in enumerate(open('all6.txt')):
  if line.strip()=='end':break
  x,y=line.split();y=float(y);z[i]=y
  if y<mn:mn=y;l=x
  if y>mx:mx=y;h=x
 assert i==3603600
 return z,l,h
res=[]
for n in range(1,16):
 if n in [1,15]:
  v=122.5585273964 if n==1 else 248.4399893779
  res.append([n,v,v,v,v,v,v,v,0,a,a,1,0,0]);continue
 s=d[a][n-2]
 if n<9:
  q={x:y[n-2] for x,y in d.items()}
  for f in [f'local{n}.txt',f'refine{n}.txt']:
   if os.path.exists(f):q.update({x:y[0] for x,y in read(f).items()})
  l=min(q,key=q.get);h=max(q,key=q.get);mn=q[l];mx=q[h]
  z=np.array([v[n-2] for v in read('random.txt').values()])
  size=len({x[n:] for x in q})
 elif n==9:
  z,l,h=nine();mn=z.min();mx=z.max();size=len(z)
 else:
  q=T[n-10];z=np.array(list(q.values()));l=complete(min(q,key=q.get));h=complete(max(q,key=q.get));mn=z.min();mx=z.max();size=len(z)
  assert all(q[x[n:]]==v[n-2] for x,v in d.items())
 assert min(z)>=mn and max(z)<=mx
 res.append([n,mn,np.quantile(z,.05),z.mean(),np.quantile(z,.95),mx,s,0,mx-mn,l,h,size,(z<s-1e-8).mean()*100,z.std()])
lo=np.array([r[1] for r in res[1:-1]])
hi=np.array([r[5] for r in res[1:-1]])
def loss(x):return (np.array(d[x])-lo)/(hi-lo)
u=min(d,key=lambda x:(loss(x).max(),loss(x).mean()))
for j,v in enumerate(d[u]):res[j+1][7]=v
print('universal',u,names(u),1-loss(u).max(),1-loss(u).mean(),np.mean(d[a])-np.mean(d[u]))
print('percentile',[(n+2,sum(v[n]<d[u][n]-1e-8 for v in read('random.txt').values())) for n in range(13)])
print('abs',min((max(v-lo),x) for x,v in d.items()))
for r in res:print(*[round(float(x),3) if type(x)!=str else x for x in r])
with open('WP18.csv','w') as f:
 w=csv.writer(f);w.writerow('N,Min,P05,Medel,P95,Max,Standard,Universal,Spann,Minordning,Maxordning,Antal_distinkta,Andel_under_standard_procent,SD,Universalordning'.split(','))
 for r in res:w.writerow(r[:9]+[names(r[9]),names(r[10])]+r[11:]+[names(u)])
open('Yatzy-WP18.html','w').write(open('view.tpl').read().replace('DATA',json.dumps([res,rows,u],ensure_ascii=False)))
