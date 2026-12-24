from search import *
def tails():
 d=read('all4.txt')
 return [{x[-5:]:float(y) for x,y in (r.split() for r in open('all5.txt') if len(r)>6)}]+[{x[n:]:y[n-11] for x,y in d.items()} for n in range(11,15)]
if __name__=='__main__':
 T=tails()
 for t in T:
  print(len(t),sorted(t.items(),key=lambda x:x[1])[:3],max(t,key=t.get),max(t.values()))
 lo=np.array([min(t.values()) for t in T]);rg=np.array([max(t.values()) for t in T])-lo
 u=np.array([[t[x[i:]] for i,t in enumerate(T)] for x in T[0]])
 for r in [rg,1]:
  y=((u-lo)/r).max(1)
  print([(list(T[0])[i],y[i]) for i in np.argsort(y)[:5]])
