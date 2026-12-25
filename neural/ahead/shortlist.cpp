#include "search.h"
int main(int argc,char**argv){
 prepare();readV();int n=atoi(argv[1]);Duo p;p.load(argv[2]);
 for(int cap:{1,2,3,5,32}){
 double sum=0,sq=0,work=0,dec=0,loss[3]={};int trials[]={7776,1296,216,36,6};
 #pragma omp parallel for firstprivate(p) reduction(+:sum,sq,work,dec,loss[:3])
 for(int g=0;g<n;g++){
 mt19937 rng(1100800+g);int m=32767,r=63;double game=0;
 for(int d=0;d<15;d++){int j=roll(0,rng);float t[465]={};teach(m,r,t);L v[465],stop[462];int row[462];plan(p,m,r,1,5,v,stop,row);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y),best=-1;float target=-1e9;L hi=-(1LL<<60);
 vector<pair<int,int>> ranked;
 for(int i=0;i<na;i++){
 int u=ix[i];target=max(target,t[u]+y[i]);
 if(k==1&&u<420){ranked.push_back({-p.value(bits(m,r,u)),u});continue;}
 L z=v[u]+scale*512*int(y[i]);
 if(z>hi)best=i,hi=z;}
 if(k==1){
 dec++;sort(ranked.begin(),ranked.end());
 for(int z=0;z<min(int(ranked.size()),cap);z++){int u=ranked[z].second;
 work+=trials[len[u]];
 if(v[u]>hi||(v[u]==hi&&u<ix[best]))hi=v[u],best=find(ix,ix+na,u)-ix;
 }}
 int u=ix[best];double l=target-(t[u]+y[best]);game+=l;loss[k]+=l;
 if(u>=420){int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=roll(u%210,rng);}
 }sum+=game;sq+=game*game;}
 cout<<setprecision(9)<<cap<<" "<<n<<" "<<V[32767][63]-sum/n<<" "<<sqrt((sq/n-sum*sum/n/n)/n)<<" "<<work/dec;for(int k=2;k>=0;k--)cout<<" "<<loss[k]/n;cout<<endl;
 }}
