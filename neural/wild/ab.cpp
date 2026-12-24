#include "gp.h"
int main(){beginGame();readV();prec=5;width=12;readGP("q5-209-6");
#pragma omp parallel for schedule(dynamic)
 for(int test=0;test<14;test++){
 Program p;p.load("b6.bin");
 if(test<10){int j[]={57,62,58,61,44,63,48,20,45,52};fill(p.A[j[test]],p.A[j[test]]+32,0);}
 if(test==10)for(int j:{57,62})fill(p.A[j],p.A[j]+32,0);
 if(test==11)for(int j:{58,61})fill(p.A[j],p.A[j]+32,0);
 if(test==12)for(int j:{48,20})fill(p.A[j],p.A[j]+32,0);
 FILE *file=fopen("data","rb");mt19937 rng(18540);double regret=0;
 State s[15000];fread(s,sizeof(State),15000,file);fclose(file);
 for(int g=0;g<15000;g++){auto [m,r,pad]=s[g];float t[465]={};teach(m,r,t);p.reset(m,r);int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48],q[48];int n=actions(m,j,k,ix,y),best=0,u=0;
 for(int i=0;i<n;i++){q[i]=p.value(ix[i])/1024.f+y[i];if(q[i]>q[u])u=i;if(t[ix[i]]+y[i]>t[ix[best]]+y[best])best=i;}
 regret+=t[ix[best]]+y[best]-t[ix[u]]-y[u];if(ix[best]>=420)break;j=roll(ix[best]%210,rng);}
 }
 printf("%d %.5f\n",test,regret/1000);fflush(stdout);
 }}
