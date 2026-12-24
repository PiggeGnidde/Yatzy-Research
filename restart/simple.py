import csv,collections,glob
for f in sorted(glob.glob('open*_0.csv')):
 d=list(csv.DictReader(open(f)))
 print(f)
 for c in range(2,8):
  bad=[]
  for a in d[:252]:
   s=a['dice']
   ok=max(s.count(i) for i in s)>=3 or any(s.count(str(i))>=2 for i in range(c,7)) or all(i in s for i in "2345")
   if ok==(a['decision']=='restart'):bad.append(s)
  print(c,len(bad),bad[:6])
