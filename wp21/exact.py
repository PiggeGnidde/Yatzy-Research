"""Finite two-player Nordic Yatzy. Python 3, integer dynamic programming."""
from itertools import combinations_with_replacement
from functools import cache
from fractions import Fraction as Q
D=6**15
H=[h for k in range(6) for h in combinations_with_replacement(range(1,7),k)]
idx={h:i for i,h in enumerate(H)}
child=[[idx[tuple(sorted(h+(j,)))] for j in range(1,7)] for h in H[:210]]
def score(h,n):
 return n*max([i for i in set(h) if h.count(i)>=n] or [0])
pair=[score(h,2) for h in H[210:]]
house=[sum(h) if sorted(h.count(i) for i in set(h))==[2,3] else 0 for h in H[210:]]
trips=[score(h,3) for h in H[210:]]
yat=[50*int(len(set(h))==1) for h in H[210:]]
# Each call adds 15 virtual dice. Unused throws have identical copies.
def turn(x,y=None,p=Q(1),side=1,trace=None):
 a=[0]*210+x;b=[0]*210+(x if y is None else y)
 u=p.numerator;v=p.denominator-u
 for r in range(3):
  for i in range(209,-1,-1):
   j,k,l,m,n,o=child[i]
   a[i]=a[j]+a[k]+a[l]+a[m]+a[n]+a[o]
   b[i]=b[j]+b[k]+b[l]+b[m]+b[n]+b[o]
  if r==2:return a[0],b[0]
  keep=list(range(462))
  for i in range(462):
   z=6**len(H[i]);a[i]*=z;b[i]*=z
  for i in range(210):
   for j in child[i]:
    dx=a[i]-a[j];dy=b[i]-b[j];g=u*dx+v*dy
    if g>0 or (g==0 and side*(dx-dy)>0):
     a[j]=a[i];b[j]=b[i];keep[j]=keep[i]
  if trace is not None:trace.append(keep[210:])
@cache
def last(row,need):
 # Payoff to A in units of half match points.
 return turn([1+(s>need)-(s<need) for s in [pair,house][row]])[0]
@cache
def response(rowB,d,p,side):
 # B maximises negative A payoff. Pair with probability p.
 t=[[],[]]
 for i in range(2):
  t[i]=[-last(i,s-d) for s in [trips,yat][rowB]]
 x,y=turn(*t,p,side)
 return -Q(x,2*D**2),-Q(y,2*D**2)
def line(L,p):return L[1]+p*(L[0]-L[1])
@cache
def pool(rowB,d):
 # Lower envelope of affine payoffs. Switch labels A = player moving last.
 l=response(rowB,d,Q(0),1);r=response(rowB,d,Q(1),-1)
 if l[0]<=l[1]:return Q(0),l[1],l,l,Q(1)
 if r[0]>=r[1]:return Q(1),r[0],r,r,Q(1)
 for _ in range(100):
  p=(r[1]-l[1])/(l[0]-l[1]-r[0]+r[1])
  m=response(rowB,d,p,1)
  if line(m,p)==line(l,p):
   L=response(rowB,d,p,-1);R=m
   w=(R[1]-R[0])/(L[0]-L[1]+R[1]-R[0]) if L!=R else Q(1)
   assert 0<=w<=1
   assert w*L[0]+(1-w)*R[0]==w*L[1]+(1-w)*R[1]==line(L,p)
   return p,line(L,p),L,R,w
  if m[0]>m[1]:l=m
  else:r=m
 raise ArithmeticError
@cache
def certain(b,d,i):return response(b,d,Q(1-i),1)[i]
def avg(vals):
 from math import lcm
 den=lcm(*(q.denominator for q in set(vals)))
 return Q(turn([int(q*den) for q in vals])[0],den*D)
def tie_pay(pay,other):
 from math import lcm
 den=lcm(*(v.denominator for v in pay));den2=lcm(*(v.denominator for v in other))
 a,c=turn([int(v*den) for v in pay],[int(v*den2) for v in other])
 return Q(c,den2*D)
def penultimate(b,d,openplay=False,alt=None,p8=Q(1,2),p12=Q(1,2),it=0):
 assert it<10
 shared={s:response(b,d+s,t,1) for s,t in [(8,p8),(12,p12)]}
 def move(i,s):
  if s in shared and not openplay:return shared[s][i]
  return certain(b,d+s,i)
 p,v,L,R,w=pool(b,d)
 z=[w*L[i]+(1-w)*R[i] for i in range(2)]
 if openplay:z=[certain(b,d,i) for i in range(2)]
 pay=[];actions=[]
 for P,K in zip(pair,house):
  # Index i denotes the row left after scoring.
  if not P and not openplay:
   t=v;actions.append((-1,0))
  else:
   xx=[move(i,s) if s else z[i] for i,s in enumerate([K,P])]
   i=int(xx[1]>=xx[0]);t=xx[i]
   s=[K,P][i]
   if not s and not openplay:assert i==0 and t==v,(b,d,P,K,i,p,t,v)
   actions.append((i,s))
  pay.append(t)
 val=avg(pay)
 if openplay:return val
 mass=lambda k:tie_pay(pay,[int(a==k) for a in actions])
 post=[]
 for s in (8,12):
  u=mass((0,s));h=mass((1,s))
  t=u/(u+h) if u+h else Q(1,2)
  post.append(t)
  if alt!=None and line(shared[s],t)==line(response(b,d+s,t,1),t):print('verified signal, Pr(pair left), mass',s,float(t),float(u+h))
 if any(line(shared[s],t)!=line(response(b,d+s,t,1),t) for s,t in zip((8,12),post)):
  return penultimate(b,d,openplay,alt,*post,it+1)
 f=mass((-1,0));g=mass((0,0))
 q=(p*(f+g)-g)/f if f else p
 assert 0<=q<=1,(b,d,f,g,q)
 assert q*f+g==p*(f+g)
 if alt is not None:
  print('forced zero, voluntary zero, q',float(f),float(g),float(q),q)
  # Deviating B privately retains another row but must respond to the same public observations.
  # At zero the posterior aggregates both kinds of hands before B acts.
  other=[line(response(alt,d,p,1),p) if s==0 else certain(alt,d+s,i) for i,s in actions]
  deviation=tie_pay(pay,other)
  print('deviation, equilibrium',float(deviation),float(val))
  assert deviation>=val
 return val
def start(openplay):
 z=penultimate(0,2,openplay,None if openplay else 1)
 vals=[]
 for T,Y in zip(trips,yat):
  u=penultimate(1,2-T,openplay) if T or openplay else 1
  v=penultimate(0,2-Y,openplay) if Y else z
  vals.append(-min(u,v))
 return -avg(vals),tie_pay(vals,[int(v==-z) for v in vals])
penultimate=cache(penultimate)
if __name__=='__main__':
 p,v,L,R,w=pool(0,2)
 print('pool',p,v,L,R,w)
 print([float(x) for x in (p,v,*L,*R,w,certain(0,2,0),certain(0,2,1))])
 for b,d in [(0,2)]+[(1,2-i) for i in range(3,19,3)]+[(0,-48)]:
  print('B row and A lead',b,d,'hidden,open',float(penultimate(b,d)),float(penultimate(b,d,True)))
 print('B first, A payoff and frequency of B zero',list(map(float,start(False))),list(map(float,start(True))))
