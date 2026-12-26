from pathlib import Path
src=Path('twin.py').read_text().replace('33000','32000').replace('for j,g in enumerate(gr):','''for j,g in enumerate(gr):
   if j<3:continue''').replace('-.00045*','-.0014*')
src=src.replace('if kind:', 'if False:').replace('base+role*P[4]', 'base').replace('X[-30000:]@P[0]+role*P[4]','X[-30000:]@P[0]').replace('gr[4]=dh.sum(0,keepdims=True)','gr[4]=0*P[4]')
src=src.replace("('t0',0,.22,0),('t1',1,.15,0),('t2',0,.06,0),('t3',0,.18,2)","('v0',0,.22,0),('v1',1,.15,0)")
exec(src)
