#include "policy.h"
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
 int N=atoi(argv[1]);unsigned seed=atoi(argv[2]);
 for(int arg=3;arg<argc;arg++){
 int level=atoi(argv[arg]);long long sum=0,sq=0,bonus=0;
 #pragma omp parallel for reduction(+:sum,sq,bonus)
 for(int g=0;g<N;g++){
 mt19937 rng(seed+g);int m=32767,b=0,t=0;
 while(m){int i=roll(rng);for(int r=2;r;r--){State s(i,m,b,r);int k=s.A[play(s,level)].k;draw(i,k,roll(rng));}
 State s(i,m,b,0);int a=s.A[play(s,level)].k;assert(m>>a&1);int v=D[i].p[a];if(a<6)b+=v;t+=v;m^=1<<a;}
 if(b>=63)t+=50,bonus++;sum+=t;sq+=t*t;}
 double avg=1.*sum/N;
 cout<<level<<" "<<N<<" "<<fixed<<setprecision(6)<<avg<<" "<<1.96*sqrt((1.*sq/N-avg*avg)/(N-1))<<" "<<1.*bonus/N<<endl;
 }}
