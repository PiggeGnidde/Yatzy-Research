from pathlib import Path as P
for name in ['first','polish']:
 s=P(name+'.cpp').read_text().replace('Model p;', 'Model p,base;int task;').replace('p.load(argv[1]);','task=atoi(argv[4]);base.load(argv[5]);p.load(argv[1]);').replace('data.push_back(a);','if(((a.x>>44&1)==task)||((a.y>>44&1)==task))data.push_back(a);')
 s=s.replace('int v=p.value(u);','bool use=(u>>44&1)==task; int v=use?p.value(u):base.value(u);').replace('=p.feat[j];','=use&&p.feat[j];').replace('=p.last[j];','=use?p.last[j]:0;').replace('=p.lastz[k];','=use?p.lastz[k]:0;')
 s=s.replace('if(!w)continue;', 'if(!w&&j<46&&pass>=2)continue;').replace('atof(argv[3])*((w+s==0)-(w==0))','atof(argv[3])*((w+s==ref)-(w==ref))')
 s=s.replace('float best=0;', 'int ref=base.'+('A' if name=='first' else 'B')+'[j][k];float best=0;')
 if name=='first':
  s=s.replace('atof(argv[3])*','((j>=46&&j<=63)?0:atof(argv[3]))*')
 s=s.replace('int j=0;j<p.H;j++)h[j][t]=p.pre[j]', 'int j=0;j<p.H;j++)h[j][t]=use?p.pre[j]:0')
 P('t'+name+'.cpp').write_text(s)
for n in ['eval','exact','verify']:
 s=P(n+'.cpp').read_text().replace('Model p;', 'Duo p;').replace('#include "model.h"', '#include "duo.h"')
 P('t'+n+'.cpp').write_text(s)
