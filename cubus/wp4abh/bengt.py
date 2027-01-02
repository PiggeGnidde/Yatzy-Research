"""WP4a,b,c,h. Run with Python 3 and NumPy. Units: one correct future prediction."""
import numpy as np, itertools, csv
from pathlib import Path
out=Path(__file__).resolve().parent
# Each life has one offered observation of a parity law on three binary inputs.
# An independent fair hidden coefficient vector includes the zero vector.
def parity(x,t):return (x&t).bit_count()%2
def value(query_law):
 # One known row x=1. Candidate x=2. Query never disclosed in advance.
 p=np.zeros(8)
 if query_law=='uniform':p[1:]=1/7
 if query_law=='near':p[2]=1
 if query_law=='far':p[4:]=1/4
 def accuracy(rows):
  acc=0
  for q in range(1,8):
   groups={}
   for t in range(8):
    b=tuple(parity(x,t) for x in rows)
    groups.setdefault(b,[0,0])[parity(q,t)]+=1
   acc+=p[q]*sum(max(v) for v in groups.values())/8
  return acc
 return accuracy([1,2])-accuracy([1])
V={x:value(x) for x in ('uniform','near','far')}
assert np.allclose(list(V.values()),[1/7,.5,0])
# Menu of prices, each equally likely. The policy has independent bids
# for a repeat, a fresh learnable row, and fresh white noise.
price=np.arange(.005,.305,.01)
# states: ordinary, irrelevant maths, last with a pupil, last with no audience
states=['self','math','heir','alone']
def population(law,shares,arch,tax):
 # Three bids and three optional binary vetoes. Fit external reward only.
 probs=np.asarray(shares)
 assert abs(sum(probs)-1)<1e-10
 d=np.array([V[law],0,V[law]/2,0])
 # A generalist cannot condition the bid on the payoff state. A gated type
 # sees three flags (math, heir, alone); a veto is charged at every offer.
 bids=np.arange(31)
 gain=bids # bid measured in cents
 payments=np.r_[0,np.cumsum(price)]/len(price)
 profits=(d[:,None]*gain/len(price)-payments[None,:])/3
 # enumerate all possible flag configurations once
 flags=np.array(list(itertools.product([0,1],repeat=3)))
 keep=np.column_stack([np.ones(8),1-flags])
 def score(g):
  a,b,c=g[:,:3].T
  k=g[:,3:]@np.array([4,2,1])
  return ((profits[:,b].T-(payments[a]+payments[c])[:,None]/3)*keep[k]*probs).sum(axis=1)-tax*g[:,3:].sum(1)
 # Independent finite search check. Non-informative bids can always be set to zero.
 grid=np.zeros((8 if arch else 1,31,6),int)
 grid[:,:,1]=bids
 grid[:,:,3:]=flags[:len(grid),None,:]
 grid=grid.reshape(-1,6)
 vals=score(grid)
 opt=grid[np.argmax(vals)]
 return score,opt,vals.max()
def evolution(score,arch,seed):
 rng=np.random.default_rng(seed)
 pop=np.zeros((40,6),int)
 # Reproductive selection on expected payoff, no bonus for knowledge.
 for gen in range(120):
  elite=pop[np.argsort(-score(pop),kind='stable')[:8]]
  pop=elite[rng.integers(8,size=len(pop))].copy()
  i=np.arange(len(pop))
  j=rng.integers(6 if arch else 3,size=len(pop))
  pop[i,j]=np.where(j<3,np.clip(pop[i,j]+rng.choice([-3,-1,1,3],len(pop)),0,30),1-pop[i,j])
  pop[0]=elite[0]
 return pop[score(pop).argmax()]
def rates(g):
 return np.r_[1,1-g[3:]]*g[1]/30
main=[.80,.1,.05,.05]
rows=[]
def test(name,law='uniform',shares=main,gate=True,tax=0.):
 score,opt,maximum=population(law,shares,gate,tax)
 genes=np.array([evolution(score,gate,500+s) for s in range(24)])
 v=score(genes)
 assert v.max()<=maximum+1e-9
 for i,g in enumerate(genes):rows.append([name,500+i,law,*shares,gate,tax,*g,*rates(g),v[i],maximum])
 print(name,'best',opt.tolist(),'net',round(maximum,7),'optimal',np.isclose(v,maximum,atol=1e-10,rtol=0).sum(),'of 24','mean rates',np.round(np.mean([rates(g) for g in genes],axis=0),5))
print('gross benefits',V)
for law in V:test(law,law)
test('shared',gate=False)
test('costly',tax=.001)
test('day_unseen',shares=[.85,.1,.05,0])
test('no_heirs',shares=[.85,.10,0,.05])
test('ordinary_only',shares=[1,0,0,0])
with open(out/'evolution.csv','w') as f:
 w=csv.writer(f,lineterminator='\n')
 w.writerow(['world','seed','law',*['freq_'+s for s in states],'gates_allowed','gate_tax','repeat_bid','novel_bid','white_bid','math_veto','heir_veto','alone_veto',*['buy_fresh_'+s for s in states],'net','optimal_net'])
 w.writerows(rows)
with open(out/'frontier.csv','w') as f:
 w=csv.writer(f,lineterminator='\n')
 w.writerow(['last_alone_frequency','cost_per_gate','opt_bid','math_veto','heir_veto','alone_veto','last_day_buy','net'])
 for q in [0,.001,.005,.01,.02,.05,.1,.2]:
  for tax in [0,.00001,.00005,.0001,.0002,.0005,.001,.002,.005]:
   _,seq,v=population('uniform',[.85-q,.1,.05,q],True,tax)
   w.writerow([q,tax,seq[1],*seq[3:],rates(seq)[-1],v])
