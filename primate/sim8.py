"""Simulate pooled policies independently, including zeros on the first turn."""
from pathlib import Path
import tempfile,sys,csv,subprocess,os

def simulate(base,d,y,n=200000):
    with open(d/f'fits{y}.csv') as f:
        rows=[r for r in csv.DictReader(f) if r['sample']=='pool' and r['mode']=='fixed']
    for r in rows:
        cost=int(float(r['cost']))
        tag=f"{y}_{cost}_{r['instant']}"
        dest=d/f'sim{tag}.csv'
        if dest.exists():
            with dest.open() as f:
                last=next(csv.DictReader(f))
            if all(float(last[k])==float(r[k]) for k in ('alpha','epsilon','beta')) and int(last['N'])==n:continue
        with tempfile.TemporaryDirectory(dir=d) as tmp:
            cache=Path(tmp)/'policy.bin'
            src=(d/f'{tag}.zst') if cost else base/f'{y}.zst'
            if not cost and y==50:cache=Path('policy.bin')
            else:subprocess.run(['zstd','-qd',str(src),'-o',str(cache)],check=True)
            data=' '.join(r[x] for x in ('alpha','beta','epsilon'))+'\n'
            head,line=subprocess.check_output(['./sim8',str(n)],input=data,text=True,
                    env=dict(os.environ,YATZY_CACHE=str(cache))).splitlines()
            values=line.split()
            zeros=sum(map(float,values[-16:-1]))
            with dest.open('w',newline='') as f:
                w=csv.writer(f)
                w.writerow(['Y','cost','instant','N','zeros']+head.split())
                w.writerow([y,cost,r['instant'],n,zeros]+values)
            print(tag,zeros,values[3],values[-1],flush=True)

if __name__=='__main__':simulate(Path(sys.argv[1]),Path(sys.argv[2]),int(sys.argv[3]))
