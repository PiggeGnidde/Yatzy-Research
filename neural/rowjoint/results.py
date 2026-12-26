from pathlib import Path
areas={x.split()[0]:int(x.split()[1]) for x in Path('area.txt').read_text().splitlines()}
print('model,program,ge,ev_low,ev_high,loss_low,loss_high,seconds_game,largest_seen_cycles')
for n,name in [('oracle','oracle'),('perfect','perfect'),('nn','nn'),('anchor','anchor'),('joint','joint'),('cal','T'),('final','Z'),('q8','Q'),('q8','S'),('q6','L'),('q4','q4')]:
 r=Path(n+'.ev').read_text().split()
 lo,hi=map(float,r[6:8])
 print(name,r[3],areas.get(name,''),lo,hi,round(248.439989378-hi,7),round(248.439989378-lo,7),r[16] if name in areas else '',r[18] if name in areas else '',sep=',')
