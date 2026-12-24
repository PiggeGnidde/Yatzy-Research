#include "base.h"
const int N=32768*64;
int T[15]={5,10,15,20,25,30,12,22,18,24,15,20,28,30,50};
struct Arc{int to;unsigned char cost[16],hand[15],j;};
vector<Arc> A[N];
bool seen[N];vector<int> lvl[16];
void build(int s){
 if(seen[s])return;seen[s]=1;
 int m=s/64,b=s%64;lvl[__builtin_popcount(m)].push_back(s);
 if(!m)return;
 int nb[15][64]={};auto &r=A[s];
 for(int h=0;h<252;h++){
 double maxv=-1;int j=-1;
 for(int z=m;z;z&=z-1){
 int i=__builtin_ctz(z),p=pts[i][h];double v=p+V[m^(1<<i)][i<6?min(63,b+p):b];if(v>maxv)j=i,maxv=v;
 }
 for(int z=m;z;z&=z-1){
 j=__builtin_ctz(z);
 int p=pts[j][h],u=j<6?min(63,b+p):b;
 if(p+V[m^(1<<j)][u]<maxv-1e-8)continue;
 if(!nb[j][u]){Arc a;a.to=(m^(1<<j))*64+u;a.j=j;memset(a.cost,200,16);r.push_back(a);nb[j][u]=r.size();}
 auto &a=r[nb[j][u]-1];
 for(int i=0;i<15;i++){
 int c=p+T[i]-pts[i][h];if(c<a.cost[i])a.cost[i]=c,a.hand[i]=h;
 }
 }
 }
 for(auto &a:r)build(a.to);
}
int root=32767*64;
int f[N],price[16],adj[32768];
vector<vector<short>> H;vector<vector<short>> L;
int scale=16;
void compute(){
 for(int s:lvl[0])f[s]=(s==63?50:0)*scale;
 for(int k=1;k<=15;k++){
 #pragma omp parallel for schedule(static)
 for(int s:lvl[k]){
 int best=INT_MAX;
 for(auto &a:A[s]){
 int x=INT_MAX;
 #pragma omp simd reduction(min:x)
 for(int i=0;i<16;i++)x=min(x,scale*a.cost[i]+price[i]);
 best=min(best,x+f[a.to]);
 }
 f[s]=best;
 }}
 adj[0]=0;for(int z=1;z<32768;z++)adj[z]=adj[z&(z-1)]+price[__builtin_ctz(z)];
}
void retain(){
 vector<short> l(32768),h(N);
 for(int z=0;z<32768;z++)l[z]=adj[z];
 for(auto &v:lvl)for(int s:v)h[s]=f[s];
 H.push_back(move(h));L.push_back(move(l));
}
int bound(int s,int z){
 int v=0;
 for(int k=0;k<H.size();k++)v=max(v,H[k][s]-L[k][z]);
 return (v+scale-1)/scale;
}
struct Step{int h,j,i;};
Step path1[15];
int opt=77;long long calls;
unordered_map<long long,int> visited;
void dfs(int s,int z,int need,int paid,int d){
 if(paid+bound(s,z)>=opt)return;
 if(!z){
 paid+=(need>0?50:0)+(s==63?50:0);
 if(paid<opt){opt=paid;cout<<"NEW "<<374-opt<<" "<<calls<<endl;
 for(auto [h,j,i]:path1){for(int k=0;k<6;k++)cout<<string(hands[h+210][k],49+k);cout<<" "<<j<<" "<<pts[j][h]<<" "<<i<<" "<<pts[i][h]<<endl;}}
 return;
 }
 long long key=((long long)s*32768+z)*64+need;
 if(visited.count(key)&&visited[key]<=paid)return;
 visited[key]=paid;calls++;
 if(calls%1000000==0)cerr<<"nodes "<<calls<<" "<<opt<<endl;
 struct Move{int estimate,c,to,i,j,h;};
 vector<Move> todo;
 for(auto &a:A[s])for(int x=z;x;x&=x-1){
 int i=__builtin_ctz(x),c=paid+a.cost[i];if(c>=opt)continue;
 int est=c+bound(a.to,z^(1<<i));
 if(est<opt)todo.push_back({est,c,a.to,i,a.j,a.hand[i]});
 }
 sort(todo.begin(),todo.end(),[](auto a,auto b){return a.estimate<b.estimate;});
 for(auto t:todo){
 if(t.estimate>=opt)break;
 path1[d]={t.h,t.j,t.i};dfs(t.to,z^(1<<t.i),max(0,need-(t.i<6?pts[t.i][t.h]:0)),t.c,d+1);
 }
}
#include "init.h"
build(root);for(auto &v:lvl)cerr<<v.size()<<" ";cerr<<endl;
double P[16]={};int best=0;
for(int t=0;t<45;t++){
 for(int i=0;i<15;i++)price[i]=round(P[i]*scale);
 compute();int lb=f[root]-adj[32767];
 int s=root,cnt[16]={};
 while(s>=64){
 bool done=false;
 for(auto &a:A[s]){for(int i=0;i<15;i++)if(f[s]==f[a.to]+scale*a.cost[i]+price[i]){cnt[i]++;s=a.to;done=true;break;}if(done)break;}
 assert(done);
 }
 if(lb>best||t%10==0){retain();best=max(best,lb);}
 cerr<<t<<" "<<lb/16.0<<" ";for(int i=0;i<15;i++)cerr<<price[i]<<",";cerr<<endl;
 double norm=0;for(int i=0;i<15;i++)norm+=pow(cnt[i]-1,2);
 if(!norm)break;
 double alpha=min(4.,(140-lb/16.)/norm)*pow(.928,t);
 for(int i=0;i<15;i++)P[i]+=alpha*(cnt[i]-1);
}
cerr<<"upper "<<374-(best+15)/16<<" matrices "<<H.size()<<endl;
dfs(root,32767,0,0,0);
cerr<<"DONE "<<374-opt<<" "<<calls<<endl;
}
