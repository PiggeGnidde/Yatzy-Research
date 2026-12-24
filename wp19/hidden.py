from itertools import combinations_with_replacement as comb,product
from functools import lru_cache
import math
H=list(comb(range(1,7),5))
def holds(h):return sorted({tuple(x for x,k in zip(h,m) if k) for m in product([0,1],repeat=5)})
S={h:holds(h) for h in H}
@lru_cache(None)
def prob(k):
 return [(h,math.factorial(k)/6**k/math.prod(math.factorial(h.count(x)) for x in set(h))) for h in comb(range(1,7),k)]
def roll(v,s):
 return sum(p*v[tuple(sorted(s+h))] for h,p in prob(5-len(s)))
def B(row,x):
 v={h:0.5+0.5*((x>row(h))-(x<row(h))) for h in H}
 for _ in range(2):
  r={s:roll(v,s) for s in set().union(*S.values())}
  v={h:min(r[s] for s in S[h]) for h in H}
 return roll(v,())
h=(3,3,4,5,6)
for what,row in [('straight',lambda h:20*int(h==(2,3,4,5,6))),('chance',sum)]:
 v={x:B(row,x) for x in range(5,31)}
 q={s:sum(p*v[sum(s)+sum(y)] for y,p in prob(5-len(s))) for s in S[h]}
 print(what,v[20],v[21],max(q.values()),[s for s in q if q[s]>=max(q.values())-1e-10],q[(4,5,6)])
 if what=='straight':a=q
 else:b=q
for p in [0,.25,.5,.75,1]:
 c={s:p*a[s]+(1-p)*b[s] for s in a}
 print(p,max(c,key=c.get),max(c.values()),p*max(a.values())+(1-p)*max(b.values()))
for i in range(750,1001):
 p=i/1000
 z=max(a,key=lambda s:p*a[s]+(1-p)*b[s])
 if i==750 or z!=prev:print(p,z)
 prev=z
