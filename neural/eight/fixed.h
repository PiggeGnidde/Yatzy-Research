#include "specialist.h"
#include "expr.h"
int drop=getenv("DROP")?atoi(getenv("DROP")):0;int H,K,N,cycles_nn,sw1[52][64],sw2[64][32],sw3[32];
vector<Expr> ex;
int separate[64][32];bool partial=false;int offset[64],other[32],delta;bool twin=false;
void initfix(){
 ifstream f(getenv("WEIGHTS"));assert(f);
 if(getenv("SYM")){Expr e;while(f>>e.a>>e.b>>e.c>>e.t>>e.u>>e.v>>e.op>>e.y>>e.n)ex.push_back(e);cycles_nn=18000;return;}
 f>>H>>K>>N;assert(H<=64&&K<=32);
 for(int i=0;i<52;i++)for(int j=0;j<H;j++)f>>sw1[i][j];
 for(int i=0;i<H;i++)for(int j=0;j<K;j++)f>>sw2[i][j];
 for(int j=0;j<K;j++)f>>sw3[j];assert(f);
 if(f>>other[0]){
 twin=true;
 for(int k=1;k<K;k++)f>>other[k];
 for(int j=0;j<H;j++)f>>offset[j];f>>delta;assert(f);if(f>>separate[0][0]){partial=true;for(int a=1;a<H*K;a++)f>>separate[a/K][a%K];assert(f);}}
 cycles_nn=(52*H+H*K)*N+9*K;
 if(getenv("REPLAY"))cycles_nn=(4*33*32+32*16)*7+16*9;
 if(getenv("BINARY"))cycles_nn=8*32*(22+11*7)+32*16*7+16*9;
 if(getenv("ROUTE"))cycles_nn=(52*32+32*16)*7+16*9;
}
int estimate(int m,int r,int u,int raw,bool role=false){
 if(!ex.empty()){int x[30];args(m,r,u-420,x);int v=(raw+16)>>5;for(auto e:ex)v+=e.eval(x);return v;}
 int i=u<456?(u-420)/6:u-450,f=i<6?i+1:0,c=f?u%6:0,b=w[m&63],d=r-3*b,g=r-f*c,l=b-f;
 int X[52]={},h[64]={},z[32]={},y=0;
 for(int k=0;k<15;k++)X[k]=128*(m>>k&1);X[15+i]=128;X[30+c]=128;
 int feat[]={r*2,b*8,d*16,g*2,l*8,(g-3*l)*16,128*(g<=0),128*(g>5*l),128*(r==0),128*(r>5*b),__builtin_popcount(m)*8,clamp(g-3*l,-5,5)*32,clamp(d,-5,5)*32,clamp(g-5*l,-6,6)*16,clamp(r-5*b,-6,6)*16,128};
 copy(feat,feat+16,X+36);
 for(int k=0;k<52;k++)if(X[k])for(int j=0;j<H;j++)h[j]+=X[k]*sw1[k][j];
 if(role)for(int j=0;j<H;j++)h[j]+=128*offset[j];
 auto relu=[](int v){return clamp((v+(1<<(N-3)))>>(N-2),0,4095);};
 for(int k=0;k<H;k++)if(h[k]>0)for(int j=0;j<K;j++)z[j]+=min(4096-(1<<drop),((relu(h[k])+((1<<drop)>>1))>>drop)<<drop)*(role&&partial?separate[k][j]:sw2[k][j]);
 for(int j=0;j<K;j++)y+=relu(z[j])*(role?other[j]:sw3[j]);
 return ((3*y+128)>>8)+(role&&delta?estimate(m,r,u,raw):0);
}
