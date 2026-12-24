import math
T={int(a):float(b) for a,b in map(str.split,open('wyt/tail'))}
p=T[340]; q=T[341]; r=p-q
print('wait',1/p,1/q,1/r,'conditional',(r/p)**2,'nopt',-2/math.log(1-p))
for n in [1630,3260,4000,4890,5000,6000,6265,6520,8000,8150,9780,10000,13040]:
 def pair(t,u):return n*(n-1)/2*(t-u)**2*(1-t)**(n-2)
 print(n,*[round(x*100,3) for x in [1-(1-p)**n-n*p*(1-p)**(n-1),(1-q)**n,(1-q)**n-(1-p)**n,pair(p,q),sum(pair(T[i],T.get(i+1,0)) for i in T),(1-T[329])**n,sum(pair(T[i],T.get(i+1,0)) for i in T if i>=340),pair(.000087,.000067)]], 'median',max(i for i in T if (1-T[i])**n<=.5))
