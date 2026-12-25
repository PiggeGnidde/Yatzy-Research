from combine import combine
from pathlib import Path
import re,sys
def foldrom(kill,p):
 s=combine(kill,0,5,-1)
 def fix(m):
  addr=int(m[1]);j=addr&63
  if addr>=1472 or not (kill|(1<<60))>>j&1:return m[0]
  v="xxxx" if p==0 else "0000" if p==1 else re.search(r"^"+str(addr^p)+r":token=4'b(....);",s,re.M)[1]
  return f"{addr}:token=4'b{v};"
 return re.sub(r"^(\d+):token=4'b....;",fix,s,flags=re.M)
if __name__=='__main__':print(foldrom(int(sys.argv[1],16),int(sys.argv[2])))
