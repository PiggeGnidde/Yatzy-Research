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
 static float utility(int group,int margin){
  static const int counts[12][161]={
{147,22,50,46,78,49,94,8,34,20,56,7,69,9,19,23,18,18,39,9,23,12,14,13,26,11,19,1,15,3,15,2,5,4,6,2,1,0,0,1,1,0,0,0,0,0,0,0,0,0,1,10,33,35,44,10,69,1,47,53,30,1,105,4,8,72,21,5,56,3,26,9,9,10,46,9,13,10,10,5,17,14,15,10,6,7,9,0,6,4,4,2,5,1,10,1,4,0,0,0,0,0,2,0,3,0,2,0,2,0,1,0,3,0,0,1},
{68,8,15,16,31,28,40,9,23,8,20,5,41,5,5,12,13,8,18,4,9,8,12,7,13,6,10,6,5,1,1,3,6,1,5,0,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,5,22,23,29,5,43,7,30,35,25,3,61,3,7,45,29,8,35,5,19,15,10,5,29,6,15,13,7,6,19,3,11,4,4,5,6,6,9,6,4,1,4,1,2,2,0,0,2,0,1},
{1687,51,52,40,69,1,65,5,66,36,79,7,295,27,39,190,120,27,233,57,293,52,91,70,194,48,66,50,66,16,13,12,28,14,11,19,19,10,20,13,26,7,14,9,15,2,10,2,4,2,92,2,2,2,2,0,0,0,2,0,0,0,14,1,1,1,1,0,9,0,14,1,4,3,2,3,0,1,1},
{552,39,64,34,41,4,54,2,34,21,55,13,171,27,33,106,81,25,130,29,144,48,86,50,115,50,59,52,37,26,33,18,35,18,29,25,29,11,25,16,22,8,17,9,5,6,9,6,3,3,2,3,3,0,0,0,1},
{263,28,73,63,104,78,138,0,52,4,64,0,92,0,0,10,0,0,19,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,13,20,26,3,30,0,28,23,16,0,71,0,0,38,13,0,24,0,12,0,0,0,15,3,0,0,0,0,2},
{128,12,29,21,48,42,69,0,21,6,26,0,52,1,2,6,1,0,7,0,1,1,1,0,1,0,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,9,10,17,0,29,0,16,18,14,0,38,0,0,17,4,0,13,0,8,0,0,0,6,1,0,0,0,0,3},
{3585,41,56,31,50,0,59,0,37,14,55,4,133,13,20,105,55,24,104,40,154,33,43,34,87,26,28,14,21,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,50},
{1684,84,112,53,61,1,60,0,49,25,62,5,149,11,25,86,57,19,93,28,117,39,55,32,70,29,23,15,13,5,1},
{989},
{478},
{5214},
{3319}
  };
  static float cdf[12][161];
  if(!cdf[0][160]){
   for(int g=0;g<12;g++){
    int total=0;
    for(int count:counts[g])total+=count;
    int lower=0;
    for(int i=0;i<=160;i++){
     cdf[g][i]=(lower+.5f*counts[g][i])/total;
     lower+=counts[g][i];
    }
   }
  }
  return margin<0?0:cdf[group][min(160,margin)];
 }
 static float last(int group,int h,int k,int need){
  if(!h)return utility(group,50*(k==63)-need);
  int j=__builtin_ctz(h);
  int hits=k==63?0:j<6?min(6,(63-k+j)/(j+1)):6;
  if(need>80)return 0;
  if(need< -160)return 1;
  static float memo[12][15][7][241];
  float &cell=memo[group][j][hits][need+160];
  if(cell)return cell;
  Decision d;
  for(int i=210;i<462;i++){
   int b=gain[j][i];
   int score=b+50*(hits==0||(j<6 && b>=hits*(j+1)));
   d.p[i]=utility(group,score-need);
   d.choice[i]=462+j;
  }
  d.roll(1);d.roll(2);
  for(int i=209;i>=0;i--){
   auto u=up[i];
   float sum=0;
   for(int r=0;r<6;r++)sum+=d.p[u[r]];
   d.p[i]=sum/6;
  }
  return cell=max(1e-20f,d.p[0]);
 }
 void build(int m,int a,float target,float var,bool adapt){
  fill(p+210,p+462,-1e9f);
  for(int g=m;g;g&=g-1){
   int j=__builtin_ctz(g),h=m^(1<<j);
   for(int i=210;i<462;i++){
    int b=gain[j][i],k=j<6?min(63,a+b):a;
    float mu=M[h][k],v=mu+b;
    if(adapt)v=last(int(var),h,k,int(target)-b)+v*1e-7f;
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
  target=opp-tot[2*(14-r)+seat]+50*(a==63);
  var=4*(t-13)+2*bonus+yat;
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
