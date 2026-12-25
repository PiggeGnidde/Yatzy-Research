from pathlib import Path
import csv,sys
ge={r[0]:r[1] for r in map(str.split,open('area.txt'))}
out=csv.writer(sys.stdout)
out.writerow('id NAND2eq EV_low EV_high loss_mid second_decisions reviews_per_game review_pct_second changes_per_game over_1s_per_game over_5s_per_game game_s mean_second_ms longest_seen_s'.split())
for p in sorted(Path('.').glob('*.ev')):
 r=p.read_text().split()
 lo,hi,drop,total,dec,n,slow,changed,over,over5,sec,avg,longest=map(float,r[6:])
 out.writerow([p.stem,ge[p.stem],lo,hi,*[round(x,6) for x in [248.439989378-(lo+hi)/2,n,slow,100*slow/n,changed,over,over5,sec,avg*1000,longest/1e8]]])
