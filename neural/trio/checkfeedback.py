from pathlib import Path
import re
def table(path,signal):
 return {int(i):int(x,2) for i,x in re.findall(r"^(\d+):"+signal+r"=4'b(....);",Path(path).read_text(),re.M)}
target=table("plus1/chip.sv","token")
for k in range(4):
 residue={int(i):int(x) for i,x in re.findall(r"^([0-9]+):residue=([0-9]+);",Path(f"fb{k}/rom.sv").read_text(),re.M)}
 prev=0;n=0
 for out in range(21):
  for unit in range(23):
   prev=0
   for addr in [unit*64+i for i in range(64)]+[2048+out*64+unit]+([2048+21*64+out] if unit==22 else []):
    prev=(((prev<<k)|(prev>>(4-k)))&15)^residue[addr]
    assert prev==target[addr]
    n+=1
 print(k,n,'PASS')
