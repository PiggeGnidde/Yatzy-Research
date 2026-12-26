#include "policy.h"

double P[32768][64];
int main(int argc,char**argv){
 double cutoff=atof(argv[1]);
 firstcap=atoi(argv[5]);precision=atoi(argv[2]);cap=atoi(argv[3]);samples=atoi(argv[4]);prepare();readV();if(fx)initfix();bool nn=getenv("NN");if(nn)loadnet();for(int z=6;z<argc;z++){
 Policy p;p.load("12-26-12");p.calibration();p.program(atoi(argv[z]));p.fast=true;memset(P,0,sizeof P);P[32767][63]=1;
 double fslow=0,fchange=0,fclock=0,fover=0,decisions=0,second=0,slow=0,changes=0,clocksum=0,secondsum=0,over=0,over5=0;long longest=0;double ev=0,drop=0;long cnt=0;
 for(int h=15;h;h--){
 #pragma omp parallel for schedule(dynamic,1) reduction(+:ev,drop,cnt,fslow,fchange,fclock,fover,decisions,second,slow,changes,clocksum,secondsum,over,over5) reduction(max:longest) firstprivate(p)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==h)for(int r=0;r<=63;r++){
 double pr=P[m][r];if(pr<=cutoff){drop+=pr;continue;}
 cnt++;double mass[462]={},out[15][51]={};mass[0]=pr;p.reset(m,r);if(fx)p.intanchor(m,r);float pred[465]={};if(nn)for(int l=420;l<465;l++)if(m&1<<(l<456?(l-420)/6:l-450))pred[l]=predict(m,r,l);if(getenv("ANCHOR"))p.anchor(m,pred);
 for(int k=2;k>=0;k--){
 for(int j=0;j<210;j++){double t=mass[j]/6;mass[j]=0;for(int u:up[j])mass[u]+=t;}
 for(int j=210;j<462;j++)if(mass[j]){
 int hi,u=p.choose(m,r,j,k,hi);
 decisions+=mass[j];clocksum+=mass[j]*p.cycles;
 if(k==2){fslow+=mass[j]*p.slow;fchange+=mass[j]*(u!=p.basechoice);fclock+=mass[j]*p.cycles;fover+=mass[j]*(p.cycles>100000000);longest=max(longest,p.cycles);}
 if(k==1){second+=mass[j];secondsum+=mass[j]*p.cycles;slow+=mass[j]*p.slow;changes+=mass[j]*(u!=p.basechoice);over+=mass[j]*(p.cycles>100000000);over5+=mass[j]*(p.cycles>500000000);longest=max(longest,p.cycles);}
 if(u<420)mass[u%210]+=mass[j];else{int i=fx?p.arow[j]:p.row[j];
 if(nn||getenv("ORACLE")){
 double best=-1e9;
 for(int u=m;u;u&=u-1){int l=__builtin_ctz(u);int pts=score[l][j],nr=l<6?max(0,r-pts):r;double q=nn?pts+pred[ids[j][l]]:pts+50*(r&&!nr)+V[m^(1<<l)][nr];if(q>best)i=l,best=q;}}
 out[i][score[i][j]]+=mass[j];}mass[j]=0;}
 }
 for(int u=m;u;u&=u-1){int i=__builtin_ctz(u);
 for(int y=0;y<=50;y++)if(out[i][y]){int s=i<6?max(0,r-y):r;
 ev+=out[i][y]*(y+50*(r&&!s));
 #pragma omp atomic
 P[m^(1<<i)][s]+=out[i][y];}}
 }
 cerr<<h<<" "<<flush;}
 double total=accumulate(P[0],P[0]+64,drop);assert(abs(total-1)<1e-8);
 cout<<precision<<" "<<cap<<" "<<samples<<" "<<argv[z]<<" "<<setprecision(13)<<cutoff<<" "<<cnt<<" "<<ev<<" "<<ev+drop*400<<" "<<drop<<" "<<total<<" "<<decisions<<" "<<second<<" "<<slow<<" "<<changes<<" "<<over<<" "<<over5<<" "<<clocksum/1e8<<" "<<secondsum/second/1e8<<" "<<longest<<" "<<firstcap<<" "<<fslow<<" "<<fchange<<" "<<fclock/1e8<<" "<<fover<<endl;
 }}

