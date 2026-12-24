#include "packed.h"
extern Packed proto; thread_local Packed pk; Packed proto;
struct Fast{
 float v[480];
 void forward(int m,int r){
 pk.reset(m,r);
 constexpr int B=8;
 alignas(64) float A[64][32]={},W2[32][32]={};
 // Compact channels padded with zeros only for the vectorized evaluator
 for(int i=0;i<pk.count;i++) if(pk.active[i]>=15)copy(pk.wa[i],pk.wa[i]+pk.J,A[pk.active[i]]);
 for(int i=0;i<pk.J;i++)copy(pk.wb[i],pk.wb[i]+pk.K,W2[i]);
 for(int z=0;z<O;z+=B){
 alignas(64) float x[B][64],y[B][32],u[B][32]={};
 for(int h=0;h<B;h++){pk.ctx.input(min(O-1,z+h),x[h]);copy(pk.offset,pk.offset+32,y[h]);}
 for(int i=15;i<64;i++){
 #pragma GCC unroll 8
 for(int h=0;h<B;h++){
 #pragma omp simd
 for(int j=0;j<32;j++)y[h][j]+=A[i][j]*x[h][i];}}
 auto act=[](float v){
 if constexpr(HEADER[0]=='A'||HEADER[0]=='D')return max(v,v*.0625f);
 return .53125f*v+.46875f*sqrtf(v*v+(HEADER[0]=='B'?.25f:.0625f));};
 for(int h=0;h<B;h++){
 #pragma omp simd
 for(int i=0;i<32;i++)y[h][i]=act(y[h][i]);}
 for(int j=0;j<pk.J;j++){
 #pragma GCC unroll 8
 for(int h=0;h<B;h++){
 #pragma omp simd
 for(int k=0;k<32;k++)u[h][k]+=y[h][j]*W2[j][k];}}
 for(int h=0;h<B;h++){
 #pragma omp simd
 for(int k=0;k<32;k++)u[h][k]=act(u[h][k])*pk.wc[k];
 float val=0;for(int k=0;k<pk.K;k++)val+=u[h][k];
 int ix=z+h;
 if(HEADER[0]!='A'&&HEADER[0]!='D'&&ix>=420&&ix<O){
 constexpr float mid[]={6,10,9,12,7.5f,10,12.5f,17.5f,0};
 val-=ix<456?3*((ix-420)/6+1):mid[ix-456];}
 v[ix]=val;
 }
 }}
};
