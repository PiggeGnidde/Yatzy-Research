#include "raw.h"
struct Mono{
 int H,T,Fan,seed,W[62][16]={};
 void load(string s){ifstream f(s+".net");f>>H>>T>>Fan>>seed;assert(f&&H<=16);
 for(int i=0;i<46+H;i++)for(int j=0;j<H;j++)f>>W[i][j];assert(f);}
 int eval(int m,int r,int j,int u,int loops=0)const{
 int x[F],b[16]={},h[16]={};inputs(m,r,j,u,x);
 for(int i=0;i<45;i++)if(x[i])for(int c=0;c<16;c++)b[c]+=x[i]*W[i][c];
 for(int t=0;t<(loops?loops:T);t++){
 int y[16];for(int c=0;c<16;c++)y[c]=32*b[c]+16;
 if(t)for(int i=0;i<H;i++)for(int c=0;c<16;c++)y[c]+=h[i]*W[45+i][c];
 for(int c=0;c<H;c++)h[c]=clamp(y[c]>>5,0,255);}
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
