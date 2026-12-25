"""Full-history Recall Bellman solver for small endgames. Python 3.10+.
All EVs include past scores. None is open, 0 is a struck row.
Use solve(card, recall, dice, left) to get (EV, decision) at a known roll.
left is the number of rerolls remaining, 0, 1 or 2.
Use value(card, recall) before the first roll. No policy approximation.
"""
from functools import cache
from itertools import combinations_with_replacement as cwr
from math import factorial, prod, fsum
from collections import Counter

names = 'Ones Twos Threes Fours Fives Sixes Pair TwoPairs ThreeKind FourKind Small Large House Chance Yatzy'.split()
hands = list(cwr(range(1,7),5))
def points(hand):
    counts = Counter(hand)
    def group(n):
        return sorted((i for i in counts if counts[i]>=n),reverse=True)
    p = group(2)
    return tuple(i*counts[i] for i in range(1,7))+(
        2*max(p,default=0),2*sum(p) if len(p)==2 else 0,
        3*max(group(3),default=0),4*max(group(4),default=0),
        15 if hand==(1,2,3,4,5) else 0,20 if hand==(2,3,4,5,6) else 0,
        sum(hand) if sorted(counts.values())==[2,3] else 0,
        sum(hand),50 if len(counts)==1 else 0)
score = [points(h) for h in hands]
idx = {h:i for i,h in enumerate(hands)}
parents = {h:set(h[:j]+h[j+1:] for j in range(len(h)))
           for k in range(1,6) for h in cwr(range(1,7),k)}
order = list(parents)
children = {h:[tuple(sorted(h+(j,))) for j in range(1,7)] for h in [()]+order if len(h)<5}
def total(card):
    return sum(card)+50*(sum(card[:6])>=63)
def replace(card,j,x):
    return card[:j]+(x,)+card[j+1:]
def terminal(card,recall):
    # For each closed row only a strict improvement can help. A failed
    # replacement may be discarded, since the special turn is optional.
    base = value(card,False) if recall else float('-inf')
    best = [(base,'skip recall turn') for h in hands]
    for j,old in enumerate(card):
        if old is not None and not recall:
            continue
        options = {}
        for i,s in enumerate(score):
            q=s[j]
            if old is not None and q<=old:
                continue
            if q not in options:
                options[q] = value(replace(card,j,q),old is None and recall)
            if options[q]>best[i][0]:
                best[i]=(options[q],('fill ' if old is None else 'recall ')+names[j]+' '+str(q))
    return best
def expect(v):
    x=dict(zip(hands,v))
    for h in reversed(children):
        x[h]=fsum(x[c] for c in children[h])/6
    return x
def reroll(v):
    x=expect(v)
    y={(): (x[()],())}
    for h in order:
        y[h]=max((x[h],h),max(y[p] for p in parents[h]))
    return [y[h] for h in hands]
@cache
def value(card,recall=True):
    if not recall and None not in card:
        return total(card)
    v=terminal(card,recall)
    for _ in range(2):
        v=reroll([a[0] for a in v])
    return expect([a[0] for a in v])[()]
def solve(card,recall,dice,left):
    v=terminal(card,recall)
    for _ in range(left):
        v=reroll([a[0] for a in v])
    return v[idx[tuple(sorted(dice))]]
if __name__=='__main__':
    perfect=(5,10,15,20,25,30,12,22,18,24,15,20,28,30,50)
    assert total(perfect)==374
    assert value(perfect)==374
    for j in (10,11,14):
        opened=replace(perfect,j,None)
        erased=replace(perfect,j,0)
        assert abs(value(opened,False)-value(erased,True))<1e-8
        print(names[j],value(erased,True)-total(erased))
    example=(3,6,6,12,15,18,10,16,12,20,0,0,24,23,50)
    assert total(example)==215
    print('Example A, extra turn',value(example)-total(example))
    print('Example A, small straight on final roll',solve(example,True,(1,2,3,4,5),0))
    print('Example A, three threes on final roll',solve(example,True,(3,3,3,1,1),0))
