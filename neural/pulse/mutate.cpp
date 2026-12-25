#include "policy.h"
void save(Tree&t,string name){
 ofstream out(name);out<<t.q.size()<<"\n";
 for(auto&u:t.q)out<<u.f<<" "<<u.t<<" "<<u.l<<" "<<u.h<<" "<<u.v<<"\n";
}
struct Gain{double s[3]={},ss[3]={};};
int main(int argc,char**argv){
 setup();readV();load(argv[1]);mt19937 rng(31871);
 for(int gen=1;gen<=3;gen++){
 unordered_map<Node*,Gain> rewards;
 for(int g=0;g<atoi(argv[3]);g++){
 int m=32767,r=63;
 for(int d=0;d<15;d++){
 int j=roll(0,rng);float t[465]={};teach(m,r,t);
 for(int k=2;k>=0;k--){
 auto value=[&](int u){return u<210?t[210*(k-1)+u]:t[ids[j][u-210]]+score[u-210][j];};
 tracing=true;nv=0;int u=play(m,r,j,k);tracing=false;double b=value(u);
 for(int l=0;l<nv;l++){
 Node* a0=visited[l];if(find(visited,visited+l,a0)!=visited+l)continue;
 int old=a0->v;auto&prof=rewards[a0];
 bool hold=less<Node*>()(a0,H.q.data()+H.q.size())&&!less<Node*>()(a0,H.q.data());
 for(int v=0;v<=1+hold;v++)if(v!=old){
 a0->v=v;double gain=value(play(m,r,j,k))-b;
 prof.s[v]+=gain;prof.ss[v]+=gain*gain;}
 a0->v=old;}
 if(u<210)j=roll(u,rng);else{int i=u-210;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}
 }}}
 int count=0;
 for(auto& [a0,b]:rewards){double best=0;int next=a0->v;
 for(int v=0;v<3;v++){double f=b.s[v]-atof(argv[4])*sqrt(b.ss[v]);if(f>best)next=v,best=f;}
 if(next!=a0->v){a0->v=next;count++;}}
 string n=string(argv[2])+to_string(gen);
 save(H,"h"+n);for(int z=0;z<4;z++)save(R[z],"r"+n+"_"+to_string(z));
 cout<<n<<" "<<count<<endl;
 }}
