from search import *
_,F,W,*genes=Path('search.log').read_text().splitlines()[-1].split()
args=list(map(int,genes))
assert args[-1]==2
a=synth(('enc2',generate(2),'encoder'))
b=synth(('ctl',Path('control.sv').read_text(),'control'))
for f,w in [(4,11),(5,12),(6,12)]:
 c=synth(('try%d%d'%(f,w),net(f,w,*args[:-1]),'net'))
 print(f,w,c,cost(c)+cost(b)+cost(a),flush=True)
