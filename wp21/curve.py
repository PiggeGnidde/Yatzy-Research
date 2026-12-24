from exact import *
import json
# Enumerate all active lines in the lower envelope, including narrow intervals.
def find(a,b):
 if a==b:return [a]
 t=(b[1]-a[1])/(a[0]-a[1]-b[0]+b[1])
 assert 0<=t<=1
 c=response(0,2,t,1)
 if line(c,t)==line(a,t):return [a,b]
 return find(a,c)[:-1]+find(c,b)
lines=find(response(0,2,Q(0),1),response(0,2,Q(1),-1))
cross=[Q(0)]+[(b[1]-a[1])/(a[0]-a[1]-b[0]+b[1]) for a,b in zip(lines,lines[1:])]+[Q(1)]
assert all(x<y for x,y in zip(cross,cross[1:]))
p,v,L,R,w=pool(0,2)
assert p in cross
data=[]
for i,l in enumerate(lines):
 t=(cross[i]+cross[i+1])/2
 trace=[]
 turn(*[[-last(j,s-2) for s in trips] for j in [0,1]],t,1,trace)
 assert l==response(0,2,t,1)
 act=''.join(map(str,H[trace[1][idx[(1,1,1,5,6)]-210]]))
 data.append([float(cross[i]),float(l[0]),float(l[1]),act])
print('segments',len(data))
with open('curve.csv','w') as f:
 print('from_p,to_p,payoff_pair,payoff_house,hold_11156',file=f)
 for j,(k,a,b,h) in enumerate(data):print(k,float(cross[j+1]),a,b,h,sep=',',file=f)
if __name__=='__main__':
 import pathlib
 if pathlib.Path('view.tpl').exists():
  open('Bluff-Yatzy.html','w').write(open('view.tpl').read().replace('DATA',json.dumps([data,float(p),float(v),float(w)])))
