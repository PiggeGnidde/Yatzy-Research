import csv,math,collections
import numpy as np
Y=collections.Counter()
P=collections.Counter()
for row in csv.DictReader(open('starts.csv')):
 Y[int(row['Year'])]+=int(row['Starts']);P[row['Player']]+=int(row['Starts'])
assert sum(Y.values())==1630 and len(P)==20
print(Y,P)
T={int(a):float(b) for a,b in map(str.split,open('tail'))}
p=T[340];q=T[341];r=p-q
print('wait',1/p,1/q,1/r,'conditional',(r/p)**2,'nopt',-2/math.log(1-p))
with open('scenarios.csv','w') as f:
 out=csv.writer(f)
 out.writerow(['games','at_least_two_340plus','none_above340','max340','exact_double340','exact_double_max_ge329','max_below329','median_max'])
 for n in [1630,3260,4000,4890,5000,6000,6265,6520,8000,8150,9780,10000,13040]:
  def pair(t,u):return n*(n-1)/2*(t-u)**2*(1-t)**(n-2)
  out.writerow([n,1-(1-p)**n-n*p*(1-p)**(n-1),(1-q)**n,(1-q)**n-(1-p)**n,pair(p,q),sum(pair(T[i],T.get(i+1,0)) for i in T),(1-T[329])**n,max(i for i in T if (1-T[i])**n<=.5)])
rng=np.random.default_rng(20261223)
# Simulate top three ordered scores directly using independent ratios of uniform order statistics.
n=5000
scores=[]
u=1
for j in range(3):
 u=u*rng.random(1000000)**(1/(n-j))
 scores.append(328+np.searchsorted([1-T[i] for i in range(329,375)],u))
a,b,c=scores
print('MC double 340, double any >=329, at least two 340+, median max',np.mean((a==340)&(b==340)&(c<340)),np.mean((a==b)&(b>c)&(a>=329)),np.mean(b>=340),np.median(a))
