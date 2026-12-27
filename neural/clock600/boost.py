from pathlib import Path
import re,sys
for mode in sys.argv[1:]:
 mask=int(mode[1:],16)
 t=Path('dlean/chip.sv').read_text()
 for i in [*range(12),*range(38,50)]:
  if not (mask>>(i if i<12 else i-26)&1):t=re.sub('^'+str(i)+':tweak=.*$','',t,flags=re.M)
 t=t.replace('if(u[a]>top)top=u[a];','if(u[a]>=2)top=1;').replace('top==1&&!u','top==0&&!u').replace('sc=top==5?50:0;', 'sc=(u[1]==5||u[2]==5||u[3]==5||u[4]==5||u[5]==5||u[6]==5)?50:0;').replace('sig[51:49]=top;', 'sig[51:49]={quad!=0,2\'b0};')
 t=t.replace('case({rolls==2,n[2:0]})',"case({1'b1,n[2:0]})")
 d=Path('d'+mode);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(t)
