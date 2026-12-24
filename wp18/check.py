from search import *
from itertools import permutations
import csv
D=read('random.txt')|read('seed.txt')|read('universal.txt')
print(len(D))
q={x[9:]:v[7] for x,v in D.items()}
c=0
for line,t in zip(open('all6.txt'),permutations(a,6),strict=False):
 x,v=line.split()
 assert x[9:]==''.join(t[::-1])
 if x[9:] in q:assert q.pop(x[9:])==float(v)
 c+=1
assert not q and c==3603600
for x,n,v,*_ in csv.reader(open('parts.csv')):
 if x in D:assert abs(float(v)-D[x][int(n)-2])<1e-7
print('OK')
