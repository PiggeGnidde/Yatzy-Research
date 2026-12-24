#include "game.h"
namespace {
using namespace std;
constexpr int N=252;
int ids[32768], score[4][N], maskToKeep[N][32];
struct Edge {int i;double p;};
vector<Edge> out[462];
vector<int> choices[N];
int code(const int*d){
 int x=0; for(int i=0;i<5;i++) x+=1<<(3*(d[i]-1));return x;
}
// 6 counts require 18 bits; compress by ignoring sixes for fixed five dice
int hand(const int*d){return ids[code(d)&32767];}
int keeps[262144];
void prepare(){
 vector<array<int,5>> rolls[6];
 for(int n=0;n<=5;n++){
   array<int,5> d{};
   function<void(int,int)> gen=[&](int i,int lo){
     if(i==n){rolls[n].push_back(d);return;}
     for(int x=lo;x<=6;x++){d[i]=x;gen(i+1,x);}
   };gen(0,1);
 }
 int i=0,k=0;
 for(auto d:rolls[5]){
   ids[code(d.data())&32767]=i;
   for(int j=0;j<4;j++)score[j][i]=value(j,d.data());
   i++;
 }
 for(int n=0;n<5;n++)for(auto d:rolls[n]){
   int h=0;
   for(int j=0;j<n;j++)h+=1<<(3*(d[j]-1));
   keeps[h]=k;
   for(auto r:rolls[5-n]){
     int y=h,rep=0;
     double p=1;
     for(int j=0;j<5-n;j++){
       rep=(j&&r[j]==r[j-1])?rep+1:1;
       p*=double(j+1)/(6*rep);
       y+=1<<(3*(r[j]-1));
     }
     out[k].push_back({ids[y&32767],p});
   }
   k++;
 }
 i=0;
 for(auto d:rolls[5]){
   for(int m=1;m<=31;m++){
     int h=0;
     for(int j=0;j<5;j++)if(!(m>>j&1))h+=1<<(3*(d[j]-1));
     int x=keeps[h];maskToKeep[i][m]=x;
     bool seen=false;for(int a:choices[i])if(maskToKeep[i][a]==x)seen=true;
     if(!seen)choices[i].push_back(m);
   }
   i++;
 }
}
struct Pay {double v[4][51]{};};
struct Plan {unsigned char a[3][N];};
struct Mix {
 float count[3][N][33]{};
 int sample(int r,int i,double u){
   float*c=count[r][i];double t=0;for(int m=0;m<33;m++)t+=c[m];
   if(t==0)return -1;
   u*=t;for(int m=0;m<33;m++)if((u-=c[m])<0)return m;
   return -1;
 }
};
double solve(int j,int last,const Pay&pay,Plan&p){
 double v[N],ev[462];
 for(int r=0;r<=2;r++){
   if(r)for(int x=0;x<462;x++){
     double s=0;for(auto e:out[x])s+=v[e.i]*e.p;ev[x]=s;
   }
   for(int i=0;i<N;i++){
     double z=pay.v[j][score[j][i]];int m=0;
     if(last!=j&&pay.v[last][score[last][i]]>z){z=pay.v[last][score[last][i]];m=32;}
     if(r)for(int a:choices[i]){
       double w=ev[maskToKeep[i][a]];
       if(w>z){m=a;z=w;}
     }
     p.a[r][i]=m;v[i]=z;
   }
 }
 double z=0;for(auto e:out[0])z+=e.p*v[e.i];return z;
}
Pay forward(int j,const Plan&p,Mix*mix,double weight){
 double h[N]{};
 for(auto e:out[0])h[e.i]=e.p;
 Pay q;
 for(int r=2;r>=0;r--){
   double mass[462]{};
   for(int i=0;i<N;i++){
     int a=p.a[r][i];
     if(mix)mix->count[r][i][a]+=weight*h[i];
     if(a==0||a==32)q.v[j+(a==32)][score[j+(a==32)][i]]+=h[i];
     else mass[maskToKeep[i][a]]+=h[i];
   }
   if(r){
     fill(h,h+N,0.);
     for(int x=0;x<462;x++)if(mass[x])for(auto e:out[x])h[e.i]+=mass[x]*e.p;
   }
 }
 return q;
}
Plan endPlan[2][155],secondB[4][51][29],firstB,firstA[51];
Mix bm,am[51],late[4][51][29];
double win[2][155],Aseq[51][29][2],Bseq[4][51][29][51];
vector<int> points[4],as,bs;
bool can[4][51];
void train(){
 prepare();
 for(int j=0;j<4;j++){
   for(int i=0;i<N;i++)can[j][score[j][i]]=true;
   for(int x=0;x<=50;x++)if(can[j][x])points[j].push_back(x);
 }
 for(int x=0;x<=50;x++){
   if(can[0][x]||can[1][x])as.push_back(x);
   if(can[2][x]||can[3][x])bs.push_back(x);
 }
 for(int j=0;j<2;j++)for(int d=0;d<155;d++){
   Pay p;for(int x:points[j])p.v[j][x]=(d+x>100?1:d+x==100?.5:0);
   win[j][d]=solve(j,j,p,endPlan[j][d]);
 }
 for(int b:bs)for(int a:as)for(int j=0;j<2;j++)if(can[j][a])Aseq[b][a][j]=1.e-7;
 double total=0;
 for(int t=1;t<=500;t++){
   Pay start;
   for(int k=2;k<4;k++)for(int b:points[5-k]){
     for(int a:as){
       auto w=Aseq[b][a];
       int d=102+a-b;
       Pay pay;
       for(int x:points[k])pay.v[k][x]=w[0]*(1-win[1][d-x])+w[1]*(1-win[0][d-x]);
       Plan &p=secondB[k][b][a];
       if(t==1||(can[0][a]&&can[1][a])) start.v[5-k][b]+=solve(k,k,pay,p);
       else {
         static double opt[4][51][29];
         if(t==2)opt[k][b][a]=solve(k,k,pay,p)/(w[0]+w[1]);
         start.v[5-k][b]+=opt[k][b][a]*(w[0]+w[1]);
       }
     }
   }
   double brB=solve(2,3,start,firstB);
   Pay q=forward(2,firstB,&bm,t);
   for(int k=2;k<4;k++)for(int b:points[5-k]){
     double wt=t*q.v[5-k][b]+(t==1?1.e-7:0);
     if(!wt)continue;
     for(int a:as){
       bool both=can[0][a]&&can[1][a];
       Pay h=forward(k,secondB[k][b][a],both?&late[k][b][a]:nullptr,wt);
       for(int x:points[k])Bseq[k][b][a][x]+=wt*h.v[k][x];
     }
   }
   double brA=0;
   for(int b:bs){
     Pay pay;
     for(int j=0;j<2;j++)for(int a:points[j])for(int k=2;k<4;k++)if(can[5-k][b])
       for(int x:points[k])pay.v[j][a]+=Bseq[k][b][a][x]*win[1-j][102+a-b-x];
     brA+=solve(0,1,pay,firstA[b]);
     Pay h=forward(0,firstA[b],am+b,t);
     for(int j=0;j<2;j++)for(int a:points[j])Aseq[b][a][j]+=t*h.v[j][a];
   }
   double prev=total;total+=t;
#ifdef TESTBOT
   if(t%50==0)cerr<<t<<" "<<1-brB/prev<<" "<<brA/total<<" "<<double(clock())/CLOCKS_PER_SEC<<endl;
#endif
   if(t>=20&&brB/prev+brA/total-1<1.e-7)break;
 }
}
}
int act(int turn,int freeMask,int A,int B,const int*d,int left,double u){
 static bool init=(train(),true);(void)init;
 int i=hand(d),j=__builtin_ctz(freeMask),a=A-102,b=B-100;
 Plan*p;Mix*m=nullptr;
 if(turn==3)p=&endPlan[j][100+A-B];
 else if(turn==0)p=&firstB,m=&bm;
 else if(turn==1)p=&firstA[b],m=&am[b];
 else {p=&secondB[j][b][a];if(can[0][a]&&can[1][a])m=&late[j][b][a];}
 int z=m?m->sample(left,i,u):-1;
 if(z<0)z=p->a[left][i];
 if(z==0||z==32)return j+(z==32);
 int idx[]={0,1,2,3,4};
 for(int h=1;h<5;h++)for(int l=h;l&&d[idx[l]]<d[idx[l-1]];l--)swap(idx[l],idx[l-1]);
 int r=32;for(int h=0;h<5;h++)if(z>>h&1)r|=1<<idx[h];
 return r;
}
