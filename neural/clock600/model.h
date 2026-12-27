#include "teach.h"
#include "raw.h"
struct Model{
 int enc,H,K,A[81][64]{},B[64][16]{},C[16]{};
 int gate[16][3]{},extra=0;void load(string file){
 ifstream f(file);f>>enc>>H>>K;assert(f&&H<=64&&K==16);
 extra=file.substr(file.find_last_of("/")+1)[0]=='g'?16:0;for(int i=0;i<65+extra;i++)for(int j=0;j<H;j++)f>>A[i][j];
 for(int j=0;j<H;j++)for(auto &x:B[j])f>>x;
 for(auto &x:C)f>>x;for(int i=0;i<extra;i++)for(auto &a:gate[i])f>>a;assert(f);}
 int pre[64],feat[81],last[64],lastz[16];int value(Bits u){
 int h[64],z[16]={};copy(A[64],A[64]+H,h);
 if(enc){Bits r=u&2097151;
 for(int f=0;f<6;f++)r|=((1ULL<<((u>>(21+3*f))&7))-1)<<(21+4*f);
 r|=(u>>39&1)<<45;if(u>>44&1)r|=1ULL<<(46+((u>>40)&15));
 if(enc==2){if((u>>44&1)&&(u>>40&15)<6)r|=((1ULL<<min(4,int(u>>45)))-1)<<(21+4*(u>>40&15));u=r|(Bits((u>>45)==5)<<61);}else u=r|((u>>45)<<61);}
 for(int i=0;i<64;i++)feat[i]=u>>i&1;feat[64]=1;for(int i=0;i<extra;i++)feat[65+i]=gate[i][2]>>(((u>>gate[i][0]&1)<<1)|(u>>gate[i][1]&1))&1;
 for(int i=0;i<extra;i++)if(gate[i][2]>>(((u>>gate[i][0]&1)<<1)|(u>>gate[i][1]&1))&1)for(int j=0;j<H;j++)h[j]+=A[i+65][j];
 for(;u;u&=u-1){auto a=A[__builtin_ctzll(u)];for(int j=0;j<H;j++)h[j]+=a[j];}
 copy(h,h+H,pre);for(int j=0;j<H;j++)if(h[j]>0)for(int k=0;k<K;k++)z[k]+=h[j]*B[j][k];
 for(int j=0;j<H;j++)last[j]=max(0,h[j]);copy(z,z+16,lastz);int v=0;for(int k=0;k<K;k++)v+=max(0,z[k])*C[k];return v;}
};

