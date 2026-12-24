import csv,statistics as st,glob,math
data=list(csv.DictReader(open("results.csv")))
with open("comparison.csv","w") as file:
 out=csv.writer(file)
 out.writerow(["casts","Bellman","300","mean_then_300","rate","locked","last45","dynamic","dyn-rate","dyn-locked","se_dyn-locked","dyn-last45","upper"])
 for b in [100,250,500,1000,5000]:
  rows=[r for r in data if int(r["budget"])==b]
  assert len(rows)==7
  v=next(r for r in rows if r["block"]=="10")
  diff=[float(r["dynamic"])-float(r["locked"]) for r in rows if r["block"]!="10"]
  q=[float(v[k]) for k in ["mean","raw300","secured300","rate","locked","last45","dynamic"]]
  ub=min(float(k)+b/float(R) for R,k,x in map(str.split,open("bounds")) if float(x)<0)
  row=[b]+[round(y,5) for y in q+[q[6]-q[3],q[6]-q[4],st.stdev(diff)/math.sqrt(6),q[6]-q[5],ub]]
  print(row);out.writerow(row)
total=0
for file in sorted(glob.glob('*.dat')):
 n=l=s=w=0
 for line in open(file):
  t,b,h,c=map(int,line.split());n+=c;l+=b*c;s+=h*c;w+=c*(h>0)
 total+=n
 print(file,n,round(l/n,3),round(s/w,3),round(l/w,2))
print(total)
