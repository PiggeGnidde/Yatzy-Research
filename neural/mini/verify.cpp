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
int main(int argc,char**argv){
 init();
 for(int k=1;k<argc;k++){
 prob=argv[k][0]=='p'?atoi(argv[k]+1)*0.01:.55;features();ifstream in(argv[k],ios::binary|ios::ate);int N=in.tellg()/4;assert(N>15&&(N-15)%20==0);
 vector<float>b(N);in.seekg(0);in.read((char*)b.data(),4*N);
 for(int m=0;m<32768;m++)for(int r=0;r<=63;r++){
 auto x=X[m][r].x; double v=0;
 for(int i=0;i<15;i++)v+=b[i]*x[i];
 for(int j=15;j<N;j+=20){
 double t=0;for(int i=0;i<19;i++)t+=double(b[j+i])*x[i];
 v+=tanh(t)*b[j+19];}
 T[m][r]=v;
 }
 cerr<<argv[k]<<" "<<N<<" ";solve<P>(U);
 }}
