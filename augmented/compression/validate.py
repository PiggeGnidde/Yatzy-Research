"""Independent integer comparison with full scorecards and explicit hold sets.
Run from the solver directory, with endgame.py one level above.
"""
from functools import cache
from fractions import Fraction
from itertools import combinations
from pathlib import Path
from random import Random
import sys
import subprocess
sys.path.insert(0,str(Path(__file__).resolve().parent.parent))
from endgame import hands, points, total
rows=list(zip(*map(points,hands)))
options=[sorted(set(r)) for r in rows]
holds=[sorted({h for n in range(6) for h in combinations(hand,n)}) for hand in hands]
groups=[sorted({h for hs in holds for h in hs if len(h)==n}) for n in range(6)]
children={h:tuple(tuple(sorted(h+(f,))) for f in range(1,7)) for g in groups[:5] for h in g}
def integrate(w):
    for r in range(3):
        t=dict(zip(hands,w))
        for g in groups[4::-1]:
            for h in g:
                t[h]=sum(t[c] for c in children[h])
        if r==2:
            return t[()]
        adj={h:v*6**len(h) for h,v in t.items()}
        w=[max(adj[h] for h in hs) for hs in holds]
@cache
def brute(card,recall):
    if not recall and -1 not in card:
        return total(card)
    w=[brute(card,False) if recall else 0]*252
    for j,x in enumerate(card):
        if x!=-1 and not recall:
            continue
        scores={q:brute(card[:j]+(q,)+card[j+1:],recall and x==-1)
                for q in options[j] if x==-1 or q>x}
        w=[max(v,scores.get(q,0)) for v,q in zip(w,rows[j])]
    return integrate(w)
def run():
    rng=Random(76)
    cards=[]
    for opened in [[]]*25+[[j] for j in range(15)]+[[0,5],[2,11],[10,14]]:
        cards.append(tuple(-1 if j in opened else rng.choice(q) for j,q in enumerate(options)))
    raw=''.join(' '.join(map(str,c))+'\n' for c in cards)
    out=subprocess.check_output([sys.argv[1]],input=raw,text=True).splitlines()
    assert len(out)==len(cards)
    for i,(card,line) in enumerate(zip(cards,out)):
        ref=Fraction(brute(card,True),6**(15*(1+card.count(-1))))
        got=Fraction(line.split()[-1])
        assert ref==got,(i,card,ref,got)
        brute.cache_clear()
    print(len(out),'exact fraction matches including every single-row ending')
if __name__=='__main__':
    run()
