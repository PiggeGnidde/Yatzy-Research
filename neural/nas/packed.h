#ifndef HEADER
#define HEADER "C.h"
#endif
#include HEADER
struct Packed{
 int active[64],count=0,J,K;
 float wa[64][32],wb[32][32],wc[32];
 float offset[32];
 Ctx ctx;
 void loadFile(const char *file){
  ifstream f(file,ios::binary);
  auto read=[&](){int u=f.get();if(u<0)throw runtime_error("Incomplete file");return u;};
  int fmt=read(),s=fmt>>5,p=3+((fmt>>3)&1),q=3+((fmt>>4)&1);J=read();K=read();
  if((fmt&7)!=HEADER[0]-'A'||s>2||J>32||K>32)throw runtime_error("Check model family and dimensions");
  count=0;for(int u=0;u<8;u++){int v=read();for(int bit=0;bit<8;bit++)if((v>>bit)&1)active[count++]=8*u+bit;}
  unsigned stream=0;int left=0;
  auto weight=[&](int n){
   if(left<n){stream|=read()<<left;left+=8;}
   int i=stream% (1<<n);stream>>=n;left-=n;
   constexpr float grids[][8]={{0,1,2.5,5,9,15,25,43},{0,1,2,4,8,16,32,64},{0,.75f,1.75f,3.5f,6,10,16,30}};
   constexpr float tri[][4]={{0,3,9,25},{0,2,8,32},{0,2.5f,7,19}};
   float v=n==4?grids[s][i%8]:tri[s][i%4];
   return i>>(n-1)?-v/16:v/16;
  };
  for(int i=0;i<count;i++)for(int j=0;j<J;j++)wa[i][j]=weight(p);
  for(int j=0;j<J;j++)for(int k=0;k<K;k++)wb[j][k]=weight(q);
  for(int k=0;k<K;k++)wc[k]=weight(4);
  if(f.peek()!=EOF)throw runtime_error("Unexpected extra bytes");
 }
 void reset(int m,int r){
  ctx.initC(m,r);fill(offset,offset+J,0.f);
  for(int i=0;i<count&&active[i]<15;i++)for(int j=0;j<J;j++)offset[j]+=wa[i][j]*ctx.x[active[i]];
 }
 float value(int ix){
  float x[64],y[32],z[32]={};copy(offset,offset+J,y);ctx.input(ix,x);
  for(int i=0;i<count;i++)if(active[i]>=15)for(int j=0;j<J;j++)y[j]+=x[active[i]]*wa[i][j];
  auto act=[](float v){
   if constexpr(HEADER[0]=='A'||HEADER[0]=='D')return max(v,v*.0625f);
   return .53125f*v+.46875f*sqrtf(v*v+(HEADER[0]=='B'?.25f:.0625f));};
  for(int j=0;j<J;j++){float t=act(y[j]);for(int k=0;k<K;k++)z[k]+=t*wb[j][k];}
  float val=0;for(int k=0;k<K;k++)val+=act(z[k])*wc[k];
  if(HEADER[0]!='A'&&HEADER[0]!='D'&&ix>=420){
   constexpr float mid[]={6,10,9,12,7.5f,10,12.5f,17.5f,0};
   val-=ix<456?3*((ix-420)/6+1):mid[ix-456];}
  return val;
 }
};
