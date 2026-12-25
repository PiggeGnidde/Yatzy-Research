#include "policy.h"
int main(){prepare();precision=11;cap=16;samples=5;Policy p;p.load("12-26-12");readV();
for(int k:{2,1})for(int c:{0,1,3}){firstcap=8;p.program(c);long low=30000000;
for(int m=1;m<=32767;m++)if(__builtin_popcount(m)<=3||m==32767){
p.reset(m,63);
for(int j=210;j<462;j++){int hi;int u=p.choose(m,63,j,k,hi);
if(!p.slow||p.cycles>=low||p.basechoice==u)continue;
float t[465]={};teach(m,63,t);
if(u>=420||p.basechoice>=420||t[u]<t[p.basechoice]+.1)continue;
low=p.cycles;
cout<<k<<" "<<c<<" "<<m<<" "<<j<<" "<<u<<" "<<p.basechoice<<" "<<low<<" "<<p.branch<<" "<<p.work<<" "<<t[u]-t[p.basechoice]<<endl;
}}}}
