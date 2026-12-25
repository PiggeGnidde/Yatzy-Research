#include "rule.h"
struct A{int u,v,t;};
struct Item{uint64_t x;int v,t;};
struct Set{int lo,hi;};
int main(int argc,char**argv){
 setup();string mode=argv[1];mt19937 rng(624);A h,b[48];vector<Item> items;vector<Set>sets;
 while(fread(&h,sizeof h,1,stdin)){
 int n=h.t;assert(fread(b,sizeof(A),n,stdin)==n);
 if(mode=="first"&&(b[0].u<210||b[0].u>=420))continue;
 if(mode=="both"&&b[0].u>=420)continue;
 int high=-1000000;for(int i=0;i<n;i++)high=max(high,b[i].v);
 int lo=items.size();bool active=false;
 for(int i=0;i<n;i++)if(b[i].v>=high-1408){
 auto [u,v,t]=b[i];bool on=mode=="bonus"?u>=420&&u<456:u<420;active|=on;
 items.push_back({on?signals(h.u,h.v,u):~0ULL,v>>5,t});}
 if(!active||items.size()==lo+1)items.resize(lo);else sets.push_back({lo,int(items.size())});
 }
 cerr<<mode<<" "<<sets.size()<<" "<<items.size()<<endl;
 auto bit=[&](){int u;do u=rng()%63;while(mode=="bonus"?(u>=49&&u<=52||u==45):(u>=52&&u<=60));return u;};
 auto gain=[&](Rule &r,int stride){
 long d[66]={};
 for(int g=0;g<sets.size();g+=stride){
 int v[2]={-100000,-100000},t[2]={},idx[2]={};
 for(int i=sets[g].lo;i<sets[g].hi;i++){
 auto &a=items[i];int q=a.x!=~0ULL&&r.hit(a.x);
 if(a.v>v[q])v[q]=a.v,t[q]=a.t,idx[q]=i;}
 if(v[0]<-90000||v[1]<-90000)continue;
 int z=v[0]-v[1]+(idx[0]<idx[1]);if(z>-32&&z<=32)d[z+32]+=t[1]-t[0];}
 long total=0,best=LONG_MIN,base=0;
 for(int i=-32;i<=32;i++){total+=d[i+32];if(i==0)base=total;long g=total-100*i*i/stride;if(g>best)best=g,r.step=i;}
 return best-base;
 };
 for(int round=0;round<12;round++){
 vector<pair<long,Rule>> pop;
 for(int gen=0;gen<5;gen++){
 int n=pop.size();for(int l=0;l<100;l++){
 Rule r={bit(),bit(),bit(),int(rng()%254+1),0};
 if(n&&l<90){r=pop[rng()%n].second;switch(rng()%4){case 0:r.i=bit();break;case 1:r.j=bit();break;case 2:r.k=bit();break;default:r.op^=1<<(rng()%8);}}
 pop.push_back({0,r});}
 #pragma omp parallel for
 for(int i=n;i<pop.size();i++)pop[i].first=gain(pop[i].second,gen==4?1:19);
 if(gen==4)for(int i=0;i<n;i++)pop[i].first=gain(pop[i].second,1);
 stable_sort(pop.begin(),pop.end(),[](auto&a,auto&b){return a.first>b.first;});
 pop.resize(10);}
 auto [score,r]=pop[0];cout<<r.i<<" "<<r.j<<" "<<r.k<<" "<<r.op<<" "<<r.step<<endl;
 cerr<<round<<" "<<score/(512.*26000)<<endl;
 for(auto &a:items)if(a.x!=~0ULL&&r.hit(a.x))a.v+=r.step;
 }}
