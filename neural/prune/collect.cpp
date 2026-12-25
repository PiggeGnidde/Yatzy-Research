#include "policy.h"
struct Action{int u,v,t;};
int main(int argc,char**argv){
 prepare();readV();Policy p;p.load("12-12-12");int n=atoi(argv[1]);vector<vector<Action>> games(n);
 #pragma omp parallel for firstprivate(p)
 for(int g=0;g<n;g++){
 mt19937 rng(6311000+g);int m=32767,r=63;double loss=0;float t[O]={},v[O]={};
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 games[g].push_back({m,r,na});
 for(int i=0;i<na;i++){
 int u=ix[i],a=p.val(m,r,u);v[u]=a/512.f;
 games[g].push_back({u,a+int(512*y[i]),int(lround(512*(t[u]+y[i])))});}
 int u=pick(m,j,k,v,t,&loss,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }}
 for(auto&g:games)fwrite(g.data(),sizeof(Action),g.size(),stdout);
}
