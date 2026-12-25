#include "policy.h"
#include <immintrin.h>
using B=__m512i;
B in[I],labels[OZ],valid[OZ];
struct Rec{unsigned short m,r,j,k,u,row;};
vector<Rec> dataSet;mt19937 rng;
int randn(int n){return rng()%n;}
void sample(){
 uint64_t f[I+2*OZ][8]={};
 for(int s=0;s<512;s++){
 auto [m,r,j,k,u,row]=dataSet[randn(dataSet.size())];auto x=raw(m,r,j,k);
 auto set=[&](int i,int b){if(b)f[i][s/64]|=1ull<<(s%64);};
 for(int i=0;i<I;i++)set(i,x>>i&1);
 for(int i=0;i<6;i++){set(I+i,a[u][i]);set(I+OZ+i,k&&a[j][i]);}
 for(int i=0;i<15;i++){set(I+6+i,row==i);set(I+6+OZ+i,row<15&&(m>>i&1));}}
 memcpy(in,f,sizeof in);memcpy(labels,f+I,sizeof labels);memcpy(valid,f+I+OZ,sizeof valid);
}
inline B mux(B s,B a,B b){return _mm512_ternarylogic_epi64(s,a,b,0xca);}
int loss(const Net&n){
 B v[I+N],w[N];memcpy(v,in,sizeof in);memset(v+I,0,sizeof w);
 for(int t=0;t<steps;t++){int l=0;for(auto g:n.g){
 B x=v[g.x],y=v[g.y],z=v[g.z];
 auto pair=[&](int k){int a=g.t>>k&3;return a==0?_mm512_setzero_si512():a==1?~x:a==2?x:_mm512_set1_epi64(-1);};
 w[l++]=mux(z,mux(y,pair(6),pair(4)),mux(y,pair(2),pair(0)));}memcpy(v+I,w,sizeof w);}
 int e=0;B seen=_mm512_setzero_si512();
 auto count=[](B x){return _mm512_reduce_add_epi64(_mm512_popcnt_epi64(x));};
 for(int i=0;i<OZ;i++){B b=v[n.out[i]]&valid[i],goal=labels[i]&valid[i];
 if(i<6)e+=3*count(b^goal);
 else{e+=count(b&~goal)+4*count(goal&~b)+5*count(goal&(~b|seen));seen|=b;}}
 return e;
}
int main(int argc,char**argv){
 setup();steps=atoi(argv[1]);rng.seed(atoi(argv[2]));
 ifstream f("train.dat",ios::binary);Rec r;while(f.read((char*)&r,sizeof r))dataSet.push_back(r);
 Net n;for(auto&g:n.g)g={randn(I+N),randn(I+N),randn(I+N),randn(256)};
 for(int&i:n.out)i=I+randn(N);
 int best=0;
 for(int it=0;it<atoi(argv[3]);it++){
 if(it%60==0){sample();best=loss(n);}
 Net b=n;for(int l=1+randn(4);l;l--){
 if(randn(10)==0)b.out[randn(OZ)]=I+randn(N);
 else{auto&g=b.g[randn(N)];switch(randn(5)){case 0:g.x=randn(I+N);break;case 1:g.y=randn(I+N);break;case 2:g.z=randn(I+N);break;case 3:g.t=randn(256);break;default:g.t^=1<<randn(8);}}}
 int e=loss(b);if(e<=best)n=b,best=e;
 if(it%10000==0)cerr<<it<<" "<<best<<endl;}
 cout<<steps<<endl;for(auto g:n.g)cout<<g.x<<" "<<g.y<<" "<<g.z<<" "<<g.t<<"\n";for(int i:n.out)cout<<i<<" ";cout<<endl;
}
