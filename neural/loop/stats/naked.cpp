#include "gp.h"
struct Pair{Bits x,y;float gap,teacher;};
int main(){
 beginGame();readV(); State s[15000];auto file=fopen("data","rb");mt19937 rng(3081);
 for(int g=0;g<120000;g++){
 if(g%15000==0&&fread(s,sizeof(State),15000,file)!=15000)abort();
 auto [m,r,pad]=s[g%15000];float t[O]={};teach(m,r,t);int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=0;
 for(int i=1;i<n;i++)if(t[ix[i]]+y[i]>t[ix[best]]+y[best])best=i;
 if(n>1){
 int b=rng()%n;if(rng()%2)for(int z=0;z<6;z++){
 int a=rng()%n;if(a!=best&&(b==best||t[ix[a]]+y[a]>t[ix[b]]+y[b]))b=a;}
 if(b==best)b=(b+1)%n;
 Pair out{bits(m,r,ix[best]),bits(m,r,ix[b]),y[best]-y[b]+(priorQ(m,r,ix[best])-priorQ(m,r,ix[b]))/1024.f,t[ix[best]]+y[best]-t[ix[b]]-y[b]};
 fwrite(&out,sizeof(out),1,stdout);}
 if(ix[best]>=420)break;j=roll(ix[best]%210,rng);}
 }}
