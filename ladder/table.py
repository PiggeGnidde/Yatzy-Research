for fn in ['alog','blog']:
 d={}
 for l in open(fn):
  path,k,v=l.split();d.setdefault(int(path[2]),{})[int(k)]=float(v)
 for s,r in sorted(d.items()):
  ks=[5,10,15,20,30,50,60,70,100]
  print(fn,s,[round(r.get(k,0),2) for k in ks],round(sum(r.get(k,0) for k in ks[1:]),2))
