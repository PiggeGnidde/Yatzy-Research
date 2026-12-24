#include <immintrin.h>
// All 465 decisions in parallel, one bit of the register per decision.
using Vec=__m512i;
inline Vec mux(Vec s,Vec t,Vec f){return _mm512_ternarylogic_epi64(s,t,f,0xca);}
inline Vec three(Vec x,Vec y,Vec z,unsigned t){
 auto l=[=](int j){int b=(t>>j)&3;
 return b==0?_mm512_setzero_si512():b==1?~x:b==2?x:_mm512_set1_epi64(-1);};
 return mux(z,mux(y,l(6),l(4)),mux(y,l(2),l(0)));
}
inline void batch(int m,int r,int* out){
 alignas(64) uint64_t in[64][8]={};
 for(int i=0;i<465;i++){
 auto f=bits(m,r,i);out[i]=priorQ(m,r,i);
 for(int j=0;j<64;j++)in[j][i>>6]|=((f>>j)&1)<<(i&63);}
 Vec z[584],n[520];
 for(int j=0;j<64;j++)z[j]=_mm512_load_si512(in[j]);
 for(int j=0;j<nr;j++)z[64+j]=_mm512_setzero_si512();
 for(int k=0;k<steps;k++){
 for(int i=0;i<nr;i++){
 auto g=rules[i];auto x=z[g.a],y=z[g.b],v=z[g.c];
 auto lo=three(x,y,v,g.lut);
 n[i]=feedback?mux(z[64+(i^1)],three(x,y,v,g.lut>>8),lo):lo;
 }
 memcpy(z+64,n,nr*sizeof(Vec));}
 alignas(64) int scorev[480]={};
 for(int i=0;i<nr;i++){
 auto g=rules[i];if(!g.step)continue;
 alignas(64) uint16_t masks[32];_mm512_store_si512(masks,n[i]);
 Vec plus=_mm512_set1_epi32(g.step);
 for(int j=0;j<30;j++){auto ptr=scorev+j*16;Vec a=_mm512_load_si512(ptr);_mm512_store_si512(ptr,_mm512_mask_add_epi32(a,masks[j],a,plus));}}
 for(int i=0;i<465;i++)out[i]+=scorev[i];
}
