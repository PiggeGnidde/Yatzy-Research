#include "features.h"
int main(){beginGame();readV();readGP("four");config(101212);drop=4;Program p;mt19937 gen(2312);
for(int game=0;game<3500;game++){
 int m=32767,r=63;
 for(int h=0;h<15;h++){
 float t[465];teach(m,r,t);p.reset(m,r);int j=roll(0,gen);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=0;
 for(int i=0;i<n;i++){
 int u=ix[i],a[64];int16_t d[256];p.start(u,d,a);
 if(t[u]+y[i]>t[ix[best]]+y[best])best=i;
 if(true){float row[66];for(int c=0;c<64;c++)row[c]=a[c]/1024.f;row[64]=t[u]-origin(u)-wild(bits(m,r,u))/1024.f;row[65]=t[u]+y[i];fwrite(row,4,66,stdout);}
 }
 float mark[66]={};mark[65]=-9999;fwrite(mark,4,66,stdout);int u=ix[best];if(u<420)j=roll(u%210,gen);else{int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-int(y[best]));m^=1<<i;break;}
 }} }}
