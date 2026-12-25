#include "teach.h"
#include "raw.h"
constexpr int H=WIDTH,K=16,F=65;
struct Pair{Bits x,y;float gap,teacher;};
int enc;
struct Params{float A[F][H],B[H][K],C[K];}W,M,R,Q;
constexpr int N=sizeof(W)/4;
float *ptr(Params&p){return (float*)&p;}
struct Net{
 float x[F],h[H],z[K];
 float run(Bits u){
 if(!enc){for(int i=0;i<64;i++)x[i]=u>>i&1;}
 else{
 for(int i=0;i<21;i++)x[i]=u>>i&1;
 for(int f=0;f<6;f++)for(int j=0;j<4;j++)x[21+4*f+j]=((u>>(21+3*f))&7)>j;
 if(enc==2&&(u>>44&1)&&(u>>40&15)<6)for(int j=0;j<4;j++)x[21+4*(u>>40&15)+j]=(u>>45)>j;
 x[45]=u>>39&1;
 for(int i=0;i<15;i++)x[46+i]=(u>>44&1)&&((u>>40&15)==i);
 for(int i=0;i<3;i++)x[61+i]=enc==2?(i==0&&(u>>45)==5):u>>(45+i)&1;
 }
 x[64]=1;
 copy(Q.A[64],Q.A[64]+H,h);
 for(int i=0;i<64;i++)if(x[i])for(int j=0;j<H;j++)h[j]+=Q.A[i][j];
 fill(z,z+K,0);
 for(int j=0;j<H;j++){h[j]=max(0.f,h[j]);for(int k=0;k<K;k++)z[k]+=h[j]*Q.B[j][k];}
 float r=0;for(int k=0;k<K;k++){z[k]=max(0.f,z[k]);r+=z[k]*Q.C[k];}return r;
 }
 void back(Params&g,float d){
 float dz[K],dh[H];
 for(int k=0;k<K;k++){g.C[k]+=d*z[k];dz[k]=z[k]>0?d*Q.C[k]:0;}
 for(int j=0;j<H;j++){
 float v=0;
 for(int k=0;k<K;k++){g.B[j][k]+=dz[k]*h[j];v+=dz[k]*Q.B[j][k];}
 dh[j]=h[j]>0?v:0;}
 for(int i=0;i<F;i++)if(x[i])for(int j=0;j<H;j++)g.A[i][j]+=dh[j];
 }
};
void save(string name){
 ofstream out(name);out<<enc<<" "<<H<<" "<<K<<endl;
 for(int i=0;i<N;i++)out<<lroundf(ptr(Q)[i]*8)<<" ";
 out<<endl;
}
int main(int argc,char**argv){
 enc=atoi(argv[1]);int steps=atoi(argv[2]);float reg=atof(argv[3]);mt19937 rng(atoi(argv[4]));
 vector<Pair>data;Pair a;auto file=fopen(getenv("DATA")?getenv("DATA"):"raw.dat","rb");while(fread(&a,sizeof a,1,file))data.push_back(a);
 for(int i=0;i<N;i++)ptr(W)[i]=normal_distribution<float>(0,.24)(rng);
 for(int s=1;s<=steps;s++){
 float ph=float(s)/steps;
 for(int i=0;i<N;i++){
 float v=ptr(W)[i],u=roundf(v*8)/8;
 ptr(Q)[i]=(ph>.55||rng()%1000<ph*1600)?u:v;}
 Params g{};float loss=0;
 for(int t=0;t<192;t++){
 auto &p=data[rng()%data.size()];Net x,y;
 float v=x.run(p.x)-y.run(p.y)+p.gap;
 float diff=v-p.teacher;
 float w=1/(1+(.011f+ph*.06f)*p.teacher*p.teacher);
 float d=clamp(diff,-4.f,4.f)*w;
 loss+=w*diff*diff;x.back(g,d);y.back(g,-d);}
 float lr=.005f*min(1.f,.04f+2*(1-ph));
 for(int i=0;i<N;i++){
 float &v=ptr(W)[i],&m=ptr(M)[i],&r=ptr(R)[i];
 float d=ptr(g)[i]/192+reg*clamp(v*16,-1.f,1.f);
 m=.9f*m+.1f*d;r=.999f*r+.001f*d*d;v=clamp(v-lr*m/(sqrtf(r)+1e-6f),-1.875f,1.875f);}
 if(s%5000==0||s==steps){cerr<<s<<" "<<loss/192<<" "<<count(ptr(Q),ptr(Q)+N,0.f)<<endl;save(argv[5]);}
 }}
