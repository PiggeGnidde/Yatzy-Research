#include "policy.h"
int main(){precision=11;prepare();readV();Policy p;p.load("12-12-12");long losses[65]={};int N=4500;
#pragma omp parallel for reduction(+:losses[:65]) firstprivate(p)
for(int g=0;g<N;g++){
 mt19937 rng(777000+g);int m=32767,r=63;double loss=0;float t[O]={},v[O]={};
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 int high[65],best[65];fill(high,high+65,-1);int opt=-1000000;
 for(int i=0;i<na;i++){
 int u=ix[i],a=p.val(m,r,u);v[u]=a/512.f;a+=512*y[i];
 int truth=lround(512*(t[u]+y[i]));opt=max(opt,truth);
 Model &net=u<420?p.keep:p.write;
 for(int h=0;h<=64;h++){
 int z=a;
 if(h<64&&net.last[h])for(int l=0;l<16;l++)if(net.C[l])z+=net.C[l]*(max(0,net.lastz[l]-net.last[h]*net.B[h][l])-max(0,net.lastz[l]));
 if(quant(z)>high[h])high[h]=quant(z),best[h]=truth;}}
 for(int h=0;h<=64;h++)losses[h]+=opt-best[h];
 int u=pick(m,j,k,v,t,&loss,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }}
 for(int i=0;i<64;i++){int n=0;for(auto &a:p.keep.A)n+=a[i]!=0;if(n)cout<<i<<" "<<n<<" "<<(losses[i]-losses[64])/(512.*N)<<endl;}}
