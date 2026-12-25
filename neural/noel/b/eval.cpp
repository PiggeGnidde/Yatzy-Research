#include "policy.h"
int main(int argc,char**argv){
 setup();readV();int n=atoi(argv[1]);budget=atoi(argv[2]);
 for(int z=3;z<argc;z++){
 load(argv[z]);double sum=0,sq=0,cycles=0,raw=0,l[3]={};
 #pragma omp parallel for reduction(+:cycles,sum,sq,raw,l[:3])
 for(int g=0;g<n;g++){
 mt19937 rng(21000000+g);int m=32767,r=63;double gap=0;
 for(int d=0;d<15;d++){int j=roll(0,rng);float t[465]={};teach(m,r,t);
 for(int k=2;k>=0;k--){
 int u=play(m,r,j,k);cycles+=used*6+4;int ix[48];float y[48],b=-1e8;int na=actions(m,j,k,ix,y);
 for(int i=0;i<na;i++)b=max(b,t[ix[i]]+y[i]);
 float v=u<210?t[210*(k-1)+u]:t[ids[j][u-210]]+score[u-210][j];
 gap+=b-v;l[k]+=b-v;
 if(u<210)j=roll(u,rng);else{int i=u-210;raw+=score[i][j];if(i<6){int s=max(0,r-score[i][j]);raw+=50*(r&&!s);r=s;}m^=1<<i;break;}
 }}sum+=gap;sq+=gap*gap;}
 printf("%s %d %d %.5f %.5f %.5f %.5f %.5f %.5f\n",argv[z],budget,n,V[32767][63]-sum/n,sqrt((sq/n-sum*sum/n/n)/n),raw/n,l[2]/n,l[1]/n,l[0]/n);cout<<"cycles/game "<<cycles/n<<endl;
 }}
