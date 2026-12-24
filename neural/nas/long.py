import os,csv,subprocess,concurrent.futures as cf
os.environ['OMP_NUM_THREADS']='1'
def run(row):
 (i,f,t,h,k,p,q,s,steps,batch,seed)=row
 name='runs/'+i
 val=subprocess.check_output(list(map(str,['./run'+f,steps,name,seed,'seed'+f,t,h,k,p,q,s,batch,5000,8200000]))).decode().split()
 mask=set(map(int,open(name+'.mask').readline().split()))
 mac=t*h+(h+1)*k
 return [f,t,h,k,p,q,s,val[2],11+(t*h*p+h*k*q+k*4+7)//8,mac,i,'refit',seed,val[3],mac*38-37*len(mask&set(range(15)))*h,steps,batch]
def race(file,rows,n):
 with cf.ThreadPoolExecutor(n) as pool,open(file+'.csv','w') as fp:
  out=csv.writer(fp);out.writerow('family inputs hidden1 hidden2 bits1 bits2 grid EV bytes MAC id generation seed SE cached_MAC38 steps batch'.split())
  futures=[pool.submit(run,r) for r in rows]
  for fut in cf.as_completed(futures):
   rec=fut.result();out.writerow(rec);fp.flush();print(rec,flush=True)
if __name__=='__main__':
 rows=[]
 for t in (64,43,50,28,21,80):
  rec=next(r for r in csv.DictReader(open('population.csv')) if int(r['id'])==t)
  rows.append(('r'+str(t),rec['family'],*map(int,list(rec.values())[1:7]),17000,17,600+t))
 race('refit',rows,6)
