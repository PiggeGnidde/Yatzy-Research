from pathlib import Path
import re,subprocess,pyosys
def names(s):return set(re.findall(r'^\.latch \S+ (\S+)',s,re.M))
a=Path('gold.blif').read_text();b=Path('final.blif').read_text()
for old in names(b)-names(a):
 new=re.sub(r'\$abc\$\d+(?=\$auto\$proc_rom)', '',old)
 assert new in names(a) and new not in b.split()
 b=b.replace(old,new)
assert names(a)==names(b)
Path('named.blif').write_text(b)
subprocess.run([str(Path(pyosys.__file__).parent/'yosys-abc'),'-c','cec gold.blif named.blif'],check=True)

