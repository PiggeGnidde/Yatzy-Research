from search import *
from glob import glob
d=read('random.txt')|read('seed.txt')
u=engine(2,14)
f=open('universal.txt','w')
def bounds():
 y=np.array(list(d.values()))
 lo=y.min(0);hi=y.max(0)
 for n in range(2,10):
  if os.path.exists(f'local{n}.txt'):
   t=[v[0] for v in read(f'local{n}.txt').values()]
   if t:lo[n-2]=min(lo[n-2],min(t));hi[n-2]=max(hi[n-2],max(t))
 lo[-5:]=[239.313643439,242.574433029,244.855145027,246.558507846,247.738685543]
 hi[-5:]=[246.934913231,247.766164775,248.198722936,248.391313767,248.439989378]
 return lo,hi
def value(x):
 w=(d[x]-lo)/(hi-lo)
 return max(w)+.06*w.mean()
S=set()
for v in ['jfmeo','jemfo','jfemo','emfo','dmeo','fmo','meo','eo','fo','mo']:
 for x in ['akgnolhbijcmdfe','gnakobljchdmief','klnghaibjcdmefo','akgnilhbojcmdfe']:
  S.add(''.join(i for i in x if i not in v)+v)
d.update(score(u,S-d.keys(),f))
for i in range(9):
 lo,hi=bounds()
 x=min(d,key=value)
 print(i,x,np.round((d[x]-lo)/(hi-lo),4),flush=True)
 S=neighbors(x,2)-d.keys()
 if not S:break
 d.update(score(u,S,f))
u.stdin.close()
