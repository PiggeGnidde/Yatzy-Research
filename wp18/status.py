from search import *
d=read('random.txt')
v=read('all4.txt')
for j in range(13):
 q={x:y[j] for x,y in d.items()} if j<9 else {x[j+2:]:y[j-9] for x,y in v.items()}
 z=list(q.values());l=min(q,key=q.get);h=max(q,key=q.get)
 print(j+2,len(z),l,round(q[l],3),h,round(q[h],3),round(np.mean(z),3),round(np.std(z),3))
