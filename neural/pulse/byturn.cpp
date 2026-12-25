#include "policy.h"
double P[32768][64];
int main(int argc,char**argv){setup();readV();double cutoff=atof(argv[1]);for(int z=2;z<argc;z++){load(argv[z]);memset(P,0,sizeof P);P[32767][63]=1;
 double ev=0,drop=0;long cnt=0;
 for(int h=15;h;h--){
 double gap=0,live=0;
 #pragma omp parallel for schedule(dynamic,1) reduction(+:ev,drop,cnt,gap,live)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==h)for(int r=0;r<=63;r++){
 double pr=P[m][r];if(pr<=cutoff){drop+=pr;continue;}
 cnt++;double mass[462]={},out[15][51]={};mass[0]=pr;
 for(int k=2;k>=0;k--){
 for(int j=0;j<210;j++){double t=mass[j]/6;mass[j]=0;for(int u:up[j])mass[u]+=t;}
 for(int j=210;j<462;j++)if(mass[j]){
 int u=play(m,r,j,k);if(u<210)mass[u]+=mass[j];else out[u-210][score[u-210][j]]+=mass[j];mass[j]=0;}
 }
 for(int u=m;u;u&=u-1){int i=__builtin_ctz(u);
 for(int y=0;y<=50;y++)if(out[i][y]){int s=i<6?max(0,r-y):r;
 live+=out[i][y];gap+=out[i][y]*(V[m][r]-V[m^(1<<i)][s]-y-50*(r&&!s));ev+=out[i][y]*(y+50*(r&&!s));
 #pragma omp atomic
 P[m^(1<<i)][s]+=out[i][y];}}
 }
 cout<<16-h<<" "<<setprecision(12)<<live<<" "<<gap<<endl;}
 double total=accumulate(P[0],P[0]+64,drop);assert(abs(total-1)<1e-8);
 cout<<argv[z]<<" "<<setprecision(13)<<cutoff<<" "<<cnt<<" "<<ev<<" "<<ev+drop*400<<" "<<drop<<" "<<total<<endl;
 }}
