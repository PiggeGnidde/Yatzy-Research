#include "game.h"
#pragma GCC push_options
#pragma GCC target("avx2,fma")
#pragma GCC optimize("O3,fast-math")
namespace {
using namespace std;
using V=float __attribute__((vector_size(32)));
struct Pair {V m,s;};
inline Pair best(Pair a,Pair b){
 auto c=a.m>b.m;
 return {c?a.m:b.m,c?a.s:b.s};
}
alignas(64) float M[32768][80],S[32768][80];
int id[196608],code[462],up[210][6],dn[462][5],n[462],gain[15][462];
struct Choices{int hold[32];int len;} options[462];
void prepare(){
 int k=0;
 for(int l=0;l<=5;l++){
  auto gen=[&](auto &self,int c,int a,int r)->void{
   if(!r){id[c]=k;code[k++]=c;return;}
   for(int i=a;i<6;i++)self(self,c+(1<<(3*i)),i,r-1);
  };
  gen(gen,0,0,l);
 }
 for(int i=0;i<462;i++){
  int d[5],r=0;
  for(int j=0;j<6;j++){
   int t=1<<(3*j);
   if(i<210)up[i][j]=id[code[i]+t];
   if(code[i]&7*t)dn[i][n[i]++]=id[code[i]-t];
   for(int b=(code[i]/t)&7;b--; )d[r++]=j+1;
  }
  if(i>=210){
   for(int j=0;j<15;j++)gain[j][i]=value(j,d);
   for(int h=0;h<210;h++){
    bool ok=true;
    for(int j=0;j<6;j++)if(((code[h]>>(3*j))&7)>((code[i]>>(3*j))&7))ok=false;
    if(ok)options[i].hold[options[i].len++]=h;
   }
  }
 }
}
inline Pair loadpair(int m,int a){
 Pair p;
 memcpy(&p.m,M[m]+a,32);memcpy(&p.s,S[m]+a,32);return p;
}
inline void average(Pair *p){
 for(int i=209;i>=0;i--){
  auto u=up[i];
  Pair t=p[u[0]];
  for(int j=1;j<6;j++){
   auto b=p[u[j]];t.m+=b.m;t.s+=b.s;
  }
  p[i]={t.m*(1.f/6),t.s*(1.f/6)};
 }
}
void solve(){
 prepare();
 for(int i=63;i<80;i++)M[0][i]=50,S[0][i]=2500;
 Pair p[462];
 for(int m=1;m<32768;m++){
  int r=0;
  for(int j=0;j<6;j++)if(m>>j&1)r+=5*(j+1);
  int lo=max(0,62-r),hi=min(63,105-r);
  for(int a=lo;a<=hi;a+=8){
   memset(p+210,0,252*sizeof(Pair));
   for(int g=m;g;g&=g-1){
    int j=__builtin_ctz(g),h=m^(1<<j);
    Pair fixed=loadpair(h,a);
    for(int i=210;i<462;i++){
     int b=gain[j][i];
     Pair x=j<6?loadpair(h,min(63,a+b)):fixed;
     x.s+=(2*x.m+float(b))*float(b);
     x.m+=float(b);
     p[i]=best(p[i],x);
    }
   }
   for(int l=0;l<2;l++){
    average(p);
    for(int i=1;i<462;i++){
     auto x=p[i];
     for(int j=0;j<n[i];j++)x=best(x,p[dn[i][j]]);
     p[i]=x;
    }
   }
   average(p);
   memcpy(M[m]+a,&p[0].m,32);memcpy(S[m]+a,&p[0].s,32);
  }
  for(int i=0;i<lo;i++)M[m][i]=M[m][lo],S[m][i]=S[m][lo];
  for(int i=hi+1;i<80;i++)M[m][i]=M[m][hi],S[m][i]=S[m][hi];
 }
}
struct Decision{
 float p[462];
 int choice[462],action[3][462];
 void roll(int l){
  for(int i=209;i>=0;i--){
   auto u=up[i];
   p[i]=(p[u[0]]+p[u[1]]+p[u[2]]+p[u[3]]+p[u[4]]+p[u[5]])*(1.f/6);
   choice[i]=i;
  }
  for(int i=1;i<462;i++){
   float b=p[i]; int c=choice[i];
   for(int j=0;j<n[i];j++){
    int h=dn[i][j];
    c=p[h]>b?choice[h]:c;
    b=max(b,p[h]);
   }
   p[i]=b; choice[i]=c;
   if(i>=210)action[l][i]=c;
  }
 }
 void build(int m,int a,float target,float var,bool adapt){
  fill(p+210,p+462,-1e9f);
  for(int g=m;g;g&=g-1){
   int j=__builtin_ctz(g),h=m^(1<<j);
   for(int i=210;i<462;i++){
    int b=gain[j][i],k=j<6?min(63,a+b):a;
    float mu=M[h][k],v=mu+b;
    if(adapt){
     float z=v-target;
     if(!h && !var)v=(z>0?1:z<0?-1:0)+v*1e-7f;
     else{
      float w=max(.01f,var+S[h][k]-mu*mu);
      float y=z/sqrtf(w);
      float x=y*(.797885f+.036f*y*y);
      v=x/sqrtf(1+x*x);
     }
    }
    if(v>p[i])p[i]=v,choice[i]=action[0][i]=j+462;
   }
  }
  roll(1);roll(2);
 }
};
}
int act(int mask,int upper,const int*d,int left,int seat,const int*tot,double){
 static const bool init=(solve(),true);
 static Decision cache;
 static int pm=-1,pa,pt,pv;
 int r=__builtin_popcount(mask),a=std::min(upper,63);
 bool adjust=r<=2;
 int target=0,var=0;
 if(adjust){
  int t=15-r+seat,opp=0;
  bool bonus=false,yat=false;
  for(int i=0;i<t;i++){
   int cur=tot[2*i+1-seat],delta=cur-opp;
   if(delta>50)bonus=true;
   if(delta==50)yat=true;
   opp=cur;
  }
  static const int pred[6][4][2]={
   {{91,30},{93,29},{52,23},{55,18}},
   {{77,28},{78,29},{37,21},{43,17}},
   {{63,27},{63,29},{24,18},{30,15}},
   {{49,26},{47,29},{12,15},{17,13}},
   {{3,11},{27,27},{3,11},{7,9}},
   {}};
  auto q=pred[t-10][2*bonus+yat];
  target=opp+q[0]-tot[2*(14-r)+seat]+50*(a==63);
  var=q[1]*q[1];
 }
 if(pm!=mask||pa!=a||pt!=target||pv!=var){
  cache.build(mask,a,target,var,adjust);
  pm=mask;pa=a;pt=target;pv=var;
 }
 int c=0;
 for(int i=0;i<5;i++)c+=1<<(3*(d[i]-1));
 int h=cache.action[left][id[c]];
 if(h>=462)return h-462;
 int keep=code[h],out=32;
 for(int i=0;i<5;i++){
  int b=1<<(3*(d[i]-1));
  if(keep&(7*b))keep-=b;else out|=1<<i;
 }
 return out;
}
#pragma GCC pop_options
