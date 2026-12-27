from pathlib import Path
import sys
n=sys.argv[1]
for i,flow in enumerate(['strash;dc2;dch,-f;&get,-n;&nf,-D,10000,-a,-F,6,-A,5;&put','strash;dc2;dch,-f;map,-a;area','strash;balance;rewrite;refactor;rewrite,-z;balance;rewrite,-z;dc2;dch,-f;map,-a','strash;dc2;dch,-f;map,-a;mfs2,-W,4,-M,200,-D,10000','strash;dc2;dch,-f;map,-a;buffer']):
 d=Path('d'+n+str(i));d.mkdir(exist_ok=True)
 (d/'chip.sv').write_text(Path('d'+n+'/chip.sv').read_text())
 (d/'flow.py').write_text(Path('cec.py').read_text().replace('strash;dc2;dch,-f;map,-a',flow))
