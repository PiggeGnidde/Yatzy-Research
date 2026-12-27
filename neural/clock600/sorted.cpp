#include "sorted.h"
int main(int argc,char**argv){
 precision=11;samples=5;prepare();readV();
 int n=atoi(argv[1]);string mode=argv[2];int start=atoi(argv[3]);
 Policy p;configure(p,mode);
 double loss=0,sq=0;
 #pragma omp parallel for reduction(+:loss,sq) firstprivate(p)
 for(int g=0;g<n;g++){
 mt19937 gen(9381190+g),rng(721632+g);int m=32767,r=63,tickets=start;double game=0;
 for(int i=0;i<15;i++){float t[465];teach(m,r,t);p.reset(m,r);int j=roll(0,gen);
 for(int k=2;k>=0;k--){int hi;
 if(k==2)p.choose(m,r,j,k,hi);
 int u=decide(p,j,k,tickets,hi,rng),ix[48];float y[48],b=-1e9,q=-1e9;int nn=actions(m,j,k,ix,y);
 for(int h=0;h<nn;h++){b=max(b,t[ix[h]]+y[h]);if(ix[h]==u)q=t[u]+y[h];}
 assert(q>-1e8);game+=b-q;
 if(u<420)j=roll(u%210,gen);else{int l=p.row[j];m^=1<<l;if(l<6)r=max(0,r-score[l][j]);break;}
 }}loss+=game;sq+=game*game;}
 cout<<mode<<" "<<start<<" "<<n<<" "<<loss/n<<" "<<sqrt((sq-loss*loss/n)/n/(n-1))<<endl;}
