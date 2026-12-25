#include "search.h"
double P[32768][64];
int main(int argc,char**argv){
 prepare();double cutoff=atof(argv[1]);
 int depth=atoi(argv[2]),limit=atoi(argv[3]);for(int z=4;z<argc;z++){
 Duo p;p.load(argv[z]);memset(P,0,sizeof P);P[32767][63]=1;
 double ev=0,drop=0;long cnt=0;
 for(int h=15;h;h--){
 #pragma omp parallel for schedule(dynamic,1) reduction(+:ev,drop,cnt) firstprivate(p)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==h)for(int r=0;r<=63;r++){
 double pr=P[m][r];if(pr<=cutoff){drop+=pr;continue;}
 cnt++;L v[465],stop[462];int row[462],best[462];double mass[462]={},out[15][51]={};mass[0]=pr;
 plan(p,m,r,1,5,v,stop,row);
 int raw[210];for(int j=0;j<210;j++)raw[j]=p.value(bits(m,r,j));
 for(int k=2;k>=0;k--){
 for(int j=0;j<210;j++){double t=mass[j]/6;mass[j]=0;for(int u:up[j])mass[u]+=t;}
 if(k==1){
 for(int j=210;j<462;j++)if(mass[j]){
 int cand[32]={},n=0;
 for(int u:legal[j]){
 int i=n;while(i>0&&raw[cand[i-1]]<raw[u]){cand[i]=cand[i-1];--i;}
 cand[i]=u;n=min(n+1,limit);}
 int u=cand[0];
 for(int i=1;i<n;i++)if(v[cand[i]]>v[u]||(v[cand[i]]==v[u]&&cand[i]<u))u=cand[i];
 if(v[u]>=stop[j])mass[u]+=mass[j],mass[j]=0;}
 }else if(k){L *q=v+210*(k-1);
 for(int j=0;j<462;j++){int u=j<210?j:0;
 for(int i:dn[j])if(i!=j){int a=best[i];if(q[a]>q[u]||(q[a]==q[u]&&a<u))u=a;}
 best[j]=u;if(j>=210&&q[u]>=stop[j])mass[u]+=mass[j],mass[j]=0;}}
 for(int j=210;j<462;j++){int i=row[j];out[i][score[i][j]]+=mass[j];mass[j]=0;}
 }
 for(int u=m;u;u&=u-1){int i=__builtin_ctz(u);
 for(int y=0;y<=50;y++)if(out[i][y]){int s=i<6?max(0,r-y):r;
 ev+=out[i][y]*(y+50*(r&&!s));
 #pragma omp atomic
 P[m^(1<<i)][s]+=out[i][y];}}
 }
 cerr<<h<<" "<<flush;}
 double total=accumulate(P[0],P[0]+64,drop);assert(abs(total-1)<1e-8);
 cout<<depth<<" "<<limit<<" "<<argv[z]<<" "<<setprecision(13)<<cutoff<<" "<<cnt<<" "<<ev<<" "<<ev+drop*400<<" "<<drop<<" "<<total<<endl;
 }}
