#include "rank.h"
constexpr int N=16;
static double P[32768][64][N];
struct Stat{double ev=0,drop=0,extra=0,changed=0,total=0;};
int main(int argc,char**argv){
 firstcap=8;precision=11;cap=16;samples=5;prepare();Policy p;p.load("12-26-12");p.program(atoi(argv[1]));if(atoi(argv[1])<0)fill(p.code+7,p.code+15,0);double cut=atof(argv[2]);
 int num=argc-3;assert(num<=N);Stat s[N];int modes[N];
 for(int b=0;b<num;b++){P[32767][63][b]=1;modes[b]=atoi(argv[b+3]);if(modes[b])readV();}
 for(int h=15;h>0;--h){
 #pragma omp parallel for schedule(dynamic,1) firstprivate(p)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==h){
 Stat loc[N];
 for(int r=0;r<=63;r++){
 auto pr=P[m][r];bool active=false;
 for(int b=0;b<num;b++)if(pr[b]<=cut)loc[b].drop+=pr[b];else active=true;
 if(!active)continue;
 p.reset(m,r);double mass[462]={},stop[462]={},late[462]={};mass[0]=1;
 for(int k=2;k>=0;k--){
 for(int j=0;j<210;j++){double q=mass[j]/6;mass[j]=0;for(int u:up[j])mass[u]+=q;}
 for(int j=210;j<462;j++)if(mass[j]){
 int hi,u=p.choose(m,r,j,k,hi);if(u<420)mass[u%210]+=mass[j];else {stop[j]+=mass[j];if(!k)late[j]+=mass[j];}mass[j]=0;}}
 for(int j=210;j<462;j++)if(stop[j]){
 PairChoice pair(p,m,j);
 for(int b=0;b<num;b++)if(pr[b]>cut){
 int i=pair.order[0],mode=modes[b];double best=-1e9;
 for(int k=0;k<min(abs(mode),pair.n);k++){int l=pair.order[k];double v=pair.value(l,m,r,j);if(v>best)best=v,i=l;}
 double part=mode<0?late[j]:stop[j];
 if(i!=pair.order[0])loc[b].changed+=part*pr[b];
 for(int t=0;t<2;t++){double q=pr[b]*(t?stop[j]-part:part);if(!q)continue;
 int l=t?pair.order[0]:i,y=score[l][j],z=l<6?max(0,r-y):r;
 loc[b].ev+=q*(y+50*(r&&!z));
 #pragma omp atomic
 P[m^(1<<l)][z][b]+=q;}
 }}}
 #pragma omp critical
 for(int b=0;b<num;b++){s[b].ev+=loc[b].ev;s[b].drop+=loc[b].drop;s[b].extra+=loc[b].extra;s[b].changed+=loc[b].changed;}
 }cerr<<h<<" "<<flush;}
 for(int b=0;b<num;b++){double total=s[b].drop;for(int r=0;r<64;r++)total+=P[0][r][b];assert(abs(total-1)<1e-8);
 cout<<argv[1]<<" "<<argv[3+b]<<" "<<setprecision(13)<<cut<<" "<<s[b].ev<<" "<<s[b].ev+400*s[b].drop<<" "<<s[b].changed<<" "<<s[b].extra<<" "<<total<<endl;}
}
