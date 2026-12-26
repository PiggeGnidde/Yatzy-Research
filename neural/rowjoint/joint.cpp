#include "policy.h"
struct Obs{unsigned x;float loss[7],time[7];};
int main(int argc,char**argv){
 precision=11;firstcap=8;cap=16;samples=atoi(argv[2]);prepare();readV();int n=atoi(argv[1]);Policy p;p.load("12-26-12");p.fast=true;p.program(15);loadnet();auto orig=p;vector<vector<Obs>> games(n);double loss[3]={},write=0;
 #pragma omp parallel for firstprivate(p) reduction(+:loss[:3],write)
 for(int g=0;g<n;g++){
 mt19937 rng(591100+g);int m=32767,r=63;
 for(int d=0;d<15;d++){int j=roll(0,rng);float t[465]={};teach(m,r,t);p.reset(m,r);float pred[465]={};
 for(int l=420;l<465;l++)if(m&1<<(l<456?(l-420)/6:l-450))pred[l]=predict(m,r,l);
 p.anchor(m,pred);
 for(int k=2;k>=0;k--){
 int ix[48],hi;float y[48];int na=actions(m,j,k,ix,y),u=p.choose(m,r,j,k,hi);
 if(u>=420)u=ids[j][p.arow[j]];float target=-1e9,got=-1e9,wt=-1e9;
 for(int i=0;i<na;i++){float v=t[ix[i]]+y[i];target=max(target,v);if(u==ix[i])got=v;if(ix[i]>=420)wt=max(wt,v);}
 loss[k]+=target-got;if(u>=420)write+=wt-got;
 if(k){
 int h=__builtin_popcount(m),high=-1,second=-1,lead=-1;
 for(int l:legal[j]){int z=p.v[l+210*(k-1)];if(z>high)second=high,high=z,lead=l;else second=max(second,z);}
 Obs o{};o.x=m|(r<<15)|((k==2)<<21)|(len[lead]<<22)|(int(high>=1024)<<25)|(int(high>=1008)<<26);
 for(int a=0;a<7;a++){
 fill(p.code+7,p.code+15,a);int value,v=p.choose(m,r,j,k,value);
 if(v>=420)v=ids[j][p.arow[j]];o.time[a]=p.cycles/1e8;o.loss[a]=target-(v>=420?t[v]+score[p.arow[j]][j]:t[v]);}
 games[g].push_back(o);copy(orig.code,orig.code+15,p.code);}
 if(u>=420){int i=u<456?(u-420)/6:u-450;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=roll(u%210,rng);}
 }}
 for(auto&g:games)fwrite(g.data(),sizeof(Obs),g.size(),stdout);
 cerr<<loss[2]/n<<" "<<loss[1]/n<<" "<<loss[0]/n<<" "<<write/n<<endl;}

