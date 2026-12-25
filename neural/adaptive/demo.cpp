#include "policy.h"
int main(){prepare();precision=11;cap=8;samples=36;readV();Policy p;p.load("12-26-12");
for(int m:{32767,16384,23}){p.reset(m,63);float t[465]={};teach(m,63,t);
for(int j:{217,295,444}){if(j!=(m==32767?295:m==23?444:217)) continue;
auto print=[&](int j){for(int i=0;i<6;i++)cout<<string(a[j][i],char(49+i));};
int hi;int u=p.choose(m,63,j,1,hi);cout<<m<<" ";print(j);for(int v:{p.basechoice,u}){cout<<" "<<v<<" ";if(v<210){print(v);cout<<" "<<p.v[v]<<" "<<p.expected[v]<<" "<<t[v];}}int ix[48];float y[48];int n=actions(m,j,1,ix,y),best=0;for(int a=1;a<n;a++)if(t[ix[a]]+y[a]>t[ix[best]]+y[best])best=a;cout<<" "<<p.cycles<<" optimum "<<ix[best]<<" "<<t[ix[best]]+y[best]<<endl;}}}
