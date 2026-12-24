#include <omp.h>
#include "teach.h"
#ifndef WIDTH
#define WIDTH 64
#endif
constexpr int H=WIDTH,F=64,L=480;
struct Params{float A[F][H],B[H][H],C[H][L];};
Params W,M,R;
void encode(int m,int r,float *x){
 int sq=0,t=w[m&63],n=__builtin_popcount(m);
 for(int i=0;i<15;i++)x[i]=m>>i&1;
 for(int f=1;f<=6;f++)sq+=f*f*x[f-1];
 float margin=3*t-r;
 x[15]=1;x[16]=n*.1;x[17]=1.f/n;x[18]=sqrt(sq)*.1;
 x[19]=r==0;x[20]=r>5*t;x[21]=r>0&&r<=5*t;
 x[22]=clamp(margin/sqrtf(sq+.25f),-2.f,2.f);
 x[23]=clamp(margin*.2f,-2.f,2.f);
 for(int f=1;f<=6;f++){
 int sq2=sq-f*f*x[f-1];float s=1/sqrtf(sq2+.25f);
 for(int k=0;k<6;k++)x[24+6*(f-1)+k]=x[f-1]*clamp((margin+(k-3)*f+.45f)*s,-2.f,2.f);
 }
 x[60]=__builtin_popcount(m&63)*.25f;x[61]=r/63.f;x[62]=n==1;x[63]=n==2;
}
template<int I,int J>void lin(float *x,float (&b)[I][J],float *y){
 fill(y,y+J,0);for(int i=0;i<I;i++)for(int j=0;j<J;j++)y[j]+=x[i]*b[i][j];}
template<int I,int J>void back(float *x,float (&b)[I][J],float *dy,float (&g)[I][J],float *dx){
 for(int i=0;i<I;i++){float d=0;
 for(int j=0;j<J;j++){g[i][j]+=x[i]*dy[j];d+=dy[j]*b[i][j];}
 if(dx)dx[i]=d*(x[i]>0?1.f:.05f);}}
