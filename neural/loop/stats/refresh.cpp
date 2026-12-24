#include "gp.h"
struct Pair{Bits x,y;float gap,teacher;};
int main(int argc,char**argv){
 beginGame();readV();readGP(argv[3]);prec=atoi(argv[1]);width=prec+7;Program p;p.load("b6.bin");
 State s[15000];auto file=fopen("data","rb");mt19937 rng(629618);
 for(int g=0;g<atoi(argv[2]);g++){
 if(g%15000==0&&fread(s,sizeof(State),15000,file)!=15000)abort();
 auto [m,r,pad]=s[g%15000];float t[O]={};teach(m,r,t);p.reset(m,r);int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48],q[48];int n=actions(m,j,k,ix,y),best=0,u=0;
 for(int i=0;i<n;i++){q[i]=(circuit(bits(m,r,ix[i]))+priorQ(m,r,ix[i]))/1024.f+y[i];if(q[i]>q[u])u=i;if(t[ix[i]]+y[i]>t[ix[best]]+y[best])best=i;}
 if(n>1){int b=best;if(b==u){b=u==0?1:0;for(int i=0;i<n;i++)if(i!=u&&q[i]>q[b])b=i;}
 Pair out{bits(m,r,ix[u]),bits(m,r,ix[b]),q[u]-q[b],t[ix[u]]+y[u]-t[ix[b]]-y[b]};
 if(out.gap<6.0)fwrite(&out,sizeof(out),1,stdout);}
 if(ix[best]>=420)break;j=roll(ix[best]%210,rng);}
 }}
