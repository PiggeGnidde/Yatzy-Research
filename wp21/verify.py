"""Cross-check via explicit enumeration of holds and multinomial outcomes."""
from exact import *
from math import factorial
from itertools import product
from collections import Counter
@cache
def reroll(h):
 opts=[]
 for k in sorted(set(tuple(x for x,b in zip(h,m) if b) for m in product([0,1],repeat=5))):
  n=5-len(k)
  outcomes=[]
  for t in combinations_with_replacement(range(1,7),n):
   w=factorial(n)*6**len(k)
   for c in Counter(t).values():w//=factorial(c)
   outcomes.append((idx[tuple(sorted(t+k))]-210,w))
  assert sum(w for j,w in outcomes)==6**5
  opts.append((k,outcomes))
 return opts
def check(scores, maximize=True):
 for r in range(2):
  nxt=[]
  for h in H[210:]:
   q=[sum(scores[i]*w for i,w in opts) for k,opts in reroll(h)]
   nxt.append((max if maximize else min)(q))
  scores=nxt
 return sum(scores[i]*w for i,w in reroll(H[210])[0][1])
p,v,L,R,w=pool(0,2)
assert (L[0]>L[1] and R[0]<R[1] and 0<p<1 and 0<w<1)
assert p.denominator>D
for row,data in enumerate((pair,house)):
 for s in set(trips):
  assert last(row,s-2)==check([1+(a>s-2)-(a<s-2) for a in data])
for t in (Q(0),Q(1),p,Q(1,2),Q(5,12)):
 scores=[t.numerator*last(0,s-2)+(t.denominator-t.numerator)*last(1,s-2) for s in trips]
 assert Q(check(scores,False),2*D*D*t.denominator)==line(response(0,2,t,1),t)
assert set(pair)&set(house)=={0,8,12}
assert set(trips)&set(yat)=={0}
tr=[]
for side in [-1,1]:
 trace=[]
 turn(*[[-last(i,s-2) for s in trips] for i in [0,1]],p,side,trace)
 tr.append(trace)
diff=[(r,H[j+210],H[x],H[y]) for r in range(2) for j,(x,y) in enumerate(zip(tr[0][r],tr[1][r])) if x!=y]
assert diff==[(1,(1,1,1,5,6),(1,1,1,5,6),(5,6))]
assert start(False)[0]>start(True)[0]
print('OK',diff)