struct Net{float x[F],h[H],u[H],v[L];
 void forward(int m,int r){
 encode(m,r,x);lin(x,W.A,h);for(auto &z:h)z=max(z,z*.05f);
 lin(h,W.B,u);for(auto &z:u)z=max(z,z*.05f);
 lin(u,W.C,v);
 }
 void grad(float *dv,Params &g){float du[H],dh[H];back(u,W.C,dv,g.C,du);back(h,W.B,du,g.B,dh);back(x,W.A,dh,g.A,nullptr);}
};
void eval(int N,int seed){
 double l[3]={},s=0,s2=0,raw=0;
 #pragma omp parallel for reduction(+:l[:3],s,s2,raw)
 for(int g=0;g<N;g++){
 mt19937 rng(seed+g);int m=32767,r=63;double loss[3]={};float t[O]={};Net net;
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);net.forward(m,r);
 for(int k=2;k>=0;k--){int u=pick(m,j,k,net.v,t,loss+k,rng);if(u<0){int i=-1-u;raw+=score[i][j];if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }raw+=50*(!r);double a=0;for(int k=0;k<3;k++)a+=loss[k],l[k]+=loss[k];s+=a;s2+=a*a;
 }
 fprintf(stderr,"EV %.5f loss %.5f se %.5f split %.4f %.4f %.4f raw %.4f\n",V[32767][63]-s/N,s/N,sqrt((s2/N-s*s/N/N)/N),l[2]/N,l[1]/N,l[0]/N,raw/N);
}
float soft(float *a,int n){float z=*max_element(a,a+n),s=0;for(int i=0;i<n;i++)s+=a[i]=expf(a[i]-z);return 1/s;}
State dataS[1500000];
void train(mt19937 &rng,Params &g,float inv,int reps){
 auto [m,r,pad]=dataS[rng()%1500000];Net net;net.forward(m,r);float t[O]={},dv[L]={};teach(m,r,t);
 for(int rep=0;rep<reps;rep++){
 int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 float a[48],b[48],y[48];int ix[48];int n=actions(m,j,k,ix,y);
 for(int i=0;i<n;i++)a[i]=(t[ix[i]]+y[i])*inv,b[i]=(net.v[ix[i]]+y[i])*inv;
 int best=ix[max_element(a,a+n)-a];float p=soft(a,n),q=soft(b,n);
 for(int i=0;i<n;i++)dv[ix[i]]+=q*b[i]-p*a[i];
 if(best>=420)break;j=roll(best%210,rng);
 }}
 net.grad(dv,g);
}
constexpr int np=sizeof(Params)/4;
int main(int argc,char**argv){
 setup();readV();int steps=atoi(argv[1]);string file=argv[2];
 if(steps==0||argc>4){auto f=fopen((steps?argv[4]:argv[2]),"rb");if(!f||fread(&W,1,sizeof W,f)!=sizeof W)abort();fclose(f);}
 if(!steps){eval(atoi(argv[3]),atoi(argv[4]));return 0;}
 fread(dataS,sizeof(State),1500000,fopen("data","rb"));mt19937 rand0(atoi(argv[3]));float* b=(float*)&W,*p=(float*)&M,*q=(float*)&R;
 if(argc<=4)for(int i=0;i<np;i++)b[i]=normal_distribution<float>(0,i<F*H?.17:i<F*H+H*H?sqrt(2./H):.025)(rand0);
 static bool frozen[np];int end=atoi(argv[5]);int start=0;
 for(int i=0;i<np;i++){if(i>=np-H*L&&(i-(np-H*L))%L>=O||!b[i])frozen[i]=true;else start++;}
 static float master[np],scale[3];
 for(int i=0;i<np;i++){master[i]=b[i];int j=(i>=F*H)+(i>=H*(F+H));scale[j]=max(scale[j],abs(b[i])/127);}
 const int nt=omp_get_max_threads();vector<Params> grad(nt);
 #pragma omp parallel
 {
 int id=omp_get_thread_num();mt19937 rng(atoi(argv[3])*435+id);
 for(int step=1;step<=steps;step++){
 float ph=float(step)/steps,lr=(argc>4?.00034f:.003f)*(.06f+.94f*min(1.f,(1-ph)*1.6f));
 auto &g=grad[id];memset(&g,0,sizeof g);
 for(int j=id;j<96;j+=nt)train(rng,g,argc>4?2.f:min(2.f,.65f+ph*2),8);
 #pragma omp barrier
 #pragma omp for schedule(static)
 for(int i=0;i<np;i++){if(frozen[i])continue;float d=0;for(int j=0;j<nt;j++)d+=((float*)&grad[j])[i];d/=1536;
 p[i]=.9f*p[i]+.1f*d;q[i]=.999f*q[i]+.001f*d*d;int j=(i>=F*H)+(i>=H*(F+H));
 float ss=scale[j];master[i]=clamp(master[i]-lr*p[i]/(sqrtf(q[i])+1e-7f),-127*ss,127*ss);
 b[i]=roundf(master[i]/ss)*ss;}
 #pragma omp single
 {
 if(step%100==0&&ph<=.81){
 int target=end+round((start-end)*pow(max(0.f,1-ph/.78f),2));
 vector<pair<float,int>> order;
 for(int i=0;i<np;i++)if(!frozen[i])order.emplace_back(fabs(b[i])*powf(q[i]+1e-12,.16f),i);
 sort(order.begin(),order.end());
 for(int i=0;i<int(order.size())-target;i++)frozen[order[i].second]=true,b[order[i].second]=0;
 }
 }
 #pragma omp single
 if(step%2000==0||step==steps||step==500){
 auto f=fopen((file+".tmp").c_str(),"wb");fwrite(&W,1,sizeof W,f);fclose(f);rename((file+".tmp").c_str(),file.c_str());
 cerr<<step<<" ";eval(1500,1000000);}
 }}
}
