#include "model.h"
int main(){setup();readV();Mono p;p.load("best2");mt19937 gen(92817);
for(int g=0;g<6000;g++){
 int m=32767,r=63;
 for(int h=0;h<15;h++){float t[465];teach(m,r,t);int j=roll(0,gen);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y);
 float q[48],v[48];int a[48],b[48];
 for(int i=0;i<n;i++){a[i]=b[i]=i;q[i]=t[ix[i]]+y[i];v[i]=p.eval(m,r,j,ix[i])/128.f+y[i];}
 sort(a,a+n,[&](int i,int l){return q[i]>q[l];});
 sort(b,b+n,[&](int i,int l){return v[i]>v[l];});
 if(n>1)for(int z=0;z<8;z++){
 int i=z<4?a[z%n]:b[(z-4)%n];int x[F];inputs(m,r,j,ix[i],x);float rec[F+2];copy(x,x+F,rec);rec[F]=t[ix[i]];rec[F+1]=y[i];fwrite(rec,sizeof(float),F+2,stdout);}
 int u=ix[(gen()%2?a:b)[0]];if(u<420)j=roll(u%210,gen);else{int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}
 }} }}
