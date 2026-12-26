"""Simulate fitted policies under the true scoring rules. Reuse compressed caches."""
import csv, io, os, subprocess, sys, tempfile
from pathlib import Path
from collections import defaultdict

def run(root, n=300000):
    d=Path(root)
    groups=defaultdict(list)
    for r in csv.DictReader(open(d/'simulate.csv')):
        groups[int(float(r['Y']))].append(r)
    with tempfile.TemporaryDirectory(dir='.') as tmp,open(d/'predict.csv','w',newline='') as out:
        writer=csv.writer(out)
        first=True
        for y,rows in sorted(groups.items()):
            cache=Path('policy.bin')
            if y!=50:
                cache=Path(tmp)/'temp.bin'
                subprocess.run(['zstd','-qd',str(d/f'{y}.zst'),'-o',str(cache)],check=True)
            data=''.join(' '.join(r[x] for x in ('alpha','beta','epsilon'))+'\n' for r in rows)
            text=subprocess.check_output(['./sim7',str(n)],input=data,text=True,
                                         env=dict(os.environ,YATZY_CACHE=str(cache)))
            header,*lines=text.splitlines()
            if first:
                writer.writerow(['sample','model','Y']+header.split())
                first=False
            assert len(lines)==len(rows)
            for r,line in zip(rows,lines):
                writer.writerow([r['sample'],r['model'],y]+line.split())
            out.flush()
            if y!=50: cache.unlink()
if __name__=='__main__':
    run(sys.argv[1])
