import os,csv,subprocess,concurrent.futures as cf
os.environ['OMP_NUM_THREADS']='1'
files=['population','refit','bigger','bridge']
def read():
 data=[]
 for fn in files:
  for r in csv.DictReader(open(fn+'.csv')):
   i=r['id'];r['id']='v%03d'%int(i) if i.isnumeric() else i
   data.append(r)
 return data
def dominates(a,b):
 v=[int(a['bytes'])-int(b['bytes']),int(a['cached_MAC38'])-int(b['cached_MAC38']),float(b['EV'])-float(a['EV'])]
 return max(v)<=0 and min(v)<0
def check(r):
 i=r['id'];n=12000
 v=subprocess.check_output(['./run'+r['family'],'0',i,'1','runs/'+i,'1','1','1','4','4','0','0',str(n),'9850000']).decode().split()
 return v
if __name__=='__main__':
 data=read()
 jobs=[x for x in data if x['generation']=='refit' or not any(dominates(y,x) for y in data)]
 print(len(jobs),flush=True)
 with cf.ThreadPoolExecutor(4) as pool,open('holdout.tsv','w') as f:
  print('id N EV SE loss1 loss2 loss3'.replace(' ','\t'),file=f)
  for v in pool.map(check,jobs):
   print(*v,sep='\t',file=f,flush=True)
