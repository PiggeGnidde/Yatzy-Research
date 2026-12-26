from pathlib import Path
src=Path('twin.py').read_text()
src=src.replace('33000','25000').replace('t>=18000','t>=12000')
src=src.replace('for j,g in enumerate(gr):','''for j,g in enumerate(gr):
   if j<3 and kind==0:continue
   if j<3 and kind==1 and t<13000:continue''').replace('-.00045*','-(.0020 if j>=3 else .00009)*').replace('if kind:', 'if False:')
src=src.replace("('t0',0,.22,0),('t1',1,.15,0),('t2',0,.06,0),('t3',0,.18,2)","('u0',0,.22,0),('u1',1,.15,0),('u2',0,.1,1),('u3',1,.1,1)")
exec(src)
