#include "gp.h"
// Counterfactual reruns on the same positions, following the small model.
int main(int argc,char**argv){
 beginGame();readV();config(101212);drop=4;readGP("one");
 int n=atoi(argv[1]);double diff[6]={},sq[6]={},visits[6]={},swaps[6]={},base=0;
 int band[]={0,32,64,128,256,10000000};
 #pragma omp parallel for reduction(+:diff[:6],sq[:6],visits[:6],swaps[:6],base)
 for(int g=0;g<n;g++){
 Program p;p.load("b6.bin");mt19937 rng(8820+g);int m=32767,r=63;double game[6]={};
 for(int h=0;h<15;h++){int j=roll(0,rng);float t[465]={};teach(m,r,t);p.reset(m,r);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y),best[2]={},gap=0;
 float opt=-1e9;
 for(int u=0;u<2;u++){
 mode=1-u;int hi=-10000000,nxt=hi;
 for(int i=0;i<na;i++){
 int v=p.value(ix[i])+int(y[i])*1024;opt=max(opt,t[ix[i]]+y[i]);
 if(v>hi){nxt=hi;hi=v;best[u]=i;}else nxt=max(nxt,v);}
 if(!u)gap=hi-nxt;
 }
 auto val=[&](int i){return t[ix[i]]+y[i];};base+=opt-val(best[0]);
 for(int b=0;b<6;b++)if(gap<=band[b]){visits[b]++;swaps[b]+=best[0]!=best[1];game[b]+=val(best[1])-val(best[0]);}
 int u=ix[best[0]];if(u<420)j=roll(u%210,rng);else{int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}
 }}
 for(int b=0;b<6;b++){diff[b]+=game[b];sq[b]+=game[b]*game[b];}}
 cout<<"games "<<n<<" baseLoss "<<base/n<<endl;
 for(int b=0;b<6;b++)cout<<band[b]<<" "<<visits[b]/n<<" "<<swaps[b]/n<<" "<<diff[b]/n<<" "<<sqrt(max(0.,(sq[b]/n-pow(diff[b]/n,2))/n))<<endl;
}
