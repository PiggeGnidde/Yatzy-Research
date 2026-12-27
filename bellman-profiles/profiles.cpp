#include "policy.h"
#include "dp.h"
int codes[7776][256];
#include "rules.h"
struct Node{int f,t,l,r;float v;};
Node trees[2][110][96];vector<Rule> rules;
int play(State&s,int level){
 if(level==-1||s.len==1)return 0;
 int j0=s.B;
 if(level==0)return j0;
 if(level<100){
 Match p[3];for(int j=0;j<s.len;j++)if(j!=j0)p[j]=Match(s,j);
 for(int l=0;l<min(level,(int)rules.size());l++)for(int j=0;j<s.len;j++)if(p[j].fits(rules[l]))return j;
 return j0;
 }
 float best=1e6;
 for(int j=0;j<s.len;j++){
 auto x=features(s,j);float v=0;
 for(int l=0;l<level-100;l++){
 auto tr=trees[!!s.r][l];int a=0;
 while(tr[a].f>=0){auto &p=tr[a];a=x[p.f]<=p.t?p.l:p.r;}
 v+=tr[a].v;}
 if(v<best)best=v,j0=j;}
 return j0;
}
int main(int argc,char**argv){
 init();State dummy(0,32767,0,1);Match test(dummy,0);
 ifstream in("rules");Rule r;while(in>>r.a>>r.h>>r.c)rules.push_back(r);
 for(int k=0;k<2;k++){ifstream model("forest"+to_string(k));for(int l=0;l<110;l++){
 int n;model>>n;assert(model&&n<=96);for(int i=0;i<n;i++){auto &a=trees[k][l][i];model>>a.f>>a.t>>a.l>>a.r>>a.v;}}}


auditsetup();
 for(int i=0;i<7776;i++)for(int k=0;k<256;k++){
 auto c=h[base[i]];for(int u=1;u<=6;u++)c[u]=k>>u&1?(k&128?1:c[u]):0;
 codes[i][k]=ids[c];}

assert(abs(V[32767][0]-248.439989)<1e-5);
using Key=long long;
unordered_map<Key,int> book;
int N=atoi(argv[1]);
vector<vector<pair<Key,double>>> training(N);
for(int mode=-1; mode<12; mode++){
 vector<array<double,10>> rows(N);
 #pragma omp parallel for schedule(dynamic,50)
 for(int g=0;g<N;g++){
 auto &z=rows[g];mt19937 rng((mode<0?120000001:130000001)+g);int m=32767,b=0;
 while(m){
 double d[3][462]={},fin[462]={};int pol[3][462]={};
 for(int z=m;z;z&=z-1){
 int l=__builtin_ctz(z);auto w=V[m^(1<<l)];
 for(int q=210;q<462;q++){int p=D[lookup[q]].p[l];double v=p+w[l<6?min(63,b+p):min(63,b)];if(z==m||v>d[0][q])d[0][q]=v,pol[0][q]=l;}
 }
 double ev[3][462]={};
 for(int r=1;r<=2;r++){
 copy(d[r-1],d[r-1]+462,d[r]);
 for(int q=209;q>=0;q--){double s=0;for(int u:child[q])s+=d[r][u];d[r][q]=s/6;}
 copy(d[r],d[r]+462,ev[r]);
 iota(pol[r],pol[r]+462,0);
 for(int q=0;q<210;q++)for(int u:child[q])if(d[r][q]>d[r][u])d[r][u]=d[r][q],pol[r][u]=pol[r][q];
 }
 int i=roll(rng);
for(int r=2;r>=0;r--){

 State t(i,m,b,r);
 auto loss=[&](int j){
 int k=t.A[j].k,p=r?0:D[i].p[k];
 return r?d[r][base[i]]-ev[r][codes[i][k]]:d[0][base[i]]-p-V[m^(1<<k)][k<6?min(63,b+p):min(63,b)];
 };
 int j=0,alt=1;
 Key key=(((Key(m)*64+min(63,b))*3+r)*462+base[i]);
 if(mode==-1 && loss(0)>1e-8)training[g].push_back({key,loss(0)});
 int kind=mode<0?0:mode%6;
 bool exact=(kind==2||kind==4||kind==5)&&t.n<=(kind==5?3:2);
 bool recall=(kind==1||kind==4||kind==5)&&book.count(key);
 if(exact||recall)z[6]++;
 else if((kind==3||kind>=4)&&t.len>1){
 z[6]++;j=play(t,210);alt=j==0?1:0;
 }
 double L=exact||recall?0:loss(j);
 int a=t.A[j].k;
 if(exact||recall){
 // Resolve an optimal action for a memorized key or calculated endgame.
 a=pol[r][base[i]];
 if(loss(0)<1e-8)a=r?codes[i][t.A[0].k]:t.A[0].k;
 }
 z[7]+=(loss(0)-L>1e-8);z[8]+=(loss(0)-L< -1e-8);
 if(mode>=6&&L>0.5&&t.len>1){
 z[3]++;double nl=loss(alt);z[4]+=L-nl;z[5]+=(nl>L+1e-8);
 L=nl;a=t.A[alt].k;
 }
 z[0]+=L;z[1]+=(L>1e-8);z[2]+=L*(t.n<=2);
 if(r){
 int u=roll(rng);
 if(exact||recall){
 auto c=h[a];int p=0,mul=1;
 for(int x=1;x<=6;x++)for(int l=0;l<c[x];l++)p+=(x-1)*mul,mul*=6;
 i=p+u%(7776/mul)*mul;
 }else draw(i,a,u);
 }else{int v=D[i].p[a];if(a<6)b+=v;m^=1<<a;}
 }}z[9]=z[1]==0;
 }
 if(mode<0){
 unordered_map<Key,double> totals;
 for(auto &g:training)for(auto [k,v]:g)totals[k]+=v;
 vector<pair<double,Key>> rank;
 for(auto [k,v]:totals)rank.emplace_back(v,k);
 sort(rank.rbegin(),rank.rend());
 for(int p=0;p<10000;p++)book[rank.at(p).second]=1;
 continue;}
 cout<<mode;for(int l=0;l<10;l++){double u=0,v=0;for(auto &z:rows)u+=z[l],v+=z[l]*z[l];u/=N;
 cout<<" "<<u;if(!l)cout<<" "<<1.96*sqrt((v/N-u*u)/(N-1));}cout<<endl;
 }}
