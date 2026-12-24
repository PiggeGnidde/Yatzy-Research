#include "base.h"
int rows[]={9,11,12,13,14};
const int M=32,H=160;
double W[M][M][2*H+1],ev[M];
struct Move{int j,p;double pr;};
vector<Move> moves[M];
int bits(int m){return __builtin_popcount(m);}
double play(int m,int t,int d,bool build=false){
 double v[462]={}; int who[252],k[2][462];
 for(int u=m;u;u&=u-1){
 int j=__builtin_ctz(u),next=m^(1<<j);
 for(int i=0;i<252;i++){
 int p=pts[rows[j]][i];
 double x=build?p+ev[next]:1-W[t][next][H+clamp(-d-p,-H,H)];
 if(u==m||x>v[210+i]+1e-13)v[210+i]=x,who[i]=j;
 }}
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=v[j];v[i]=s/6;}
 if(r<2){if(build)iota(k[r],k[r]+462,0);for(int i=0;i<210;i++)for(int j:child[i])if(v[i]>v[j]+1e-13){v[j]=v[i];if(build)k[r][j]=k[r][i];}}
 }
 if(build){
 double pr[462]={};pr[0]=1;
 for(int r=2;r>=0;r--){
 for(int i=0;i<210;i++){double a=pr[i]/6;pr[i]=0;for(int j:child[i])pr[j]+=a;}
 if(r)for(int i=210;i<462;i++)if(k[r-1][i]!=i){pr[k[r-1][i]]+=pr[i];pr[i]=0;}
 }
 double a[5][51]={};
 for(int h=0;h<252;h++)a[who[h]][pts[rows[who[h]]][h]]+=pr[h+210];
 double check=0;
 for(int j=0;j<5;j++)for(int p=0;p<=50;p++)if(a[j][p]){moves[m].push_back({j,p,a[j][p]});check+=a[j][p]*(p+ev[m^(1<<j)]);}
 assert(abs(check-v[0])<1e-8);
 }
 return v[0];
}
#include "init.h"
for(int r=1;r<512;r++)if(bits(r)==5){
int idx=0;for(int j=0;j<9;j++)if(r>>j&1)rows[idx++]=6+j;
for(auto &u:moves)u.clear();
for(int m=1;m<M;m++)ev[m]=play(m,0,0,true);
for(int d=-H;d<=H;d++)W[0][0][H+d]=(d>0)+.5*(d==0);
cout<<setprecision(11);
for(int mode=0;mode<1;mode++)for(int sw=0;sw<=5;sw++){
 for(int k=1;k<=5;k++)for(int b=1;b>=0;b--){
 #pragma omp parallel for schedule(dynamic)
 for(int m=1;m<M;m++)if(bits(m)==k)for(int t=0;t<M;t++)if(bits(t)==k-b){
 int lo=20,hi=20;
int caps[]={12,22,18,24,15,20,28,30,50};
for(int j=0;j<5;j++){
 if(!(m>>j&1))lo+=caps[rows[j]-6];
 if(!(t>>j&1))hi+=caps[rows[j]-6];
}
swap(lo,hi);
for(int d=-min(H,lo);d<=min(H,hi);d++){
 double v=0;
 if(k<=sw||mode==1-b)v=play(m,t,d);
 else for(auto [j,p,prob]:moves[m])v+=prob*(1-W[t][m^(1<<j)][H+clamp(-d-p,-H,H)]);
 W[m][t][H+d]=v;
 if(d>-min(H,lo))assert(v>=W[m][t][H+d-1]-1e-8);
 }
 }}
 for(int d=-20;d<=20;d+=20)cout<<r<<","<<sw<<","<<d<<","<<W[31][31][H+d]<<'\n';
}
}
}
