from pathlib import Path
areas={x.split()[0]:int(x.split()[1]) for x in Path('area.txt').read_text().splitlines()}
print('model,ge,ev_low,ev_high,loss_low,loss_high,seconds_game,largest_seen_cycles')
for n in ['s48_24_7','s40_20_7','r36_16_8','r32_16_8','r28_14_8','pack2','pack3','fold2','fold3']:
 name='m'+n if '_' in n else n
 f=n+'.txt' if '_' in n else ('strict' if n=='fold3' else n.replace('fold','pack'))
 r=Path(f+'.dp').read_text().split()
 lo,hi=map(float,r[6:8])
 print(name,areas.get(name,''),lo,hi,round(248.439989378-hi,7),round(248.439989378-lo,7),r[16],r[18],sep=',')
