#include <bits/stdc++.h>
using namespace std;
using Bits=uint64_t;
struct Pair{Bits x,y;float gap,teacher;};
struct G{int a,b,op;};
constexpr int S=8192,L=9;
struct DNA{G g[L];float score;uint64_t table;int step;};
vector<Pair>D;
vector<float> pred;
mt19937 rng;int R(int n){return rng()%n;}
int ops[]={2,4,6,7,8,9,11,13,14,12,12,12,12};
G gate(int i){return {R(48+i),R(48+i),ops[R(size(ops))]};}
DNA fresh(){DNA u{};for(int i=0;i<L;i++)u.g[i]=gate(i);return u;}
DNA breed(DNA a,DNA b){
 for(int i=0;i<L;i++)if(!R(4))a.g[i]=b.g[i];
 int n=1+R(3);
 while(n--){int i=R(L);auto &h=a.g[i];switch(R(4)){
 case 0:h.a=R(48+i);break;case 1:h.b=R(48+i);break;case 2:h.op=gate(i).op;break;default:h=gate(i);}}
 return a;
}
int code(DNA &t,Bits x){
 int j=48;
 for(auto h:t.g){int a=x>>h.a&1,b=x>>h.b&1;
 x|=Bits((h.op>>((a<<1)|b))&1)<<j++;}
 return x>>(j-6);
}
alignas(64) uint8_t input[48+L][2*S];
float residual[S],wt[S];
void sample(){
 for(int i=0;i<S;i++){
 int j=R(D.size());auto &s=D[j];
 for(int k=0;k<48;k++){input[k][2*i]=s.x>>k&1;input[k][2*i+1]=s.y>>k&1;}
 float v=pred[j],d=s.teacher;
 wt[i]=1.f/(1+.075f*d*d);residual[i]=wt[i]*clamp(d-v,-25.f,25.f);
 }}
void fit(DNA &u){
 for(int i=0;i<L;i++){
 G g=u.g[i];auto x=input[g.a],y=input[g.b],z=input[48+i];
 #define OP(K,F) case K:for(int j=0;j<2*S;j++){int a=x[j],b=y[j];z[j]=(F);}break;
 switch(g.op){
 OP(2,!a&b) OP(4,a&!b) OP(6,a^b) OP(7,!(a&b)) OP(8,a&b) OP(9,!(a^b)) OP(11,!a|b) OP(13,a|!b) OP(14,a|b) OP(12,a)}
 }
 alignas(64) uint8_t c[2*S]={};for(int k=0;k<6;k++)for(int j=0;j<S*2;j++)c[j]|=input[48+L-6+k][j]<<k;
 float r[64]={},w[64]={};
 for(int j=0;j<S;j++){int a=c[2*j],b=c[2*j+1];if(a==b)continue;r[a]+=residual[j];r[b]-=residual[j];w[a]+=wt[j];w[b]+=wt[j];}
 u.score=-1e9;
 for(int shift=8;shift<=16384;shift*=2)for(int sign:{-1,1}){
 float h=sign*shift/1024.f,gain=0;uint64_t t=0;
 for(int k=0;k<64;k++){float v=2*r[k]*h-h*h*(w[k]+10);if(v>0){t|=1ull<<k;gain+=v;}}
 if(gain>u.score){u.score=gain;u.table=t;u.step=sign*shift;}
 }}
float validate(DNA &u,bool apply=false){
 float gain=0;
 for(int i=0;i<D.size();i++){auto &s=D[i];int a=u.table>>code(u,s.x)&1,b=u.table>>code(u,s.y)&1;
 float v=pred[i],h=(a-b)*u.step/1024.f;
 gain+=h*(2*clamp(s.teacher-v,-25.f,25.f)-h)/(1+.075f*s.teacher*s.teacher);
 if(apply)pred[i]+=h;}
 return gain;
}
int main(int argc,char**argv){
 rng.seed(atoi(argv[2]));FILE*f=fopen(argv[1],"rb");Pair x;while(fread(&x,sizeof(x),1,f))D.push_back(x),pred.push_back(x.gap);
 constexpr int P=48,E=8;DNA pool[P];
 for(int round=0;round<160;round++){
 for(auto &t:pool)t=fresh();
 auto cmp=[](auto &a,auto &b){return a.score>b.score;};
 for(int gen=0;gen<12;gen++){
 if(gen%3==0)sample();
 for(auto &t:pool)fit(t);
 partial_sort(pool,pool+E,pool+P,cmp);
 if(gen!=11)for(int j=E;j<P;j++)pool[j]=R(7)?breed(pool[R(E)],pool[R(E)]):fresh();
 }
 float best=-1e9;DNA win{};
 for(int i=0;i<E;i++){float gain=validate(pool[i]);if(gain>best)best=gain,win=pool[i];}
 if(best<=0)continue;validate(win,true);
 cout<<L<<" "<<win.step<<" "<<win.table;for(auto g:win.g)cout<<" "<<g.a<<" "<<g.b<<" "<<g.op;cout<<endl;
 double regret=0;for(int i=0;i<D.size();i++)if(pred[i]*D[i].teacher<0)regret+=abs(D[i].teacher);
 cerr<<round+1<<" "<<best<<" "<<regret<<endl;
 }}
