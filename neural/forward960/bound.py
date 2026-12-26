from math import comb,factorial,prod
from itertools import product
from collections import Counter
# Check the run-length multiplicity for all 31 outer masks and every ordered draw.
mult=0
for mask in range(31):
 d=5-mask.bit_count()
 counts=Counter(tuple(sorted(x)) for x in product(range(1,7),repeat=d))
 assert len(counts)==comb(d+5,d)
 for x,w in counts.items():
  assert w==factorial(d)//prod(factorial(n) for n in Counter(x).values())
 mult+=sum(counts.values())
assert mult==7**5-1
# One pass scoring 31 keep masks, then 15 writable rows. A closed row is cheaper.
keep=31*(31616-371*18)
write=6*(31616-371*37)+9*(31616-371*42)
base=keep+write+4
# six possible widths, one commit cycle per preflight, one final scan
front=base+6*(keep+1)+keep
uniq=sum(comb(5,d)*comb(d+5,d) for d in range(1,6))
assert uniq==1682 and uniq<2048 and 7776*2047<2**24
# Two cycles per ordered outcome in aggregate. One checks order, the other
# counts the multiplicity additions. Allow full division for every outer mask.
extra=2*mult+31*(2+5*24)
for k,leaves in [(2,960),(1,uniq),(0,0)]:
 inner=write-15+(keep-31 if k==2 else 0)
 limit=front+extra+leaves*inner if k else write
 assert limit<10**9
 print('rolls_left',k,'leaf_cost',inner,'max_leaves',leaves,'bound',limit)
for q in (36,216):
 for k in (1,2):
  leaves=966 if q==36 else (960 if k==2 else 3840)
  limit=(base+keep if q==36 else front)+31*(2+3*24)+leaves*(1+write-15+(keep-31 if k==2 else 0))
  assert limit<10**9
  print('sample',q,'rolls_left',k,'bound',limit)
print('scan',keep,'write',write,'front',front,'extra',extra)
