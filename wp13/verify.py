import csv,math
from collections import Counter
# Independent scalar renewal recursion for first success of fixed 300.
C=Counter()
for line in open("t300.dat"):
 t,l,s,n=map(int,line.split())
 if t>=4:C[l,s>=300]+=n
N=sum(C.values())
p=[0.]
for b in range(1,5001):
 p.append(sum(n*(1 if ok else p[b-l]) for (l,ok),n in C.items() if l<=b)/N)
row=next(r for r in csv.DictReader(open("probability.csv")) if r['rule']=='300' and r['threshold']=='300')
for b in (100,250,500,1000,5000):
 assert abs(p[b]-float(row[str(b)]))<1e-6
print("300 OK")
# Exact mean of maximum for iid complete games, bounding Bellman using 15 to 45 rolls per game.
S=Counter()
for line in open('mean.dat'):
 t,l,s,n=map(int,line.split())
 if t>=4:S[s]+=n
N=sum(S.values())
def expected(n):
 return sum(1-(sum(v for k,v in S.items() if k<=i)/N)**n for i in range(374))
for row in csv.DictReader(open('comparison.csv')):
 b=int(row['casts'])
 print(b,expected(b//45),row['Bellman'],expected(b//15))
 assert expected(b//45)-0.0000051<=float(row['Bellman'])<=expected(b//15)
 assert float(row['dynamic'])<float(row['upper'])
print("Bellman OK")
