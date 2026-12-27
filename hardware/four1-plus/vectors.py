import random
r=random.Random(651450)
def raw(d):return sum(int(f)<<(3*i) for i,f in enumerate(d))
for mode in range(8):
 for k,d in enumerate(['63236','63536','23231']):print(raw(d),4360,64,k,mode)
for i in range(100):
 m=sum(1<<j for j in r.sample(range(15),1+i%4))
 print(raw([r.randint(1,6) for _ in range(5)]),m,63 if i%2 else 3,i%3,7)
for i in range(12):
 print(raw([r.randint(1,6) for _ in range(5)]),r.randrange(1,32768),r.randrange(64),i%3,5)
