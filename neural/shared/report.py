from pathlib import Path
import csv,sys
ge={x[0]:x[1] for x in map(str.split,open('area.txt'))}
o=csv.writer(sys.stdout)
o.writerow('id ge ev_low ev_high loss_mid seconds_game seconds_first_rolls first_reviews first_changes second_reviews second_changes decisions_above_1s longest_seen_s'.split())
for p in sorted(Path('.').glob('*.ev')):
 a=p.read_text().split()
 lo,hi,drop,total,dec,n,slow,changed,over,over5,sec,avg,longest,cap,fslow,fchange,fclock,fover=map(float,a[6:])
 o.writerow([p.stem,ge[p.stem],lo,hi,*[round(x,6) for x in [248.439989378-(lo+hi)/2,sec,fclock,fslow,fchange,slow,changed,over+fover,longest/1e8]]])
