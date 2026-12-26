#include "policy.h"
int main(int argc,char**argv){
 precision=11;firstcap=8;cap=16;samples=5;prepare();readV();initfix();Policy p;p.load("12-26-12");p.program(20);p.fast=true;
 double loss=0,sq=0,by[3]={};int n=atoi(argv[1]);
 #pragma omp parallel for reduction(+:loss,sq,by[:3]) firstprivate(p)
 for(int g=0;g<n;g++){
 mt19937 gen(229900+g);int m=32767,r=63;double game=0;
 for(int i=0;i<15;i++){float t[465];teach(m,r,t);p.reset(m,r);p.intanchor(m,r);int j=roll(0,gen);
 for(int k=2;k>=0;k--){int hi,u=p.choose(m,r,j,k,hi),ix[48];float y[48],b=-1e9,q=-1e9;int nn=actions(m,j,k,ix,y);
 for(int h=0;h<nn;h++){b=max(b,t[ix[h]]+y[h]);if(ix[h]==u)q=t[u]+y[h];}
 assert(q>-1e8);by[k]+=b-q;game+=b-q;
 if(u<420)j=roll(u%210,gen);else{int l=p.arow[j];m^=1<<l;if(l<6)r=max(0,r-score[l][j]);break;}
 }}loss+=game;sq+=game*game;}
 cout<<getenv("WEIGHTS")<<" "<<n<<" "<<loss/n<<" "<<sqrt((sq-loss*loss/n)/n/(n-1))<<" "<<by[2]/n<<" "<<by[1]/n<<" "<<by[0]/n<<endl;
}
