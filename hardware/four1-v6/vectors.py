import random
r=random.Random(651450)
def raw(d):return sum(int(f)<<(3*i) for i,f in enumerate(d))
for mode in range(16):
 for k,d in enumerate(['63236','63536','23231']):print(raw(d),4360,64,k,mode)
for i in range(200):
 m=sum(1<<j for j in r.sample(range(15),1+i%4))
 print(raw([r.randint(1,6) for _ in range(5)]),m,r.randrange(64),i%3,15)
for i in range(12):
 print(raw([r.randint(1,6) for _ in range(5)]),r.randrange(1,32768),r.randrange(64),i%3,15)
for raw,m,r0,k in [(19308,4112,13,0),(27956,4128,16,1),(5907,29588,17,0),(27940,4104,11,0)]:
 for mode in [0,7,15]:print(raw,m,63-r0,k,mode)
