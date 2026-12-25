#include "clock.h"
int main(){
 beginGame();config(101212);drop=4;mode=2;readGP("three");
 Program base;base.load("b6.bin");
 for(int i=0;i<64;i++)for(int j=0;j<23;j++)base.extra[i]+=(clocks(base.A[i][j])-1)*21;
 int copies[462][210]={};
 for(int j=210;j<462;j++)for(int u:legal[j]){
 int n=1;for(int f=0;f<6;f++){int b=1;for(int l=1;l<=a[u][f];l++)b=b*(a[j][f]+1-l)/l;n*=b;}copies[j][u]=n;}
 double fixed=0,adaptive=0,parallel=0;int decisions=0;
 const int games=2500;
 #pragma omp parallel for copyin(mode) reduction(+:fixed,adaptive,parallel,decisions)
 for(int g=0;g<games;g++){
 Program p=base;mt19937 rng(627610+g);int m=32767,r=63;
 for(int h=0;h<15;h++){int j=roll(0,rng);p.reset(m,r);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y),best=-1000000,b=-1,count=0;
 decisions++;fixed+=2*h;parallel+=2*h;adaptive+=2*h;
 for(int i=0;i<na;i++){
 int u=ix[i],val=p.value(u)+1024*y[i],c=u<420?copies[j][u%210]:1;
 count+=c;adaptive+=p.ticks*c;fixed+=220055*c;parallel+=31559*c;
 if(val>best)best=val,b=u;}
 assert(count==(k?31:0)+15-h);
 if(b<420)j=roll(b%210,rng);else{int i=b<456?(b-420)/6:b-450;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}
 }}}
 cout<<setprecision(12)<<games<<" games "<<decisions<<" decisions\n";
 cout<<"mean cycles per decision plus0 "<<parallel/decisions<<" plus1 "<<fixed/decisions<<" plus3 "<<adaptive/decisions<<"\n";
}
