from pathlib import Path
s=Path('mut.h').read_text().replace('unsigned long long killbits','int aa=0,bb=0;unsigned long long killbits').replace('if(killbits>>','if(killbits>>').replace(' #ifdef CUT',' if(ix<420)qv[58]=(aa*qv[41]+bb*qv[61])>>2;\n #ifdef CUT')
Path('sub.h').write_text(s)
for n in ['mnewsim','mnewcheck','mverify']:
 s=Path(n+'.cpp').read_text().replace('"mut.h"','"sub.h"').replace('killbits=strtoull(getenv("KILLMASK"),0,16);coarse=strtoull(getenv("COARSE"),0,16);','aa=atoi(getenv("AA"));bb=atoi(getenv("BB"));')
 Path('s'+n+'.cpp').write_text(s)
