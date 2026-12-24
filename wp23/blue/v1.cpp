#include "game.h"
namespace {
using namespace std;
constexpr int N=252,K=210;
int score[N][4],code[32*1024],base[N],n,k,hold[K];
vector<int> options[N];
struct Edge {double p; int next;};
vector<Edge> edges[K];
int pack(const int*d){int x=0; for(int i=0;i<5;i++)x+=1<<(3*d[i]-3);return x;}
void enumerate(int x,int len,int lo,int target,int ways){
 if(len<target){
  for(int j=lo;j<=6;j++)enumerate(x+(1<<(3*j-3)),len+1,j,target,ways*(len+1)/(((x>>(3*j-3))&7)+1));
 }else if(len==5){
  int d[5],r=0;
  for(int j=1;j<=6;j++)for(int z=(x>>(3*j-3))&7;z--; )d[r++]=j;
  base[n]=x;code[x % 32768]=n;
  for(int j=0;j<4;j++)score[n][j]=value(j,d);
  n++;
 }else hold[k++]=x;
}
void setup(){
 for(int i=0;i<=5;i++)enumerate(0,0,1,i,1);
 double prob[]={1,1,0.5,1./6,1./24,1./120};
 double mass[]={1,1./6,2./36,6./216,24./1296,120./7776};
 for(int h=0;h<K;h++)for(int i=0;i<N;i++){
  double p=1;int sum=0;
  for(int j=0;j<18;j+=3){
   int v=((base[i]>>j)&7)-((hold[h]>>j)&7);
   if(v<0){p=0;break;} p*=prob[v];sum+=v;
  }
  if(p>0){edges[h].push_back({p*mass[sum],i});options[i].push_back(h);}
 }
}
using Pay=array<array<double,51>,4>;
struct Policy {short a[3][N];};
struct Mix {
 double wt[3][N][214]{};
 int pick(int t,int i,double u){
  double *w=wt[t][i],s=0;
  for(int j=0;j<214;j++)s+=w[j];
  s*=u;
  int b=210;
  for(int j=0;j<214;j++)if(w[j]>0){b=j;if((s-=w[j])<=0)return j;}
  return b;
 }
};
double avg(int h,double*v){
 double r=0;for(auto &e:edges[h])r+=v[e.next]*e.p;return r;
}
double solve(int mask,const Pay&pay,Policy &p){
 double v[N],roll[K];
 for(int i=0;i<N;i++){
  v[i]=-1e50;
  for(int j=0;j<4;j++)if(mask>>j&1){
   double w=pay[j][score[i][j]];
   if(w>v[i]){v[i]=w;p.a[0][i]=K+j;}
  }
 }
 for(int t=1;t<=2;t++){
  for(int h=0;h<K;h++)roll[h]=avg(h,v);
  for(int i=0;i<N;i++){
   int a=p.a[t-1][i];
   for(int h:options[i])if(roll[h]>v[i]+1e-13){v[i]=roll[h];a=h;}
   p.a[t][i]=a;
  }
 }
 return avg(0,v);
}
Pay dist(const Policy&p,Mix*m=nullptr,double weight=1){
 Pay out{};
 double d[3][N]{};
 for(auto&e:edges[0])d[2][e.next]=e.p;
 for(int t=2;t>=0;t--){
  double r[K]{};
  for(int i=0;i<N;i++){
   double q=d[t][i];if(!q)continue;
   int a=p.a[t][i];
   if(m)m->wt[t][i][a]+=q*weight;
   if(a<K)r[a]+=q;
   else out[a-K][score[i][a-K]]+=q;
  }
  if(t)for(int h=0;h<K;h++)if(r[h])for(auto&e:edges[h])d[t-1][e.next]+=e.p*r[h];
 }
 return out;
}
Policy last[2][112],y,apos[51],tr[30];
Mix start,azero,tzero[30];
double win[2][112];
double W(int used,int a,int b){return win[1-used][40+b-a-2];}
void init(){
 setup();
 for(int j=0;j<2;j++)for(int i=0;i<112;i++){
  Pay z{};
  for(int s=0;s<=50;s++)z[j][s]=(s>i-40)+.5*(s==i-40);
  win[j][i]=solve(1<<j,z,last[j][i]);
 }
 Pay yp{};yp[3][50]=1;
 double py=solve(8,yp,y);
 Pay fixed{};
 for(int b=3;b<=18;b+=3){
  Pay z{};
  for(int j=0;j<2;j++)for(int a=0;a<30;a++)z[j][a]=W(j,a,b)*(1-py);
  fixed[2][b]=1-solve(3,z,apos[b]);
 }
 fixed[3][50]=1;
 Pay ac{};
 double sum[30][19]{},wy=0;
 // fictitious play, initial B keeps triple and maximizes expected score
 for(int a=0;a<30;a++){
  Pay z{};for(int b=0;b<=18;b++)z[2][b]=b;
  solve(4,z,tr[a]);auto d=dist(tr[a]);
  for(int b=0;b<=18;b++)sum[a][b]=d[2][b];
 }
 for(int it=1;it<=500;it++){
  Pay u{};
  for(int j=0;j<2;j++)for(int a=0;a<30;a++){
   u[j][a]=wy*(1-py)*W(j,a,0);
   for(int b=0;b<=18;b+=3)u[j][a]+=sum[a][b]*W(j,a,b);
  }
  Policy p;solve(3,u,p);
  auto d=dist(p,&azero,it);
  for(int j=0;j<2;j++)for(int a=0;a<30;a++)ac[j][a]+=d[j][a]*it;
  Pay f=fixed;double total=it*(it+1.)/2;
  for(int a=0;a<30;a++){
   Pay z{};
   for(int b=0;b<=18;b+=3)for(int j=0;j<2;j++)z[2][b]+=ac[j][a]*(1-W(j,a,b));
   if(ac[0][a]+ac[1][a]==0){for(int b=0;b<=18;b++)z[2][b]=b;solve(4,z,tr[a]);continue;}
   f[3][0]+=solve(4,z,tr[a])/total;
   for(int j=0;j<2;j++)f[2][0]+=ac[j][a]*(1-(1-py)*W(j,a,0))/total;
  }
  solve(12,f,p);
  auto e=dist(p,&start,it);
  wy+=it*e[2][0];
  for(int a=0;a<30;a++){
   auto g=dist(tr[a],&tzero[a],it*(e[3][0]+1e-8));
   for(int b=0;b<=18;b+=3)sum[a][b]+=it*e[3][0]*g[2][b];
  }
 }
}
}
int act(int turn,int freeMask,int A,int B,const int*d,int left,double u){
 [[maybe_unused]] static bool ready=(init(),true);
 int i=code[pack(d)%32768],a;
 if(turn==0)a=start.pick(left,i,u);
 else if(turn==1)a=B==150?K:B==100?azero.pick(left,i,u):apos[B-100].a[left][i];
 else if(turn==2)a=freeMask==8?y.a[left][i]:B==100?tzero[A-102].pick(left,i,u):K+2;
 else a=last[freeMask==2][40+B-A].a[left][i];
 if(a>=K)return a-K;
 int m=0,x=hold[a];
 for(int l=0;l<5;l++){
  int s=3*d[l]-3;
  if((x>>s)&7)x-=1<<s;
  else m|=1<<l;
 }
 return 32+m;
}
