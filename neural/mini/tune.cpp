#define TRAIN
#include "game.cpp"
constexpr int F=19;
struct Input{float x[F];};
Input X[32768][64];
double prob;void features(){
 double z[64][106]={};
 for(int h=0;h<64;h++){
 double a[106]={1};
 for(int i=1;i<=6;i++)if(h>>(i-1)&1)for(int j=0;j<5;j++)for(int k=105;k>=0;k--)a[k]=(1-prob)*a[k]+(k>=i?prob*a[k-i]:0);
 double t=0;for(int k=105;k>=0;k--){t+=a[k];z[h][k]=.5*log((t+.0001)/(1.0001-t));}
 }
 for(int m=0;m<32768;m++){
 int W=w[m&63],sq=0;for(int i=1;i<=6;i++)sq+=(m>>(i-1)&1)*i*i;
 for(int r=0;r<=63;r++){
 auto x=X[m][r].x;
 for(int i=0;i<15;i++)x[i]=(m>>i)&1;
 x[15]=1;x[16]=sqrt(sq)/6;
 x[17]=!r?4:r>5*W?-4:clamp(z[m&63][r],-3.,3.);
 x[18]=(!r||r>5*W)?0:1;
 }}
}
template<int H>void run(int seed){
 constexpr int N=15+H*(F+1);
 float b[N]={3,6,9,12,15,18,10,14,12,10,8,10,10,22,6},g[N]={},p[N]={},q[N]={};
 mt19937 rng(seed);normal_distribution<float> randn;
 for(int i=15;i<N;i++)b[i]=randn(rng)*.18;
 b[15+17]=.85;b[15+F]=24;
 auto eval=[&](int m,int r,float *grad){
 auto x=X[m][r].x;float v=0;
 for(int i=0;i<15;i++)v+=b[i]*x[i],grad[i]=x[i];
 for(int j=15;j<N;j+=F+1){
 float z=0;for(int i=0;i<F;i++)z+=b[j+i]*x[i];
 float u=tanhf(z);v+=u*b[j+F];grad[j+F]=u;
 float f=b[j+F]*(1-u*u);for(int i=0;i<F;i++)grad[j+i]=f*x[i];
 }return v;
 };
 for(int step=1;step<=30000;step++){
 float rate=step<18000?1:step<27000?.25:.05;
 for(int k=0;k<128;k++){
 int m=1+rng()%32767,W=w[m&63],r=clamp(int(3*W+randn(rng)*6),max(0,63-5*(21-W)),63);
 if(rng()%5==0)r=rng()%64;
 int i=rng()%__builtin_popcount(m),h=m;while(i--)h&=h-1;
 i=__builtin_ctz(h);int l=m^(1<<i),s=max(0,r-(i<6?int(rng()%6)*(i+1):0));
 float d[N],e[N];float err=eval(m,r,d)-eval(l,s,e)-(V[m][r]-V[l][s]);
 for(int j=0;j<N;j++)g[j]+=err*(d[j]-e[j]);
 }
 for(int j=0;j<N;j++){
 p[j]=.9*p[j]+.1*g[j];q[j]=.999*q[j]+.001*g[j]*g[j];
 b[j]-=rate*(j<15||(j-15)%(F+1)==F?.032:.005)*p[j]/(sqrtf(q[j])+1e-6);g[j]=0;}
 }
 float d[N];for(int m=0;m<32768;m++)for(int r=0;r<64;r++)T[m][r]=eval(m,r,d);
 string name="p"+to_string(int(round(prob*100)))+"z"+to_string(H)+"_"+to_string(seed);fwrite(b,4,N,fopen(name.c_str(),"wb"));
 fflush(NULL);cerr<<name<<" "<<N<<" ";solve<P>(U);
}
int main(int argc,char**argv){init();prob=atoi(argv[1])*0.01;features();fread(V,1,sizeof V,fopen("V","rb"));int seed=atoi(argv[1]);
 run<2>(42);}
