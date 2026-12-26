from pathlib import Path
import numpy as np
exec(Path('bound.py').read_text())
print('specialist')
for k in [2,1,0]:
 cycles=front+extra+960*(keep-31+write-15)+15*11203 if k==2 else front+extra+1682*15*11202+15*11203 if k else 15*11203
 print(k,cycles)
 assert cycles<=10**9
for n in ['net','q8','q6','q4']:
 a=np.rint(np.fromfile(n+'.bin','f')*1024).astype('int64')
 # C++ uses 32-bit signed accumulators. Bounds include rounding offsets.
 b=[(np.abs(a[:4992].reshape(52,96)).sum(axis=0).max()*6500+512),
    max(np.maximum(sg*a[4992:-64].reshape(96,64),0).sum(axis=0).max() for sg in (-1,1))*65535+512,
    max(sum(np.maximum(a[-64:]*sg,0)) for sg in (-1,1))*65535*3+8192]
 print(n,'absolute bounds',b)
 assert max(b)<2**31
