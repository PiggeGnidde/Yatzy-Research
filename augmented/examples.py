"""One extra turn on four synthetic cards. Ties share rank."""
from endgame import *
cards={
'A': (3,6,6,12,15,18,10,16,12,20,0,0,24,23,50),
'B': (4,6,9,12,15,18,10,18,12,16,0,20,24,18,0),
'C': (2,4,9,12,20,18,12,20,15,20,15,0,23,21,0),
'D': (3,6,9,12,15,18,12,18,9,0,15,20,22,17,50)}
def distribution(c):
    end=terminal(c,True)
    p1=reroll([a[0] for a in end])
    p2=reroll([a[0] for a in p1])
    prob=Counter({():1.})
    for policy in [p2,p1,end]:
        for h in children:
            if not prob[h]: continue
            for full in children[h]:
                prob[full]+=prob[h]/6
        new=Counter()
        for i,h in enumerate(hands):
            new[policy[i][1] if policy!=end else policy[i]]+=prob[h]
        prob=new
    assert abs(sum(prob.values())-1)<1e-10
    assert abs(sum(x*p for (x,a),p in prob.items())-value(c))<1e-8
    return prob
for name,c in cards.items():
    d=distribution(c)
    print(name,total(c),value(c),sum(p for (x,a),p in d.items() if x>total(c)))
    if name=='A':
        print('bonus',sum(p for (x,a),p in d.items() if x>=total(c)+53))
        print('max',max(d))
        print('12345 first roll',solve(c,True,(1,2,3,4,5),2))
        print('23456 first roll',solve(c,True,(2,3,4,5,6),2))
        print('12345 second roll',solve(c,True,(1,2,3,4,5),1))
print('If all four receive a turn')
from itertools import product
pmfs=[]
for c in cards.values():
    pmf=Counter()
    for (x,a),p in distribution(c).items():
        pmf[x]+=p
    pmfs.append(pmf)
ranks={name:Counter() for name in cards}
for xs in product(*pmfs):
    p=prod(d[x] for d,x in zip(pmfs,xs))
    for name,x in zip(cards,xs):
        ranks[name][1+sum(y>x for y in xs)]+=p
for name,r in ranks.items():
    print(name,dict(sorted(r.items())))
