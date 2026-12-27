# Encoder, ROM, FF transitions, and interfaces are identical in both RTL files.
# Check the only two transformed expressions on all relevant binary inputs.
from pathlib import Path
src=Path('elf/dalu1tiny/chip.sv').read_text()
dst=Path('dbit/chip.sv').read_text()
diff=[i for i,(l,r) in enumerate(zip(src.splitlines(),dst.splitlines()),1) if l!=r]
assert len(src.splitlines())==len(dst.splitlines()) and len(diff)==2
for digit in range(32):
 for bit in range(8):
  pos=(digit-bit)%32
  old=min(pos,11) if pos<16 else (11 if digit>=16+bit else -1)
  new=min(pos,11) if digit>=bit else -1
  assert old==new
for x in range(1<<20):
 for v in (16,88,369,512):assert (x+1<v)==(x<v-1)
print('RTL lines',diff,'all selector positions and unsigned threshold arguments match')
