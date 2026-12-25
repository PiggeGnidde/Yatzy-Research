exec(open('learn.py').read().split("if sys.argv[2]")[0])
b=d[d[:,5]!=15];m,r,j,k,u,row=b.T
order=list(map(int,sys.argv[2].split(',')))
assert sorted(order)==list(range(15))
tag=sys.argv[3]
with open('order'+tag,'w') as f:print(*order,file=f)
live=m>0
for position,i in enumerate(order[:-1]):
 a=live & ((m>>i&1)>0)
 train('c'+tag+'_'+str(i),base(b[a]),(row[a]==i).astype(int),n)
 live&=row!=i
