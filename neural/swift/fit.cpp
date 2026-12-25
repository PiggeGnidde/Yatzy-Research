#include "bonus.h"
struct Obs{int m,r,ix[16],v[16],t[16];};
int main(int argc,char**argv){
 setup();readV();Duo p;p.load("jbase");int n=atoi(argv[1]);vector<vector<Obs>> games(n);
 #pragma omp parallel for firstprivate(p)
 for(int g=0;g<n;g++){
 mt19937 rng(3081000+g);int m=32767,r=63;double loss=0;float t[O]={},v[O]={};
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 Obs obs{};obs.m=m;obs.r=r;fill(obs.v,obs.v+16,-10000000);
 for(int i=0;i<na;i++){
 int u=ix[i],a=p.value(bits(m,r,u));v[u]=a/512.f;
 int row=u<420?0:u<456?1+(u-420)/6:u-449;
 a+=512*y[i];
 if(a>obs.v[row])obs.v[row]=a,obs.ix[row]=u,obs.t[row]=lround(512*(t[u]+y[i]));}
 games[g].push_back(obs);
 int u=pick(m,j,k,v,t,&loss,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }}
 for(int b:{2,4,8}){bins=b;
 vector<Obs> data;for(auto&g:games)data.insert(data.end(),g.begin(),g.end());
 for(auto&o:data)for(int i=0;i<16;i++){
 int a=o.ix[i]-420;o.ix[i]=a<0||a>=36?288:a*8+bucket(o.m,o.r,a/6,a%6);}
 int bias[289]={};
 for(int pass=0;pass<5;pass++)for(int i=1;i<=6;i++){
 long changes[288][129]={};
 for(auto &o:data){
 if(o.v[i]<-1000000)continue;
 int winner=-1,high=-20000000;
 for(int k=0;k<16;k++)if(k!=i&&o.v[k]+bias[o.ix[k]]>high)winner=k,high=o.v[k]+bias[o.ix[k]];
 if(high<-1000000)continue;
 int z=high-o.v[i]+(i>winner);
 int idx=max(0,(z+4096+63)/64);
 if(idx<129)changes[o.ix[i]][idx]+=o.t[i]-o.t[winner];}
 for(int u=(i-1)*48;u<i*48;u++){
 long gain=0,best=LONG_MIN;
 for(int k=0;k<129;k++){
 gain+=changes[u][k];int step=k-64;long v=gain-long(step)*step*n/1024;
 if(v>best)best=v,bias[u]=64*step;}}
 }
 ofstream f("b"+to_string(b));f<<b<<endl;for(int i=0;i<36;i++){for(int k=0;k<b;k++)f<<bias[8*i+k]<<" ";f<<endl;}
 }}
