from pathlib import Path
src=Path('bank.cpp').read_text().replace('if(k==1&&l){b--;spend+=q;if(p.expected[0]>=hi)id=0;}', 'if(k==1){if(l)b--;else{spend+=q;if(p.expected[0]>=hi)id=0;}}').replace('9030+(l?7776:0)','9030+(l?0:7776)').replace('30+(l>0)','30+(l==0)').replace('75+(l?5:0)','75+(l?0:5)')
Path('late.cpp').write_text(src)
s=Path('rand.h').read_text().replace('int lo=k==1&&!tickets;','int lo=k==1&&tickets;')
Path('later.h').write_text(s)
Path('later.cpp').write_text(Path('mc.cpp').read_text().replace('"rand.h"','"later.h"'))
