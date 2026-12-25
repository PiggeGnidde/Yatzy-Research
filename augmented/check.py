"""Cross-check the extra-turn recursion by enumeration of ordered rolls."""
from itertools import product, combinations
from functools import cache
from endgame import *
card = (3,6,6,12,15,18,10,16,12,20,0,0,24,23,50)
@cache
def direct(h,r):
    if not r:
        return max([total(card)]+[total(replace(card,j,v)) for j,v in enumerate(points(h))])
    return max(roll(k,r-1) for i in range(6) for k in set(combinations(h,i)))
@cache
def roll(k,r):
    return fsum(direct(tuple(sorted(k+o)),r) for o in product(range(1,7),repeat=5-len(k)))/6**(5-len(k))
v=roll((),2)
assert abs(v-value(card))<1e-8
print('Independent ordered enumeration, extra turn on example A',v)
