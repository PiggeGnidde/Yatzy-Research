#include "gp.h"
// Samples of Bellman play, shuffled by game and turn, stored as candidate groups
struct Row{int16_t x[I];float base,t;};
int main(int argc,char**argv){
 beginGame();readV();Program p;p.load(argv[1]);
 FILE *out=fopen(argv[2],"wb");mt19937 rng(18540);
 State s[15000];auto file=fopen("data","rb");
 for(int g=0;g<atoi(argv[3]);g++){
 if(g%15000==0)fread(s,sizeof(State),15000,file);
 auto [m,r,pad]=s[g%15000];float t[O]={};teach(m,r,t);p.reset(m,r);int j=roll(0,rng);
 for(int k=2;k>=0;k--){int ix[48];float y[48];int n=actions(m,j,k,ix,y);Row batch[48];int best=0;
 for(int i=0;i<n;i++){auto &a=batch[i];a.base=p.start(ix[i],a.x)/1024.f+y[i];a.t=t[ix[i]]+y[i];if(a.t>batch[best].t)best=i;}
 if(n>1){fputc(n,out);fwrite(batch,sizeof(Row),n,out);}
 if(ix[best]>=420)break;j=roll(ix[best]%210,rng);
 }}
 fclose(out);}
