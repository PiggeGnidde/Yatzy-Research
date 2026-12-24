#include "net2.h"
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
void tr(mt19937 &rng,Params &g,float inv){
 auto [m,r,pad]=dataS[rng()%1500000];Ctx c;c.initC(m,r);float t[O]={},dv[O]={},v[O];teach(m,r,t);bool used[O]={};Cell cells[O];int seen[O],cnt=0;
 for(int rep=0;rep<2;rep++){
 int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 float a[48],b[48],y[48];int ix[48];int n=actions(m,j,k,ix,y);
 for(int i=0;i<n;i++){int l=ix[i];if(!used[l]){v[l]=cells[l].eval(c,l);seen[cnt++]=l;used[l]=1;}a[i]=(t[l]+y[i])*inv;b[i]=(v[l]+y[i])*inv;}
 int best=ix[max_element(a,a+n)-a];float p=soft(a,n),q=soft(b,n);
 for(int i=0;i<n;i++)dv[ix[i]]+=q*b[i]-p*a[i];
 if(best>=420)break;j=roll(best%210,rng);
 }}
 for(int i=0;i<cnt;i++){int l=seen[i];if(abs(dv[l])>1e-7f)cells[l].grad(dv[l],g);}
}
Params M,R;
int main(int argc,char**argv){
 beginGame();readV();int steps=atoi(argv[1]);string file=argv[2];int seed=atoi(argv[3]);
 fread(dataS,sizeof(State),1500000,fopen("data","rb"));mt19937 rand0(seed);float* b=(float*)&W,*p=(float*)&M,*q=(float*)&R;
 if(argc>4){assert(fread(&W,1,sizeof W,fopen(argv[4],"rb"))==sizeof W);}
 else for(int i=0;i<N;i++)b[i]=normal_distribution<float>(0,.25f)(rand0);
 static bool frozen[N];int cut=H-atoi(argv[5]);const int nt=omp_get_max_threads();vector<Params> grad(nt);
 #pragma omp parallel
 {
 int id=omp_get_thread_num();mt19937 rng(seed*435+id);
 for(int step=1;step<=steps;step++){
 float ph=float(step)/steps,lr=(argc>4?.002f:.004f)*(.05f+.95f*min(1.f,(1-ph)*1.6f));
 auto &g=grad[id];memset(&g,0,sizeof g);
 for(int j=id;j<40;j+=nt)tr(rng,g,argc>4?1.8f:min(1.8f,.55f+ph*2));
 #pragma omp barrier
 #pragma omp for schedule(static)
 for(int i=0;i<N;i++){if(frozen[i])continue;float d=0;for(int j=0;j<nt;j++)d+=((float*)&grad[j])[i];d/=128;
 p[i]=.9f*p[i]+.1f*d;q[i]=.999f*q[i]+.001f*d*d;b[i]-=lr*p[i]/(sqrtf(q[i])+1e-7f);}
 #pragma omp single
 {
 if(step%40==0&&ph<=.41){
 int target=H-round(cut*(1-pow(max(0.f,1.f-ph/.4f),2.f)));
 for(int layer=0;layer<=1;layer++){
 vector<pair<float,int>> order;
 for(int u=0;u<H;u++){
 double score=0;bool live=false;
 for(int j=0;j<(layer?H:F);j++){int i=(layer?F*H:0)+j*H+u;
 if(!frozen[i]){live=true;score+=abs(b[i])*sqrtf(q[i]+1.e-12f);}}
 if(live)order.emplace_back(score,u);}
 sort(order.begin(),order.end());
 for(int i=0;i<int(order.size())-target;i++){
 int u=order[i].second;
 for(int j=0;j<(layer?H:F);j++){int h=(layer?F*H:0)+j*H+u;frozen[h]=true;b[h]=0;}
 for(int j=0;j<(layer?1:H);j++){int h=layer?F*H+H*H+u:F*H+H*u+j;frozen[h]=true;b[h]=0;}
 }
 }}
 if(ph>.42&&(step%25==0||step==steps)){
 vector<pair<float,int>> order;
 auto level=[](float v){
 float a=abs(v);
 if(a<.03125f)return 0.f;
 if(a<.109375f)return copysignf(.0625f,v);
 if(a<.234375f)return copysignf(.15625f,v);
 if(a<.4375f)return copysignf(.3125f,v);
 if(a<.75f)return copysignf(.5625f,v);
 if(a<1.25f)return copysignf(.9375f,v);
 if(a<2.125f)return copysignf(1.5625f,v);
 return copysignf(2.6875f,v);
 int k=clamp(int(round(log2f(a)*1.f)), -4, 2);
 return copysignf(exp2f(k/1.f),v);};
 for(int i=0;i<N;i++)if(!frozen[i])order.emplace_back(-abs(b[i])*powf(q[i]+1.e-12f,.25f)/(1+abs(b[i]-level(b[i]))/(.01f+abs(b[i]))),i);
 sort(order.begin(),order.end());
 int target=round(((H-cut)*(F+H-cut+1))*pow(max(0.f,(1.f-ph)/.58f),1.65f));
 for(int i=0;i<int(order.size())-target;i++){
 int u=order[i].second;frozen[u]=true;b[u]=level(b[u]);}
 }}
 #pragma omp single
 if(step%4000==0||step==steps||step==1000){
 auto f=fopen((file+".tmp").c_str(),"wb");fwrite(&W,1,sizeof W,f);fclose(f);rename((file+".tmp").c_str(),file.c_str());
 cerr<<step<<" ";eval(200,1000000);}
 }}
}
