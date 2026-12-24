from pathlib import Path
from net import net
from serial import generate
_,F,W,*genes=Path('search.log').read_text().splitlines()[-1].split()
args=list(map(int,genes))
for f,w in [(4,11),(5,12),(6,12)]:
    lo=float(Path(f'v{f}-{w}').read_text().split()[3])
    if lo<247.439989378:continue
    print('winner',f,w,*args)
    Path('chip.sv').write_text(generate(args[-1])+net(f,w,*args[:-1])+Path('control.sv').read_text())
    break
