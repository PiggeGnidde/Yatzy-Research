import sys
n=sys.argv[1]
def write(name):
 rows=[list(map(int,l.split())) for l in open(name).readlines()[1:]]
 seen={};trees=[]
 def visit(j):
  f,t,l,r,v=rows[j]
  if l<0:key=(-2,-2,-1,-1,v)
  else:
   x=visit(l);y=visit(r)
   if x==y:return x
   key=(f,t,x,y,0)
  if key not in seen:seen[key]=len(trees);trees.append(key)
  return seen[key]
 root=visit(0);assert root==len(trees)-1
 with open(name.replace(n,n+'9'),'w') as stream:
  print(len(trees),file=stream)
  for f,t,l,r,v in reversed(trees):print(f,t,root-l if l>=0 else -1,root-r if r>=0 else -1,v,file=stream)
write('h'+n)
for z in range(4):write('r'+n+'_'+str(z))
