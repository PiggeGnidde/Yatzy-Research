inline thread_local long long settled[7002]={};
#include "raw.h"
struct Mono{
 int mask[16],clearbit[16],gain[16],L; int H,T,Fan,seed,W[62][16]={};
 void load(string s){ifstream f(s+".net");f>>H>>T>>Fan>>seed;assert(f&&H<=16);
 for(int i=0;i<46+H;i++)for(int j=0;j<H;j++)f>>W[i][j];assert(f);L=0;double g;
 while(L<16 && f>>mask[L]>>clearbit[L]>>g){gain[L]=int(2*g);L++;}
 if(!L){L=1;mask[0]=65535;clearbit[0]=0;gain[0]=2;}}
 int eval(int m,int r,int j,int u,int loops=0)const{
 int x[F],b[16]={},h[16]={};inputs(m,r,j,u,x);
 for(int i=0;i<45;i++)if(x[i])for(int c=0;c<16;c++)b[c]+=x[i]*W[i][c];
 for(int t=0;t<(loops?loops:T);t++){
 int y[16]={};int l=min(t,L-1);
 if(t)for(int i=0;i<H;i++)for(int c=0;c<16;c++)y[c]+=h[i]*W[45+i][c];
 int change=0;for(int c=0;c<H;c++){
 int v=(mask[l]>>c&1)?clamp(((y[c]*gain[l]>>1)+32*b[c]+16)>>5,0,255):(clearbit[l]>>c&1)?0:h[c];
 change|=v^h[c];h[c]=v;}
 if(!change&&t>=L-1){if(loops==7000)settled[t+1]++;break;}if(t==6999&&loops==7000)settled[7001]++;}
 int v=0;for(int c=0;c<H;c++)v+=h[c]*W[45+H][c];return v;}
};
struct Decision{int action,score,next;};
Decision choose(const Mono&p,int m,int r,int j,int k,int raw,int loops=0){
 Decision best={-1,INT_MIN,-1};
 
 for(int l=k?0:32;l<=46;l++){
 if(l==31||(l>=32&&!(m>>(l-32)&1)))continue;
 int u;if(l<31){D d={};for(int c=0;c<5;c++)if(l>>c&1)d[((raw>>(3*c))&7)-1]++;u=idx.at(d)+210*(k-1);}
 else u=ids[j][l-32];
 int v=p.eval(m,r,j,u,loops)+(l>=32?128*score[l-32][j]:0);
 if(v>best.score)best={l,v,u};}
 return best;
}

