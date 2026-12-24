import sys
a={}
for l in open('log3'):
 n,k,x=l.split();a.setdefault(int(k),[]).append((float(x),n+'.w'))
for k in [5,10,15,20,30,40,45,48,50,52,55,58,60,65]:
 for _,n in sorted(a[k])[:4]:print(n)
