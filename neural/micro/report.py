from pathlib import Path
import csv,sys
ge={x[0]:x[1] for x in map(str.split,open('area.txt'))}
o=csv.writer(sys.stdout)
o.writerow('id ge ev_low ev_high loss_mid seconds_game longest_seen_s'.split())
for p in sorted(Path('.').glob('*.ev')):
 a=p.read_text().split()
 lo,hi=map(float,a[6:8])
 sim=p.stem not in ge
 o.writerow([p.stem,ge.get(p.stem,'oracle'),lo,hi,round(248.439989378-(lo+hi)/2,6),'' if sim else round(float(a[16]),5),'' if sim else round(float(a[18])/1e8,5)])
