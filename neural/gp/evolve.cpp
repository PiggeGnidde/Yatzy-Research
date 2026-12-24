#include "gp.h"
#include <random>
struct Row{int16_t x[I];float base,t;};
using Col=vector<short>;
Col regis[256];vector<int> groups;vector<float> pred,teacher;
mt19937 rng;int R(int n){return rng()%n;}
struct Tree{int len; Gene g[4];float merit;};
constexpr int S=4096,MAX=4;
alignas(64) short X[256][S*2];alignas(64) float Wt[S],Tar[S];int root,room;
void sample(float temperature){
 for(int i=0;i<S;i++){
 int u=R(groups.size()-1),lo=groups[u],hi=groups[u+1];
 int a=lo,b=-1;float top=-1e9,second=-1e9;
 bool perturb=R(5)==0;
 for(int k=lo;k<hi;k++){float v=pred[k]+(perturb?temperature*(R(4096)/1024.f-2):0);
 if(v>top)b=a,a=k,second=top,top=v;else if(v>second)b=k,second=v;}
 if(R(2)){
 int d=-1;float score=-1e9;
 for(int k=lo;k<hi;k++)if(k!=a&&teacher[k]>score)d=k,score=teacher[k];b=d;}
 float delta=teacher[a]-teacher[b],current=pred[a]-pred[b];
 float cap=max(.5f,temperature*2);
 float target=clamp(delta,-cap,cap);
 if(target*current>0&&abs(delta)>cap&&abs(current)>cap)target=current;
 Tar[i]=clamp(target-current,-2*cap,2*cap);
 Wt[i]=1.f/(1+.5f*abs(current)/temperature);
 for(int j=0;j<root;j++){X[j][2*i]=regis[j][a];X[j][2*i+1]=regis[j][b];}
 }}
void fitness(Tree &p){
 for(int i=0;i<p.len;i++){
 auto g=p.g[i];auto *a=X[g.a],*b=X[g.b],*c=X[root+i];
 #define OP(K) case K:for(int j=0;j<2*S;j++)c[j]=alu(K,a[j],b[j]);break;
 switch(g.op&15){OP(0) OP(1) OP(2) OP(3) OP(4) OP(5) OP(6) OP(7) OP(8) OP(9) OP(10) OP(11) OP(12) OP(13) OP(14) OP(15)}
 }
 auto *v=X[root+p.len-1];float ab=0,aa=0;
 #pragma omp simd reduction(+:ab,aa)
 for(int i=0;i<S;i++){float d=(v[2*i]-v[2*i+1])/256.f;aa+=Wt[i]*d*d;ab+=Wt[i]*Tar[i]*d;}
 aa+=.02f;float best=-1e9;int scale=0;
 for(int k=1;k<16;k++){float s=add(k,256)/1024.f;
 float gain=2*s*ab-s*s*aa;
 if(gain>best)best=gain,scale=k;}
 p.g[p.len-1].op=(p.g[p.len-1].op&15)+16*scale;
 p.merit=best/(1+.24f*(p.len-1));
}
int source(){return R(10)<7?R(I):R(root);}
Gene randomgene(int i){return {(uint8_t)(i?root+i-1:source()),(uint8_t)source(),(uint8_t)R(16)};}
Tree fresh(){
 Tree p{};p.len=1+R(room);
 for(int j=0;j<p.len;j++)p.g[j]=randomgene(j);return p;}
Tree child(Tree p,Tree mate){
 if(R(5)==0&&p.len<room){p.g[p.len-1].op&=15;p.g[p.len]=randomgene(p.len);p.len++;}
 if(R(6)==0&&p.len>1)p.len--;
 for(int i=0;i<p.len;i++){p.g[i].op&=15;if(i<mate.len&&R(4)==0)p.g[i]=mate.g[i],p.g[i].op&=15;}
 int j=R(p.len);Gene &u=p.g[j];int kind=R(5);
 if(kind==0)u.a=source();else if(kind==1)u.b=source();else if(kind==2)swap(u.a,u.b);else if(kind==3)u.op=R(16);else u=randomgene(j);
 // eliminate unused nodes
 bool live[4]={};live[p.len-1]=true;int map[4]={};
 for(int i=p.len-1;i>=0;i--)if(live[i]){for(int t:{p.g[i].a,p.g[i].b})if(t>=root)live[t-root]=true;}
 int n=0;for(int i=0;i<p.len;i++)if(live[i]){auto g=p.g[i];map[i]=root+n;
 if(g.a>=root)g.a=map[g.a-root];if(g.b>=root)g.b=map[g.b-root];p.g[n++]=g;}p.len=n;return p;
}
void apply(Gene g){
 auto &a=regis[g.a],&b=regis[g.b],&c=regis[root++];int k=g.op>>4;c.resize(a.size());
 for(int i=0;i<(int)c.size();i++){c[i]=alu(g.op&15,a[i],b[i]);pred[i]+=add(k,c[i])/1024.f;}}
double loss(){
 double l=0;for(int i=1;i<groups.size();i++){
 int lo=groups[i-1],hi=groups[i],a=lo,b=lo;
 for(int j=lo+1;j<hi;j++){if(pred[j]>pred[a])a=j;if(teacher[j]>teacher[b])b=j;}
 l+=teacher[b]-teacher[a];}return 15*l/24000;}
int main(int argc,char**argv){
 string base=argv[1],out=argv[2];int budget=atoi(argv[3]),seed=atoi(argv[4]);rng.seed(seed);
 Program p;p.load(base+".bin");int limit=min(256-I,int((budget-p.base.size())/3));root=I;
 FILE* fp=fopen((base+".dat").c_str(),"rb");int n;
 for(int i=0;i<I;i++)regis[i].reserve(1600000);
 while((n=fgetc(fp))!=EOF){
 groups.push_back(pred.size());Row r[48];if(fread(r,sizeof(Row),n,fp)!=n)abort();
 for(int i=0;i<n;i++){for(int j=0;j<I;j++)regis[j].push_back(r[i].x[j]);pred.push_back(r[i].base);teacher.push_back(r[i].t);}}
 groups.push_back(pred.size());fclose(fp);
 int rounds=0;cerr<<"start "<<loss()<<endl;
 while(p.code.size()<limit){
 room=min({MAX,limit-int(p.code.size()),256-root});
 float temp=p.pure?max(.5f,2.f-0.045f*rounds):.54f;
 sample(temp);
 constexpr int P=96,elite=12;
 Tree pool[P];for(auto &u:pool){u=fresh();fitness(u);}
 auto cmp=[](const Tree&a,const Tree&b){return a.merit>b.merit;};
 for(int it=0;it<10;it++){
 partial_sort(pool,pool+elite,pool+P,cmp);
 for(int i=elite;i<P;i++){pool[i]=R(5)==0?fresh():child(pool[R(elite)],pool[R(elite)]);fitness(pool[i]);}}
 partial_sort(pool,pool+elite,pool+P,cmp);
 // second independent tournament for top candidates
 sample(temp);for(int i=0;i<elite;i++)fitness(pool[i]);sort(pool,pool+elite,cmp);
 auto u=pool[0];for(int i=0;i<u.len;i++){p.code.push_back(u.g[i]);apply(u.g[i]);}
 p.save(out);rounds++;cerr<<rounds<<" "<<p.code.size()<<" "<<loss()<<" "<<u.merit<<endl;
 }return 0;}
