#include "game.h"
namespace {
struct Solver {
 double dp[32768][64]={};
 int id[1<<18]={}, key[462], size=0;
 int up[210][6], down[462][5]={}, point[15][252];
 int digit[5]={};
 void generate(int left,int start,int pos,int code){
   if(left){
     for(int face=start;face<=6;++face){
       digit[pos]=face;
       generate(left-1,face,pos+1,code+(1<<(3*face-3)));
     }
   }else{
     if(pos==5)for(int j=0;j<15;++j)point[j][size-210]=value(j,digit);
     key[size]=code; id[code]=size++;
   }
 }
 // Expected payoff if keeping exactly the specified submultiset.
 void collapse(double *w){
   for(int i=209;i>=0;--i){
     auto r=up[i];
     w[i]=((w[r[0]]+w[r[1]])+(w[r[2]]+w[r[3]])+(w[r[4]]+w[r[5]]))*(1./6);
   }
 }
 // Best payoff over all submultisets including the hand itself.
 void expand(double *w){
   for(int i=1;i<462;++i){
     auto r=down[i];
     w[i]=std::max(std::max(w[i],w[r[0]]),std::max(std::max(w[r[1]],w[r[2]]),std::max(w[r[3]],w[r[4]])));
   }
 }
 void terminal(int mask,int s,double *w){
   std::fill(w+210,w+462,-1.);
   int initial=mask;
   while(mask){
     int j=__builtin_ctz(mask);
     auto score=point[j];
     auto next=dp[initial^(1<<j)];
     if(j>=6){
       double v=next[s];
       for(int i=0;i<252;++i)w[i+210]=std::max(w[i+210],v+score[i]);
     }else{
       for(int i=0;i<252;++i)w[i+210]=std::max(w[i+210],next[std::min(s+score[i],63)]+score[i]);
     }
     mask&=mask-1;
   }
 }
 Solver(){
   for(int n=0;n<=5;++n)generate(n,1,0,0);
   for(int i=0;i<size;++i){
     int k=0;
     for(int f=0;f<6;f++){
       int unit=1<<(3*f);
       if(i<210)up[i][f]=id[key[i]+unit];
       if((key[i]/unit)&7)down[i][k++]=id[key[i]-unit];
     }
   }
   dp[0][63]=50;
   double w[462];
   for(int mask=1;mask<32768;++mask){
     int remaining=0;
     for(int i=0;i<6;++i)if(mask>>i&1)remaining+=5*(i+1);
     int first=std::max(0,62-remaining),last=std::min(63,105-remaining);
     for(int s=first;s<=last;++s){
       terminal(mask,s,w);
       collapse(w);expand(w);
       collapse(w);expand(w);
       collapse(w);
       dp[mask][s]=w[0];
     }
     std::fill(dp[mask],dp[mask]+first,dp[mask][first]);
   }
 }
 int action(int mask,int s,const int*d,int left){
   s=std::min(63,s);
   int codes[32]={};
   for(int i=0;i<5;i++)codes[1<<i]=1<<(3*d[i]-3);
   for(int i=1;i<32;++i)codes[i]=codes[i&(i-1)]+codes[i&-i];
   int h=id[codes[31]]-210;
   double best=-1;
   int answer=-1;
   for(int bits=mask;bits;bits&=bits-1){
     int j=__builtin_ctz(bits);
     int p=point[j][h];
     double v=p+dp[mask^(1<<j)][j<6?std::min(63,s+p):s];
     if(v>best)best=v,answer=j;
   }
   if(left){
     double w[462];
     terminal(mask,s,w);
     collapse(w);
     if(left==2)expand(w),collapse(w);
     for(int k=1;k<32;++k){
       double v=w[id[codes[31^k]]];
       if(v>best+1e-10)best=v,answer=k+32;
     }
   }
   return answer;
 }
};
}
int act(int mask,int s,const int*d,int left){
 static Solver solver;
 return solver.action(mask,s,d,left);
}
