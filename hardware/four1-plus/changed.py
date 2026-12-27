import random
r=random.Random(137039)
for i in range(500):
 d=sum(r.randint(1,6)<<(3*j) for j in range(5))
 m=r.randint(1,32767);u=r.randrange(64)
 for mode in [0,4]:print(d,m,u,i%3,mode)
