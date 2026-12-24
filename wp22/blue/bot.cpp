#include "game.h"
namespace blue {
using namespace std;
constexpr int H=462, F=210;
int code[H], dice[H][5], id[1<<18], n=0, plusOne[F][6], parent[H][6], score[H][15];
alignas(64) double V[32768][96];
void gen(int k,int a,int c){
 if(!k){
   id[c]=n; code[n++]=c;
   return;
 }
 for(int i=a;i<=6;++i)gen(k-1,i,c+(1<<(3*i-3)));
}
void tables(){
 for(int k=0;k<=5;k++)gen(k,1,0);
 for(int i=0;i<H;i++){
   int m=0;
   for(int a=0;a<6;a++){
     int b=1<<(3*a), f=(code[i]/b)&7;
     if(i<F)plusOne[i][a]=id[code[i]+b];
     if(f)parent[i][++parent[i][0]]=id[code[i]-b];
     for(int r=0;r<f;r++)dice[i][m++]=a+1;
   }
   if(i>=F)for(int j=0;j<15;j++)score[i][j]=value(j,dice[i]);
 }
}
template<int W> struct Work {
 alignas(64) double x[H][W];
 void average(int stop=0){
   for(int i=F-1;i>=stop;i--){
     auto p=plusOne[i];
     for(int t=0;t<W;t++)
       x[i][t]=((x[p[0]][t]+x[p[1]][t])+(x[p[2]][t]+x[p[3]][t])+(x[p[4]][t]+x[p[5]][t]))*(1.0/6);
   }
 }
 void expand(){
   for(int i=1;i<H;i++){
     auto p=parent[i];
     for(int l=1;l<=p[0];l++)
       for(int t=0;t<W;t++)
         x[i][t]=max(x[i][t],x[p[l]][t]);
   }
 }
 void fill(int mask,int u){
   for(int i=F;i<H;i++){
     for(int t=0;t<W;t++)x[i][t]=-1;
     for(int m=mask;m;m&=m-1){
       int j=__builtin_ctz(m), v=score[i][j];
       const double* y=V[mask^(1<<j)]+u+(j<6?v:0);
       for(int t=0;t<W;t++)x[i][t]=max(x[i][t],y[t]+v);
     }
   }
 }
};
bool init(){
 tables();
 for(int t=63;t<96;t++) V[0][t]=50;
 Work<64> w;
 for(int m=1;m<32768;m++){
   w.fill(m,0);
   w.average(); w.expand();
   w.average(); w.expand();
   w.average();
   for(int t=0;t<96;t++)V[m][t]=w.x[0][min(t,63)];
 }
 return true;
}
int choose(int mask,int u,const int*d,int r){
 static bool ready=init();
 u=min(u,63);
 int c=0;
 for(int k=0;k<5;k++)c+=1<<(3*d[k]-3);
 int i=id[c],result=0;
 double best=-1;
 for(int m=mask;m;m&=m-1){
   int j=__builtin_ctz(m),v=score[i][j];
   double z=V[mask^(1<<j)][u+(j<6?v:0)]+v;
   if(z>best)best=z,result=j;
 }
 if(r){
   Work<1> w;
   w.fill(mask,u);
   if(r==2){w.average(); w.expand();}
   w.average();
   int codes[32]={c};
   for(int k=1;k<=31;k++){
     codes[k]=codes[k&(k-1)]-(1<<(3*d[__builtin_ctz(k)]-3));
     double z=w.x[id[codes[k]]][0];
     if(z>best)best=z,result=32+k;
   }
 }
 return result;
}
}
int act(int mask,int u,const int*d,int r){return blue::choose(mask,u,d,r);}
