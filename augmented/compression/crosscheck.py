"""Cross-check dense score coalescing on deterministic synthetic cases."""
from pathlib import Path
import sys
import subprocess
from fractions import Fraction
from random import Random
sys.path.insert(0,str(Path(__file__).resolve().parent.parent))
from endgame import score
rng=Random(2381)
rows=[sorted(set(col)) for col in zip(*score)]
tests=[]
for j in range(15):
    card=[rng.choice(q) for q in rows]
    if j%2==0:
        card[:6]=[5,10,15,20,25,30]
    card[13]=5
    card[j]=-1
    card[(j+3)%15]=-1
    tests.append(' '.join(map(str,card))+'\n')
def run(prog,case):
    return Fraction(subprocess.check_output([prog],input=case,text=True).split()[-1])
for c in tests:
    assert run('./exact',c)==run('./dense',c),c
for a,b in [('wide.out','wide.dense'),('special.out','special.dense')]:
    assert Path(a).read_text().split()[-1]==Path(b).read_text().split()[-1]
print('15 additional exact comparisons and 2 matching large fractions')
