from pathlib import Path
s=Path('gp.h').read_text().replace('struct Program{','''inline int clocks(int c){return c?32-__builtin_clz(abs(c)/2):1;}
struct Program{
 int ticks,extra[64]={};''').replace('int qv[64];','ticks=143+31416;int qv[64];').replace('if(features)features','if(q)ticks+=extra[i];if(features)features').replace('z[k]+=t*B[j][k];','{z[k]+=t*B[j][k];if(t)ticks+=clocks(B[j][k])-1;}').replace('v+=trim(activate((z[k]+32)>>6),secondW)*C[k];','{int h=trim(activate((z[k]+32)>>6),secondW);v+=h*C[k];if(h)ticks+=clocks(C[k])-1;}')
Path('clock.h').write_text(s)
