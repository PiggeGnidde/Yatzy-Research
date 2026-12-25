from pathlib import Path
w=list(map(int,Path('g64-16pfr').read_text().split()))
edges=[(int(i),int(j),float(z),int(c)) for i,j,z,c in map(str.split,open('edges.txt'))]
def dump(name,es):
 a=w.copy()
 for i,j,*_ in es:a[3+i*64+j]=0
 Path('g'+name).write_text(' '.join(map(str,a))+'\n')
for k in [1,3,6,12,24,48,80]:
 dump('l'+str(k),sorted(edges,key=lambda r:r[2])[:k])
 dump('r'+str(k),sorted(edges,key=lambda r:r[3])[:k])
dump('n',[e for e in edges if e[1]==14])
