"""Cross-check checkpoint, ablation and control outputs."""
import csv
from statistics import mean

def rows(path):
    with open(path+'.csv') as f:
        return [{k:float(v) for k,v in row.items()} for row in csv.DictReader(f)]

D = rows('diagnostic')
G = rows('guard')
assert len(D)==40 and len(G)==18
for i in range(4):
    R=rows('profile'+str(i))
    assert len(R)==15
    a={(r['games'],r['arm']):r for r in R}
    for t in (10,100,1000,10000,100000):
        p,q,r=[a[t,j] for j in range(3)]
        assert p['extra']==0 and q['extra']>=r['extra']
        assert all(x['profile']==i and 0<=x['perfect']<=1 and x['loss']>=0
                   and abs(x['loss']-p['loss']-x['delta_vs_plain'])<0.0002 for x in (p,q,r))
    for j in (0,1):
        m={x['variant']:x for x in D if x['profile']==i and x['arm']==j}
        assert len(m)==5 and abs(m[0]['mean']-a[1000,j]['loss'])<0.0001
    print(i, 'final losses', [a[100000,j]['loss'] for j in range(3)],
          'extra reviews', [a[100000,j]['extra'] for j in (1,2)])
for j in range(3):
    R=[r for r in G if r['variant']==j]
    assert len(set(r['seed'] for r in R))==6
    print('guard', j, 'mean loss', mean(r['mean'] for r in R),
          'paired change',mean(r['change'] for r in R))
