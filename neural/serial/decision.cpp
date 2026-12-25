#include "gp.h"
#include "decide.h"
int main(int argc,char**argv){
 beginGame();readV();config(101212);drop=4;readGP("one");int n=atoi(argv[1]);
 double sum=0,sq=0,repeat=0,calls=0;
 #pragma omp parallel for reduction(+:sum,sq,repeat,calls)
 for(int g=0;g<n;g++){
 Program p;p.load("b6.bin");mt19937 rng(481223+g);int m=32767,r=63;double game=0;
 for(int h=0;h<15;h++){int j=roll(0,rng);float t[465]={};teach(m,r,t);p.reset(m,r);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y),best,again;
 int b=decide(p,na,ix,y,best,again);calls++;repeat+=again;
 float opt=-1e9;for(int i=0;i<na;i++)opt=max(opt,t[ix[i]]+y[i]);game+=opt-(t[ix[b]]+y[b]);
 int u=ix[b];if(u<420)j=roll(u%210,rng);else{int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}
 }}sum+=game;sq+=game*game;}
 cout<<n<<" EV "<<V[32767][63]-sum/n<<" SE "<<sqrt((sq/n-pow(sum/n,2))/n)<<" reruns "<<repeat<<" decisions "<<calls<<endl;
}
