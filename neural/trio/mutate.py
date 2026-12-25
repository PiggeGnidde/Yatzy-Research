from pathlib import Path
s=Path("gp.h").read_text().replace('struct Program{','''unsigned long long killbits,coarse;
int alter(int i,int q){
 if(killbits>>i&1)return 0;
 if(coarse>>i&1)return ((q+128)>>8)*256;
 return q;
}
struct Program{''').replace('trim(i==4?margin():lrintf(1024*pk.ctx.x[i]),inputW)','trim(alter(i,i==4?margin():lrintf(1024*pk.ctx.x[i])),inputW)').replace('trim(qv[i],inputW)','trim(alter(i,qv[i]),inputW)')
Path('mut.h').write_text(s)
for n in ['newsim','newcheck','verify']:
 s=Path(n+'.cpp').read_text().replace('"gp.h"','"mut.h"').replace('config(atoi(argv[1]));mode=', 'killbits=strtoull(getenv("KILLMASK"),0,16);coarse=strtoull(getenv("COARSE"),0,16);config(atoi(argv[1]));mode=')
 Path('m'+n+'.cpp').write_text(s)
