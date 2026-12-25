#include "model.h"
struct Pair{Bits x,y;float gap,teacher;};
constexpr int N=98304;
alignas(64) int h[64][2*N],z[16][2*N];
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
 for(int j=0;j<p.H;j++)h[j][t]=p.last[j];
 for(int k=0;k<16;k++)z[k][t]=p.lastz[k];
 }
 err[i]=diff;wt[i]=1/(1+.08f*q.teacher*q.teacher);
 }}
template<bool apply>float delta(int j,int k,int step){
 auto a=h[j],b=z[k];
 float c=p.C[k]/512.f,gain=0;
 #pragma omp simd reduction(+:gain)
 for(int i=0;i<N;i++){
 int u=b[2*i],v=b[2*i+1],x=u+step*a[2*i],y=v+step*a[2*i+1];
 float d=c*(max(x,0)-max(u,0)-max(y,0)+max(v,0));
 gain-=wt[i]*d*(2*err[i]+d);
 if(apply){b[2*i]=x;b[2*i+1]=y;err[i]+=d;}}
 return gain;
}
int main(int argc,char**argv){
 p.load(argv[1]);mt19937 rng(914);vector<Pair>data;Pair a;auto file=fopen("more.dat","rb");while(fread(&a,sizeof a,1,file))data.push_back(a);
 vector<int> order(p.H*16);iota(order.begin(),order.end(),0);
 for(int pass=0;pass<6;pass++){
 initset(rng,data);shuffle(order.begin(),order.end(),rng);int n=0;
 for(int t:order){
 int j=t/16,k=t%16;int &w=p.B[j][k];if(!w&&pass>=3)continue;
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
