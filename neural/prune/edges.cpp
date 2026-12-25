#include "policy.h"
int main(){
 precision=11;prepare();readV();Policy p;p.load("12-12-12");int N=3200;
 struct Edge{int i,h;};vector<Edge> edges;for(int i=0;i<81;i++)for(int h=0;h<64;h++)if(p.keep.A[i][h])edges.push_back({i,h});
 int M=edges.size();long loss[2000]={},changes[2000]={};assert(M<2000);
 #pragma omp parallel for reduction(+:loss[:2000],changes[:2000]) firstprivate(p)
 for(int g=0;g<N;g++){
 mt19937 rng(957000+g);int m=32767,r=63;double total=0;float t[O]={},v[O]={};
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 int high[2000]={},best[2000],top=-1,win=-1,tr[48];
 for(int i=0;i<na;i++){
 int u=ix[i],a=p.val(m,r,u);v[u]=a/512.f;a+=512*y[i];
 tr[i]=lround(512*(t[u]+y[i]));if(quant(a)>top)top=quant(a),win=i;
 Model &net=u<420?p.keep:p.write;
 if(quant(a)+320<top)continue;
 for(int e=0;e<M;e++){
 auto [b,h]=edges[e];int z=a;
 if(net.feat[b]){
 int delta=max(0,net.pre[h]-net.A[b][h])-net.last[h];
 if(delta)for(int l:{0,2,3,4,6,8,11})z+=net.C[l]*(max(0,net.lastz[l]+delta*net.B[h][l])-max(0,net.lastz[l]));}
 if(quant(z)+1>high[e])high[e]=quant(z)+1,best[e]=i;}}
 for(int e=0;e<M;e++)if(best[e]!=win){loss[e]+=tr[win]-tr[best[e]];changes[e]++;}
 int u=pick(m,j,k,v,t,&total,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }}
 for(int e=0;e<M;e++)cout<<edges[e].i<<" "<<edges[e].h<<" "<<loss[e]/(512.*N)<<" "<<changes[e]<<endl;}
