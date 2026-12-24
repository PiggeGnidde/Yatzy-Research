#define HUMAN
#include "model.h"
#include <immintrin.h>
const int N=49152;
using X=array<signed char,16>;
X datax[512][N];F basev[2][N],loss[2][N];
W hint;
vector<int> valid;int multi[512]={};
void load(){
 vector<Sample> samples;ifstream in("training",ios::binary);Sample s;while(in.read((char*)&s,sizeof s))samples.push_back(s);
 shuffle(samples.begin(),samples.end(),mt19937(783));int n[2]={};
 for(auto &e:samples){int r=!!e.r;if(n[r]>=N)continue;int j=n[r]++;
 basev[r][j]=baseline(e.i,e.m,e.r);loss[r][j]=e.loss;
 features(e.i,e.m,e.b,e.r,[&](int f,int a,int v){datax[r*H+f][j][a]=v;if(v!=1)multi[r*H+f]=1;});
 }
 assert(n[0]==N&&n[1]==N);
 for(int j=0;j<names.size();j++)if(names[j].size())if(j!=259&&j!=55&&j!=46&&j!=47&&j!=53&&j!=56&&j!=68&&j!=51)valid.push_back(j);
}
struct Move{int a,b;float u,v;double diff;};
struct GA{
 F cur[2][N];W w={};mt19937 rng;int rnd(int n){return rng()%n;}
 __m512 inc(int j,int i,float z){return _mm512_mul_ps(_mm512_set1_ps(z),_mm512_cvtepi32_ps(_mm512_cvtepi8_epi32(_mm_loadu_si128((__m128i*)datax[j][i].data()))));}
 int best(__m512 a){float x=_mm512_reduce_max_ps(a);return __builtin_ctz(_mm512_cmpeq_ps_mask(a,_mm512_set1_ps(x)));}
 double eval(Move q,int l,int n,bool update=false){
 int r=q.a>=H;double d=0;
 for(int i=l;i<l+n;i++){
 auto p=_mm512_loadu_ps(cur[r][i].data());auto a=_mm512_add_ps(p,inc(q.a,i,q.u));
 if(q.b>=0)a=_mm512_add_ps(a,inc(q.b,i,q.v));
 d+=loss[r][i][best(a)]-loss[r][i][best(p)];
 if(update)_mm512_storeu_ps(cur[r][i].data(),a);
 }
 if(update){w[q.a]+=q.u;if(q.b>=0)w[q.b]+=q.v;}
 return d*(r?2:1);
 }
 double score(){double y=0;for(int r=0;r<2;r++)for(int i=0;i<N;i++)y+=(r?2:1)*loss[r][i][best(_mm512_loadu_ps(cur[r][i].data()))];return y*15/N;}
 float weight(int j){if(hint[j]&&rnd(3)==0)return round(hint[j]*16)/16;float x=ldexpf(1.0f,rnd(8)-4)*(1+rnd(4));return rnd(2)?x:-x;}
 void run(int seed){
 rng.seed(seed+912);memcpy(cur,basev,sizeof cur);
 auto put=[&](int a,float v){eval({a,-1,v,0},0,N,true);};


 put(265,7);put(7,-13);put(54,-20);
 auto binary=[&](int j){return multi[j]==0;};
 auto newweight=[&](int j){if(!binary(j))return rnd(2)?1:-1;return (rnd(2)?1:-1)*(1+rnd(j>=H?25:15));};
 for(int K:{5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100}){
 W fixed=w;
 if(K==10){
 put(353,16);put(364,14);put(419,21);put(260,1);put(378,1);
 }
 int rounds=K==5?0:K==10&&seed<4?0:460;
 for(int gen=0;gen<rounds;gen++){
 vector<int> active;for(int j:valid)if(w[j]&&!fixed[j])active.push_back(j);int size=2;for(auto val:w)if(val)size++;
 vector<Move> pool;
 int l=rnd(N-1024);
 for(int t=0;t<100;t++){
 int a=active.empty()?7:active[rnd(active.size())],b=-1;
 float u=0,v=0;
 if(active.empty()||rnd(100)<(gen%4==0?80:42)){
 int j=valid[rnd(valid.size())];if(w[j])continue;
 if(size<K){a=j;u=newweight(j);}
 else{if((a>=H)!=(j>=H))continue;b=j;v=newweight(j);u=-w[a];}
 }else{
 if(!binary(a))u=-2*w[a];else{
 u=rnd(2)?newweight(a)-w[a]:(rnd(2)?1:-1)*(1+rnd(4));
 if(abs(w[a]+u)>30||w[a]+u==0)continue;
 }
 }
 Move q{a,b,u,v};q.diff=eval(q,l,1024);if(q.diff<0)pool.push_back(q);
 }
 sort(pool.begin(),pool.end(),[](auto &a,auto &b){return a.diff<b.diff;});
 double low=0;Move champ{};
 for(int t=0;t<min(3,(int)pool.size());t++){double d=eval(pool[t],0,N);if(d<low)low=d,champ=pool[t];}
 if(low<0)eval(champ,0,N,true);
 }
 string file="B/"+to_string(seed)+"-"+to_string(K);
 int nn=2;for(float v:w)nn+=v!=0;
 while(nn<K){
 double best=1e99;int pos=-1,wt=0;
 for(int ix=0;ix<180;ix++){int j=valid[rnd(valid.size())];if(w[j])continue;int z=newweight(j);double y=eval({j,-1,(float)z,0},0,N);if(y<best)best=y,pos=j,wt=z;}
 put(pos,wt);nn++;
 }
 ofstream out(file+".w");int ct=2;for(int j:valid)if(w[j]){out<<j<<" "<<w[j]<<" "<<names[j]<<"\n";ct++;}
 #pragma omp critical
 cout<<file<<" "<<ct<<" "<<score()<<endl;
 }
 }
};
int main(){
 init();hint=initial();load();
 #pragma omp parallel for num_threads(8)
 for(int i=0;i<8;i++){auto a=make_unique<GA>();a->run(i);}
}
