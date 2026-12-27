from pathlib import Path
import itertools,struct,sys,math
V=struct.unpack('<2097152d',Path(sys.argv[1]).read_bytes())
assert abs(V[-1]-248.439989378)<1e-8
rom=[0]*2048
for k in range(1,5):
 for rows in itertools.combinations(range(15),k):
  mask=sum(1<<i for i in rows)
  addr=[0,0,15,120,575][k]+sum(math.comb(i,j+1) for j,i in enumerate(rows))
  vals=[V[(mask^(1<<i))*64] for i in rows]
  low=int(min(vals))
  fr=sorted(set(v%1 for v in vals))
  levels=min(itertools.combinations(range(8),len(fr)),key=lambda t:sum((x*8-y-.5)**2 for x,y in zip(fr,t)))
  codes=[8*(int(v)-low)+levels[fr.index(v%1)] for v in vals]
  assert max(codes)<256
  rom[addr]=sum(c<<(8*j) for j,c in enumerate(codes))
def save(name,v,n):Path(name+'.hex').write_text(''.join(f'{x:0{n}x}\n' for x in v))
save('cont',rom,8)
hands=sorted([d for k in range(6) for d in itertools.combinations_with_replacement(range(1,7),k)],key=lambda d:(len(d),sum(6**f for f in d)))
save('hands',[sum(x<<(3*i) for i,x in enumerate(d)) for d in hands]+[0]*50,4)
edges=[0]*2048
for i,d in enumerate(hands[:210]):
 for f in range(6):edges[i*8+f]=hands.index(tuple(sorted((*d,f+1))))
save('edges',edges,3)
