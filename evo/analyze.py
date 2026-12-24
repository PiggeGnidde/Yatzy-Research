import os,csv,statistics
P=248.4399893778553
z=statistics.NormalDist().inv_cdf(1-0.05/32)
data={}
for line in open('test1').readlines()+open('test2').readlines():
 path,k,m,sd,b,y,t=line.split(); k=int(k);m=float(m);sd=float(sd)
 assert len(open(path).readlines())+2==k
 data[k]=[m,P-m,sd,m-1.96*sd/1000,m+1.96*sd/1000,m-z*sd/1000,m+z*sd/1000,int(b)/10000,int(y)/10000,int(t)/10000,path]
with open('bundle/results.csv','w') as f:
 w=csv.writer(f);w.writerow('K mean gap sd low95 high95 low95family high95family bonus_pct yatzy_pct score300_pct weights'.split())
 for k,d in sorted(data.items()):
  w.writerow([k]+d);print(k,*[round(d[i],4) for i in [0,1,5,6]])
