import sys
a={}
for fn in ['val2','v3temp','val3']:
 for l in open(fn):
  name,k,m,*_=l.split();k=int(k)
  if k==int(name.split('-')[-1].split('.')[0]):a[k]=max(a.get(k,(0,'')),(float(m),name))
for k in sorted(a):
 if len(sys.argv)==1: print(k,*a[k])
 elif str(k) in sys.argv: print(a[k][1])
