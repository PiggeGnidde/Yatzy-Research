#include "raw.h"
int main(){setup();readV();mt19937 gen(82016);
for(int g=0;g<5200;g++){
 int m=32767,r=63;
 for(int h=0;h<15;h++){float t[465];teach(m,r,t);int j=roll(0,gen);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=0;
 for(int i=1;i<n;i++)if(t[ix[i]]+y[i]>t[ix[best]]+y[best])best=i;
 if(n>1){
 double w[48];for(int i=0;i<n;i++)w[i]=i==best?0:.05+exp((t[ix[i]]+y[i]-t[ix[best]]-y[best])/3);
 int alt=discrete_distribution<int>(w,w+n)(gen);
 for(int z:{best,alt}){int x[F];inputs(m,r,j,ix[z],x);float rec[F+1];copy(x,x+F,rec);rec[F]=t[ix[z]];fwrite(rec,sizeof(float),F+1,stdout);}}
 int u=ix[best];if(u<420)j=roll(u%210,gen);else{int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-int(y[best]));m^=1<<i;break;}
 }} }}

