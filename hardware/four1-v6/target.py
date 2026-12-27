import random
r=random.Random(582956)
for i in range(4000):
 m=r.randrange(1,32768)
 if m.bit_count()<5:continue
 raw=sum(r.randint(1,6)<<(3*j) for j in range(5))
 u=r.randrange(64)
 for mode in [7,15]:print(raw,m,u,0,mode)
