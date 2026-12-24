#include "core.h"
const int M=32767;
static double f[32768][33][48];
bool reach[512][33];
int low[64];
void init(){
 setup();
 reach[0][0]=1;
 for(int m=1;m<512;m++){
 int j=__builtin_ctz(m)+6;
 for(int i=0;i<252;i++)for(int x=target[j]-pts[j][i];x<=32;x++)reach[m][x]|=reach[m&(m-1)][x-target[j]+pts[j][i]];
 }
 for(int m=0;m<64;m++){int t=0;for(int j=0;j<6;j++)if(!(m>>j&1))t+=target[j];low[m]=max(0,42-t);}
}
template<int W> __attribute__((noinline)) void eval(int m,int delta,int hi,double floor0,double roll){
 alignas(64) double d[462][W];
 const int lo=hi+1-W;
 for(int i=210;i<462;i++)for(int a=0;a<W;a++)d[i][a]=floor0;
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);
 for(int i=0;i<252;i++){
 int cost=target[j]-pts[j][i];
 int next=j<6?delta:max(0,delta-cost);
 int shift=cost+next-delta;
 if(shift>hi)continue;
 auto w=f[m^(1<<j)][next];auto out=d[i+210];
 if(shift<=lo){
 for(int a=0;a<W;a++)out[a]=max(out[a],w[a+lo-shift]);}
 else{
 for(int a=shift-lo;a<W;a++)out[a]=max(out[a],w[a+lo-shift]);}
 }}
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){
 int *c=child[i];for(int l=0;l<W;l++)d[i][l]=(d[c[0]][l]+d[c[1]][l]+d[c[2]][l]+d[c[3]][l]+d[c[4]][l]+d[c[5]][l])*(1./6);
 }
 if(r<2){for(int i=0;i<210;i++)
 for(int l=0;l<W;l++)d[i][l]-=roll;
 for(int i=0;i<210;i++)for(int j:child[i])for(int l=0;l<W;l++)d[j][l]=max(d[j][l],d[i][l]);
 }
 }
 for(int l=max(0,-lo);l<W;l++)f[m][delta][l+lo]=d[0][l]-roll;
}
double solve(int goal,double R,int mode){
 int D=max(0,332-goal),hi=min(42,374-goal);
 double roll=mode==0?0:1;
 for(int a=0;a<=D;a++)for(int b=0;b<=hi;b++)f[0][a][b]=R;
 for(int size=1;size<=15;size++){
 #pragma omp parallel for schedule(dynamic,4)
 for(int m=1;m<=M;m++)if(__builtin_popcount(m)==size){
 double floor0=mode==2?1-size:0;
 for(int a=0;a<=D;a++){
 if(a&&!reach[(M^m)>>6][D-a])continue;
 int n=hi-(a?low[m&63]:0)+1;
 #define CASE(W) if(n<=W)eval<W>(m,a,hi,floor0,roll);else
 CASE(1) CASE(8) CASE(16) CASE(24) CASE(32) CASE(40) eval<48>(m,a,hi,floor0,roll);
 }}
 }
 return f[M][D][hi];
}
int main(int argc,char**argv){
 init();int g=atoi(argv[1]),m=atoi(argv[2]);
 for(int a=3;a<argc;a++){
 double r=atof(argv[a]);auto t=clock();auto x=solve(g,r,m);
 cout<<setprecision(15)<<g<<" "<<m<<" "<<r<<" "<<x<<" cpu "<<(clock()-t)/1e6<<endl;}
}
