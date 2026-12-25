#include "duo.h"
struct Obs{int a[16],y[16];};
int main(int argc,char**argv){
 setup();readV();Duo p;p.load(argv[1]);int n=atoi(argv[2]);vector<vector<Obs>> games(n);
 #pragma omp parallel for firstprivate(p)
 for(int g=0;g<n;g++){
 mt19937 rng(801000+g);int m=32767,r=63;double loss=0;float t[O]={},v[O]={};
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 Obs obs{};fill(obs.a,obs.a+16,-10000000);
 for(int i=0;i<na;i++){
 int u=ix[i],a=p.value(bits(m,r,u));v[u]=a/512.f;
 int row=u<420?0:u<456?1+(u-420)/6:u-449;
 a+=512*y[i];
 if(a>obs.a[row])obs.a[row]=a,obs.y[row]=lround(512*(t[u]+y[i]));}
 games[g].push_back(obs);
 int u=pick(m,j,k,v,t,&loss,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }}
 vector<Obs> data;for(auto&g:games)data.insert(data.end(),g.begin(),g.end());
 int b[16]={};
 for(int pass=0;pass<4;pass++){
 for(int i=1;i<16;i++){
 long changes[33]={};
 for(auto &o:data){
 if(o.a[i]<-1000000)continue;
 int winner=-1,high=-20000000;
 for(int k=0;k<16;k++)if(k!=i&&o.a[k]+b[k]>high)winner=k,high=o.a[k]+b[k];
 if(high<-1000000)continue;
 int z=high-o.a[i]+(i>winner);
 int idx=max(0,(z+512+31)/32);
 if(idx<33)changes[idx]+=o.y[i]-o.y[winner];
 }
 long gain=0,best=LONG_MIN;
 for(int k=0;k<33;k++){
 gain+=changes[k];int step=k-16;long v=gain-long(step)*step*n/64;
 if(v>best)best=v,b[i]=32*step;}
 }
 }
 cout<<argv[1]<<" ";for(int j=1;j<=15;j++)cout<<b[j]<<" ";cout<<endl;
}
