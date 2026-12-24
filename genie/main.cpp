#include "base.h"
#include "gen.h"
#include "init.h"
static unsigned char act[32768][64][3][252];
for(int size=1;size<=15;size++){
#pragma omp parallel for schedule(dynamic,4)
for(int m=1;m<32768;m++)if(__builtin_popcount(m)==size){
 int upper=0;for(int j=0;j<6;j++)if(m>>j&1)upper+=target[j];
 for(int b=0;b<64;b++)if(ok[63^(m&63)][b]){
 double d[462]={};int row[252],k[2][462];
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);auto w=V[m^(1<<j)];
 for(int i=0;i<252;i++){int p=pts[j][i];double v=p+w[j<6?min(63,b+p):b];if(z==m||v>d[i+210])d[i+210]=v,row[i]=j;}
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=d[j];d[i]=s/6;}
 if(r<2){iota(k[r],k[r]+462,0);for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j]+1e-12)d[j]=d[i],k[r][j]=k[r][i];}
 }
 auto &A=act[m][b];
 for(int i=0;i<252;i++){
 A[0][i]=row[i];for(int r=1;r<3;r++)A[r][i]=min(210,k[r-1][210+i]);
 }
}}}
#pragma omp parallel for schedule(static)
for(int block=0;block<10;block++){
 mt19937 rng(20261224+block);uniform_int_distribution<int>die(0,5);
 ofstream out("sim"+to_string(block));
 for(int n=0;n<100000;n++){
 int m=32767,b=0,t=0,handslog[15][4];
 for(int u=0;u<15;u++){
 auto &A=act[m][b];int h=0;
 for(int r=2;r>=0;r--){
 while(h<210)h=child[h][die(rng)];
 handslog[u][r+1]=h;
 if(r&&A[r][h-210]<210)h=A[r][h-210];
 }
 int j=A[0][h-210],p=pts[j][h-210];handslog[u][0]=j;
 t+=p;if(j<6)b=min(63,b+p);m^=1<<j;
 }
 int h[15];for(int i=0;i<15;i++)h[i]=handslog[i][1]-210;
 Solver sol;int gg=sol.go(h);t+=b==63?50:0;assert(gg>=t);
 out<<t<<" "<<gg<<" "<<(b==63);for(int i=0;i<15;i++)out<<" "<<h[i];out<<"\n";
 }
 cerr<<block<<endl;
}
}
