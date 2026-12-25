#include "policy.h"
int main(){prepare();precision=11;firstcap=8;cap=16;samples=5;Policy p;p.load("12-26-12");p.program(0);
int n=42000;vector<int> s(n*15*4);
#pragma omp parallel for firstprivate(p)
for(int g=0;g<n;g++){mt19937 rng(957900+g);int m=32767,r=63;
for(int d=0;d<15;d++){int j=roll(0,rng),hi;p.reset(m,r);
for(int k=2;k>=0;k--){int u=p.choose(m,r,j,k,hi);
if(u>=420){int i=p.row[j],l=(g*15+d)*4;s[l]=m;s[l+1]=r;s[l+2]=j;s[l+3]=i;
if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=roll(u%210,rng);}
}}
fwrite(s.data(),4,s.size(),stdout);fwrite(score,1,sizeof score,stdout);fwrite(ids,1,sizeof ids,stdout);}
