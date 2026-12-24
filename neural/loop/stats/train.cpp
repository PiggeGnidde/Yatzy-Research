#include <bits/stdc++.h>
using namespace std;
using B=uint8_t;
using U=uint64_t;
struct Pair{U x,y;float gap,teacher;};
struct Gene{int x[6];unsigned a,b;int h,k;float merit;};
constexpr int S=4096, ROUNDS=4, M=560;
int endreg=64;
alignas(64) B col[M][S*2];
alignas(64) float weight[S],res[S];
vector<Pair> dataSet;
vector<float> pred;
vector<B> hist[M];
mt19937 rng;int R(int n){return rng()%n;}
int mode;
float wt(float v,float d){return mode==0?1/(1+.075f*d*d):mode==1?1/(1+v*v*3):1/(1+.3f*d*d);}
float err(float v,float d){float lim=mode==0?25.f:mode==1?.8f:4.f;return clamp(d-v,-lim,lim);}
int wire(){return endreg>64&&R(10)<4?64+R(endreg-64):R(64);}
Gene fresh(){
 Gene t{};for(auto &u:t.x)u=wire();
 t.a=R(65536);t.b=R(65536);return t;
}
Gene breed(Gene a,Gene b){
 if(!R(4)){for(int i=3;i<6;i++)a.x[i]=b.x[i];a.b=b.b;}
 int count=1+R(3);
 for(int j=0;j<count;j++){
 int k=R(10);auto &u=R(2)?a.a:a.b;
 if(k<4)a.x[R(6)]=wire();
 else if(k<8)u^=1u<<R(16);
 else if(k==8)u^=257<<R(8);
 else u=R(65536);}
 return a;
}
inline pair<B,B> run(const Gene&g,B a,B b,B c,B d,B e,B f){
 unsigned x=0,y=0;
 for(int k=0;k<4;k++){
 unsigned i=(a>>k&1)|((b>>k&1)<<1)|((c>>k&1)<<2)|((y<<1>>k&1)<<3);
 unsigned j=(d>>k&1)|((e>>k&1)<<1)|((f>>k&1)<<2)|((x<<1>>k&1)<<3);
 x|=((g.a>>i)&1)<<k;y|=((g.b>>j)&1)<<k;
 }
 return {x,y};
}
void sample(){
 for(int i=0;i<S;i++){
 int j=R(dataSet.size());auto &p=dataSet[j];float v=pred[j],d=p.teacher;
 weight[i]=wt(v,d);res[i]=weight[i]*err(v,d);
 for(int t=0;t<64;t++){col[t][2*i]=(p.x>>t&1)*15;col[t][2*i+1]=(p.y>>t&1)*15;}
 for(int t=64;t<endreg;t++){col[t][2*i]=hist[t][2*j]<<1;col[t][2*i+1]=hist[t][2*j+1]<<1;}
 }}
void fit(Gene &g){
 alignas(64) B x[2*S],y[2*S];
 auto a=col[g.x[0]],b=col[g.x[1]],c=col[g.x[2]],d=col[g.x[3]],e=col[g.x[4]],f=col[g.x[5]];
 #pragma omp simd
 for(int i=0;i<2*S;i++){auto o=run(g,a[i],b[i],c[i],d[i],e[i],f[i]);x[i]=o.first>>3;y[i]=o.second>>3;}
 float aa=10,bb=10,ab=0,ar=0,br=0;
 #pragma omp simd reduction(+:aa,bb,ab,ar,br)
 for(int i=0;i<S;i++){
 float u=x[2*i]-x[2*i+1],v=y[2*i]-y[2*i+1];
 aa+=weight[i]*u*u;bb+=weight[i]*v*v;ab+=weight[i]*u*v;ar+=res[i]*u;br+=res[i]*v;}
 float det=aa*bb-ab*ab;
 float h=(ar*bb-br*ab)/det,k=(br*aa-ar*ab)/det;
 auto quant=[](float v){
 int top=mode==0?16384:mode==1?256:2048;
 int q=min(top,int(abs(v)*1024+.5f));if(q<8)return 0;
 int r=1<<(31-__builtin_clz(q));return (v<0?-1:1)*(q*2>=r*3?r*2:r);};
 g.h=quant(h);g.k=quant(k);h=g.h/1024.f;k=g.k/1024.f;
 g.merit=2*(ar*h+br*k)-aa*h*h-bb*k*k-2*ab*h*k;
}
float validate(Gene&g,bool apply){
 float gain=0;
 for(int i=0;i<dataSet.size();i++){
 auto &p=dataSet[i];
 auto get=[&](int side){auto z=side?p.y:p.x;auto w=[&](int j)->B{return j<64?((z>>j&1)*15):hist[j][2*i+side]<<1;};
 auto [x,y]=run(g,w(g.x[0]),w(g.x[1]),w(g.x[2]),w(g.x[3]),w(g.x[4]),w(g.x[5]));
 if(apply){hist[endreg][2*i+side]=x;hist[endreg+1][2*i+side]=y;}
 return (x>>3)*g.h+(y>>3)*g.k;};
 float h=(get(0)-get(1))/1024.f,v=pred[i],d=p.teacher;
 gain+=wt(v,d)*h*(2*err(v,d)-h);
 if(apply)pred[i]+=h;}
 return gain;
}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"rb");Pair x;while(fread(&x,sizeof(x),1,f))dataSet.push_back(x),pred.push_back(x.gap);
 mode=atoi(argv[2]);rng.seed(atoi(argv[3]));int count=atoi(argv[4]);
 if(argc>5){ifstream in(argv[5]);Gene g{};while(in>>g.x[0]){for(int j=1;j<6;j++)in>>g.x[j];in>>g.a>>g.b>>g.h>>g.k;
 for(int j=0;j<2;j++)hist[endreg+j].resize(dataSet.size()*2);int h=g.h,k=g.k;g.h=g.k=0;validate(g,true);endreg+=2;}}
 for(int n=0;n<count;n++){
 constexpr int P=48,E=8;Gene pop[P];for(auto &g:pop)g=fresh();
 for(int it=0;it<14;it++){
 if(it%5==0)sample();for(auto &g:pop)fit(g);
 partial_sort(pop,pop+E,pop+P,[](const Gene&a,const Gene&b){return a.merit>b.merit;});
 if(it!=13)for(int j=E;j<P;j++)pop[j]=R(8)?breed(pop[R(E)],pop[R(E)]):fresh();}
 float best=0;Gene g{};
 for(int j=0;j<4;j++){float v=validate(pop[j],false);if(v>best)g=pop[j],best=v;}
 if(best==0)continue;
 for(int j=0;j<2;j++)hist[endreg+j].resize(dataSet.size()*2);
 validate(g,true);endreg+=2;
 for(auto j:g.x)cout<<j<<" ";cout<<g.a<<" "<<g.b<<" "<<g.h<<" "<<g.k<<endl;
 cerr<<n<<" "<<best<<endl;
 }return 0;}
