// Each 2-input lookup table uses truth-table bit a+2*b.
// Genes are gate source, source, table triplets, followed by D and alarm taps.
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <random>
#include <vector>
using namespace std;
constexpr int R=7,G=24,A=2,K=1<<A, P=32,GEN=350;
struct Net { int w[3*G+R+A]; };
int limit(int i){return i>=3*G?G+R:i%3==2?16:R+i/3;}
mt19937 rng;
int rnd(int n){return rng()%n;}
int step(const Net& z,int& state) {
 unsigned b=state;
 for(int i=0;i<3*G;i+=3){
  int ix=((b>>z.w[i])&1)+2*((b>>z.w[i+1])&1);
  b |= unsigned((z.w[i+2]>>ix)&1)<<(R+i/3);
 }
 int out=0;
 for(int i=0;i<R+A;i++) out|=((b>>z.w[3*G+i])&1)<<i;
 state=out%128;
 return out>>R;
}
struct Member { Net z; double fitness; };
vector<double> y,n;
double fit(const Net &z, bool emit=false) {
 int st=0; double successes[K]={}, trials[K]={};
 int seen[1<<R]={}, seq[1<<R], d=0;
 while(!seen[st]){
   seen[st]=d+1;
   seq[d++]=step(z,st);
 }
 int pos=0, repeat=seen[st]-1;
 for(int i=0;i<int(y.size());i++) {
  int a=seq[pos++];
  if(pos==d) pos=repeat;
  successes[a]+=y[i]; trials[a]+=n[i];
 }
 double loss=0;
 if(emit) cout<<' '<<repeat<<' '<<d-repeat;
 for(int a=0;a<K;a++){
  double p=(successes[a]+0.5)/(trials[a]+1);
  loss-=successes[a]*log2(p)+(trials[a]-successes[a])*log2(1-p);
  if(emit) cout<<' '<<p;
 }
 if(emit) {
   for(int i:z.w) cout<<' '<<i;
   cout<<'\n';
 }
 return -loss;
}
int main(int argc,char**){
 cout<<setprecision(14);
 double a,b;while(cin>>a>>b){y.push_back(a);n.push_back(b);}
 for(int seed=1;seed<=20;seed++){
  rng.seed(seed);
  array<Member,P> pop;
  for(auto &m:pop){
   for(int i=0;i<3*G+R+A;i++) m.z.w[i]=argc>1 ? 0 : rnd(limit(i));
   m.fitness=fit(m.z);
  }
  for(int gen=0;gen<=GEN;gen++){
   stable_sort(pop.begin(),pop.end(),[](auto& a,auto& b){return a.fitness>b.fitness;});
   if(!gen||gen==GEN){cout<<seed<<' '<<gen;fit(pop[0].z,true);}
   if(gen==GEN)break;
   // Keep one elite and generate offspring of the top eight, including neutral mutations.
   auto prev=pop;
   for(int i=1;i<P;i++){
    auto &m=pop[i];m.z=prev[rnd(8)].z;
    int mutations=1+rnd(5);
    while(mutations--){int j=rnd(3*G+R+A);m.z.w[j]=rnd(limit(j));}
    m.fitness=fit(m.z);
   }
  }
 }
}
