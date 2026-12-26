from pathlib import Path
areas={x.split()[0]:int(x.split()[1]) for x in Path('area.txt').read_text().splitlines()}
print('model,program,ge,ev_low,ev_high,loss_low,loss_high,seconds_game,largest_seen_cycles')
for f in ['a','b','p','e']:
 for line in Path(f+'.ev').read_text().splitlines():
  r=line.split();m={0:'P',5:'B',10:'A',12:'C',15:'E',18:'F'}[int(r[3])]
  lo,hi=map(float,r[6:8])
  print(m,r[3],areas[m],lo,hi,round(248.439989378-hi,7),round(248.439989378-lo,7),r[16],r[18],sep=',')
