from pathlib import Path
import subprocess,sys,re
name=sys.argv[1]
s=subprocess.check_output(['python','gen.py',name],text=True)
d=Path('rom'+name);d.mkdir(exist_ok=True)
(d/'chip.sv').write_text(s[s.index('module mask'):s.index('module net')].replace('module mask','module chip'))
subprocess.run(['python','../cec.py'],cwd=d,stdout=(d/'proof').open('w'),stderr=subprocess.STDOUT,check=True)
t=(d/'proof').read_text().split('6. Printing statistics')[-1]
assert 'Networks are equivalent' in t
print(name,sum(int(re.search(r'(\d+)\s+\$_'+c+'_',t)[1]) for c in ('NAND','NOT')),flush=True)
