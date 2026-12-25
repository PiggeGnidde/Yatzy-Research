#include "policy.h"
int main(int argc,char**argv){
 prepare();readV();int n=atoi(argv[1]);precision=11;
 for(int f=2;f<argc;f++){Policy p;p.load(argv[f]);
 for(auto [c,s]:vector<pair<int,int>>{{32,0},{2,36},{3,36},{3,72},{3,216},{3,0},{2,0}}){
 cap=c;samples=s;double sum=0,sq=0,work=0,dec=0,loss[3]={};
 #pragma omp parallel for firstprivate(p) reduction(+:sum,sq,work,dec,loss[:3])
 for(int g=0;g<n;g++){
 mt19937 rng(1100800+g);int m=32767,r=63;double game=0;
 for(int d=0;d<15;d++){int j=roll(0,rng);float t[465]={};teach(m,r,t);p.reset(m,r);
 for(int k=2;k>=0;k--){
 int ix[48],hi;float y[48];int na=actions(m,j,k,ix,y),u=p.choose(m,r,j,k,hi);
 float target=-1e9,got=-1e9;
 for(int i=0;i<na;i++){float v=t[ix[i]]+y[i];target=max(target,v);if(u==ix[i])got=v;}
 if(k==1)work+=p.work,dec++;
 double l=target-got;game+=l;loss[k]+=l;
 if(u>=420){int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=roll(u%210,rng);}
 }sum+=game;sq+=game*game;}
 cout<<setprecision(9)<<argv[f]<<" "<<cap<<" "<<samples<<" "<<n<<" "<<V[32767][63]-sum/n<<" "<<sqrt((sq/n-sum*sum/n/n)/n)<<" "<<work/dec;for(int k=2;k>=0;k--)cout<<" "<<loss[k]/n;cout<<endl;
 }}}
