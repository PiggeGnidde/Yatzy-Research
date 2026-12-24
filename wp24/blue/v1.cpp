#include "game.h"
namespace {
using namespace std;
struct P {
 float x,y;
 P operator+(P b)const{return {x+b.x,y+b.y};}
 P scale(float q)const{return {x*q,y*q};}
 P add(float z)const{return {x+z,y+z*z+2*z*x};}
};
constexpr int N=462, D=252;
int len[N],keys[N],ix1[8*8*8*8*8*8],edge[N][6],f[15][D],maxf[15];
P memo[32768][64]; 
int lo[32768];
void gen(int k,int a,int b,int x,int &n){
 if(!a){ix1[x]=n;keys[n]=x; len[n++]=k;return;}
 for(int c=b;c<6;c++)gen(k,a-1,c,x+(1<<(3*c)),n);
}
template<bool save> inline void improve(P &p,P q,int *w=nullptr,int i=0){
 if(q.x>p.x){p=q;if constexpr(save)*w=i;}
}
template<bool save> inline void avg(P *p){
 for(int i=D;i<N;i++){
  int *e=edge[i];
  p[i]=((p[e[0]]+p[e[1]])+(p[e[2]]+p[e[3]])+(p[e[4]]+p[e[5]])).scale(1.f/6);
 }
}
template<bool save> inline void choose(P *p,int *w){
 for(int i=N-1;i>=D;i--){
  int *e=edge[i];
  for(int j=0;j<6;j++){
    int t=e[j];improve<save>(p[t],p[i],save?w+t:nullptr,save?w[i]:0);
  }
 }
}
inline P get(int m,int h){return memo[m][h<lo[m]?0:min(h,63)];}
inline P after(int m,int h,int j,int z){
 int l=h+(j<6?z:0);
 return get(m^(1<<j),l).add(z+50*(h<63&&l>=63));
}
template<bool live> P calc(int m,int h,int (*actions)[D],float target=0,float var=0){
 P p[N];int w[N];
 for(int i=0;i<D;i++)p[i]={-1,0};
 for(int b=m;b;b&=b-1){
  int j=__builtin_ctz(b);
  P vals[51];
  for(int z=0;z<=maxf[j];z++){
    P a=after(m,h,j,z);
    if constexpr(live){
      if(target==-999){}else if(!(m&(m-1)) && var==0)a.x=a.x>target?1:a.x==target?.5:0;
      else {
       float v=max(1.f,var+a.y-a.x*a.x);
       float t=(a.x-target)/sqrtf(v);
       a.x=1.f/(1.f+expf(-1.7f*t));
      }
    }
    vals[z]=a;
  }
  for(int i=0;i<D;i++)improve<live>(p[i],vals[f[j][i]],live?actions[0]+i:nullptr,j);
 }
 for(int r=1;r<=2;r++){
  avg<live>(p);
  if constexpr(live){
    copy(actions[r-1],actions[r-1]+D,w);
    for(int i=D;i<N;i++)w[i]=32+keys[i];
  }
  choose<live>(p,w);
  if constexpr(live)copy(w,w+D,actions[r]);
 }
 avg<live>(p);return p[N-1];
}
struct Engine{
 Engine(){
  int n=0;
  for(int k=5;k>=0;k--)gen(k,k,0,0,n);
  for(int i=0;i<N;i++){
    if(i<D){
      int d[5],a=0;
      for(int c=0;c<6;c++)for(int t=keys[i]>>(3*c)&7;t;t--)d[a++]=c+1;
      for(int j=0;j<15;j++)maxf[j]=max(maxf[j],f[j][i]=value(j,d));
    }else for(int c=0;c<6;c++)edge[i][c]=ix1[keys[i]+(1<<(3*c))];
  }
  for(int m=1;m<32768;m++){
    int s=0;for(int j=0;j<6;j++)if(m>>j&1)s+=5*(j+1);
    lo[m]=max(0,63-s);
    for(int h=0;h<=min(63,105-s);h++)if(h==0||h>=lo[m])
     memo[m][h]=calc<false>(m,h,nullptr);
  }
 }
};
float expect[16]={0,9,23,40,59,79,98,103,122,142,163,184,205,225,245,255};
struct Entry{int m=0,h,t,action[3][D];};
Entry cache[4096];
}
int act(int mask,int upper,const int*d,int left,int seat,const int*tot,double){
 static Engine eng;
 int k=__builtin_popcount(mask),r=k-seat,i=2*(15-k)+seat;
 int a=i>=2?tot[i-2]:0,b=i?tot[i-1]:0;
 int t=k>6?0:b-a;
 Entry &e=cache[(unsigned(mask*257+upper*19+t)*2654435761u)>>20];
 if(e.m!=mask||e.h!=upper||e.t!=t){
  e.m=mask;e.h=upper;e.t=t;
  calc<true>(mask,upper,e.action,k>6?-999:t+expect[r],float(min(r*235,1075)));
 }
 int key=0;for(int j=0;j<5;j++)key+=1<<(3*d[j]-3);
 int out=e.action[left][ix1[key]];
 if(out<32)return out;
 int hold=out-32,res=0;
 for(int j=0;j<5;j++){
  int bit=1<<(3*d[j]-3);
  if(hold&7*bit)hold-=bit;else res|=1<<j;
 }
 return 32+res;
}
