from pathlib import Path
import re
def save(n,s):
 d=Path('d'+n);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
for n in ('none','first',''):
 s=Path('dtinynt'+n+'/chip.sv').read_text()
 s=s.replace('!wr&&rolls==2','!wr').replace('sig[45]=rolls==2','sig[45]=1').replace('case({(rolls==2),','case({1\'b1,')
 if n=='none':
  s=s.replace('i==85?($signed(tweak)<<<5):','').replace('end else if(i==85)begin sum<=total;if(j==49)begin i<=0;j<=0;end else j<=j+1;end else if(i<80)','end else if(i<80)')
 s=s.replace('integer a,b,n,s,p,q,tr,quad,top,sc;', 'integer a,b,n,s,p,q,tr,quad,top,sc;')
 save('lean'+n,s)
 t=s.replace('if(u[a]>top)top=u[a];','if(u[a]>=2)top=1;').replace('top==1&&!u','top==0&&!u').replace('sc=top==5?50:0;', 'sc=(u[1]==5||u[2]==5||u[3]==5||u[4]==5||u[5]==5||u[6]==5)?50:0;')
 if n=='none':save('topless',t)
 # avoid maintaining narrow phase digit counter by sharing k
 s=s.replace('reg [2:0] digits;', 'reg [2:0] digits;')
 # generate an encoded high flag for each face
 s=s.replace('if(u[a]>top)top=u[a];','if(u[a]==5)top=5;else if(u[a]>=4&&top<4)top=4;else if(u[a]>=2&&top<2)top=2;else if(u[a]==1&&top<1)top=1;')
 if n!='first':save('flag'+n,s)
