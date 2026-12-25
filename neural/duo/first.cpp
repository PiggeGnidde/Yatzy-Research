#include "model.h"
struct Pair{Bits x,y;float gap,teacher;};
constexpr int N=12288;
alignas(64) int h[64][2*N],z[2*N][16];
alignas(64) bool x[81][2*N];
alignas(64) float err[N],wt[N];
Model p;
void initset(mt19937 &rng,vector<Pair>&data){
 for(int i=0;i<N;i++){auto &q=data[rng()%data.size()];
 float diff=q.gap-q.teacher;
 for(int side=0;side<2;side++){
 int t=2*i+side;
 Bits u=side?q.y:q.x;
 int v=p.value(u);
 diff+=(side?-v:v)/512.f;
 for(int j=0;j<p.H;j++)h[j][t]=p.pre[j];
 for(int j=0;j<65+p.extra;j++)x[j][t]=p.feat[j];
 for(int k=0;k<16;k++)z[t][k]=p.lastz[k];
 }
 err[i]=diff;wt[i]=1/(1+.08f*q.teacher*q.teacher);
 }}
template<bool apply>float delta(int i,int j,int step){
 auto a=h[j];auto b=x[i];float gain=0;
 for(int t=0;t<2*N;t+=2){
 if(!b[t]&&!b[t+1])continue;
 int change=0;
 for(int r=t;r<=t+1;r++)if(b[r]){
 int dh=max(0,a[r]+step)-max(0,a[r]);
 if(apply)a[r]+=step;
 if(dh){
 int dc=0;
 #pragma omp simd reduction(+:dc)
 for(int k=0;k<16;k++){
 int old=z[r][k],v=old+dh*p.B[j][k];
 dc+=(max(0,v)-max(0,old))*p.C[k];
 if(apply)z[r][k]=v;}
 change+=(t==r?dc:-dc);}}
 float d=change/512.f;
 gain-=wt[t/2]*d*(2*err[t/2]+d);if(apply)err[t/2]+=d;}
 return gain;
}
int main(int argc,char**argv){
 p.load(argv[1]);mt19937 rng(914);vector<Pair>data;Pair a;auto file=fopen("more.dat","rb");while(fread(&a,sizeof a,1,file))data.push_back(a);
 vector<int> order(p.H*(65+p.extra));iota(order.begin(),order.end(),0);
 for(int pass=0;pass<4;pass++){
 initset(rng,data);shuffle(order.begin(),order.end(),rng);int n=0;
 for(int t:order){
 int j=t/p.H,k=t%p.H;int &w=p.A[j][k];if(!w)continue;
 float best=0;int d=0;
 for(int s:{1,-1})if(abs(w+s)<=15){
 float v=delta<false>(j,k,s)+atof(argv[3])*((w+s==0)-(w==0));
 if(v>best)best=v,d=s;}
 if(d){w+=d;delta<true>(j,k,d);n++;}}
 cerr<<pass<<" "<<n<<endl;
 }
 ofstream f(argv[2]);f<<p.enc<<" "<<p.H<<" "<<p.K<<endl;
 for(int i=0;i<65+p.extra;i++)for(int j=0;j<p.H;j++)f<<p.A[i][j]<<" ";
 for(int j=0;j<p.H;j++)for(int k=0;k<16;k++)f<<p.B[j][k]<<" ";
 for(int c:p.C)f<<c<<" ";f<<endl;
 for(int i=0;i<p.extra;i++)f<<p.gate[i][0]<<" "<<p.gate[i][1]<<" "<<p.gate[i][2]<<endl;
}
