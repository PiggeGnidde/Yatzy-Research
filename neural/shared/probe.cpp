#include "policy.h"
int main(){precision=11;cap=16;firstcap=8;samples=216;prepare();readV();Policy p;p.load("12-26-12");
for(int m:{4176,4114,16384,1,2}){p.reset(m,63);float t[465];teach(m,63,t);
for(int j=210;j<462;j++){
 int k=m>4000&&m<5000?2:1,hi;int u=p.choose(m,63,j,k,hi);
 if(k==2&&j!=453)continue;if(k==1&&!(p.slow&&p.work>=216&&p.cycles<15000000))continue;
 cout<<m<<" "<<j<<" "<<p.work<<" "<<p.cycles<<" ";
 for(int id:{j,p.basechoice,u}){if(id>=420&&id!=j)cout<<"write"<<id;else{int l=id==j?j:id%210;for(int f=0;f<6;f++)cout<<string(a[l][f],49+f);}cout<<" ";}
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=0;
 for(int i=1;i<n;i++)if(t[ix[i]]+y[i]>t[ix[best]]+y[best])best=i;
 cout<<p.basechoice<<" "<<u<<" "<<ix[best]<<" "<<t[u]-t[p.basechoice]<<endl;break;}}}
