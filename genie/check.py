import itertools as it,numpy as np
from scipy.optimize import milp,LinearConstraint
def score(hand):
 c=[hand.count(i) for i in range(1,7)]
 p=lambda n:sorted([i+1 for i,k in enumerate(c) if k>=n],reverse=True)
 return [k*i for i,k in enumerate(c,1)]+[2*sum(p(2)[:1]),2*sum(p(2)) if len(p(2))==2 else 0,3*max(p(3) or [0]),4*max(p(4) or [0]),15*(hand==(1,2,3,4,5)),20*(hand==(2,3,4,5,6)),sum(hand) if sorted(c)[-2:]==[2,3] else 0,sum(hand),50*int(5 in c)]
H=list(it.combinations_with_replacement(range(1,7),5))
S=np.array(list(map(score,H)))
print(S.sum(axis=1).min())
A=np.zeros((31,226))
for j in range(225): A[j//15,j]=A[15+j%15,j]=1
A[30,-1]=-63
def opt(s):
 A[30,:90]=s[:,:6].T.ravel()
 r=milp(-np.r_[s.T.ravel(),50],integrality=1,bounds=(0,1),constraints=LinearConstraint(A,np.r_[np.ones(30),0],np.r_[np.ones(30),105]))
 return round(-r.fun)
x=np.vstack([np.loadtxt('sim'+str(i),dtype=int) for i in range(10)])
for row in x[[*range(500),963699,535323,252113,478222]]:
 assert opt(S[row[3:]])==row[1],row
print('validated')
