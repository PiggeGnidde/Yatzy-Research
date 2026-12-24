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


int level=atoi(argv[1]);double picked[3]={},miss[3]={},fails[3]={},total=0;
auditsetup();
 for(int i=0;i<7776;i++)for(int k=0;k<256;k++){
 auto c=h[base[i]];for(int u=1;u<=6;u++)c[u]=k>>u&1?(k&128?1:c[u]):0;
 codes[i][k]=ids[c];}
int N=12000;
#pragma omp parallel for reduction(+:picked,miss,fails,total) schedule(dynamic,50)
for(int g=0;g<N;g++){
 mt19937 rng(17095782+g);int m=32767,b=0;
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
 State t(i,m,b,r);int j=play(t,level);double best=1e6;
 for(int l=0;l<t.len;l++){int k=t.A[l].k;int p=r?0:D[i].p[k];
 double regret=r?d[r][base[i]]-ev[r][codes[i][k]]:d[0][base[i]]-p-V[m^(1<<k)][k<6?min(63,b+p):min(63,b)];
 if(j==l)picked[r]+=regret;
 best=min(regret,best);}
 miss[r]+=best;fails[r]+=(best>1e-6);
 int k=t.A[j].k;if(r)draw(i,k,roll(rng));else{int v=D[i].p[k];total+=v;if(k<6)b+=v;m^=1<<k;}
 }}total+=50*(b>=63);}
cout<<level<<" "<<total/N;for(int r=2;r>=0;r--)cout<<" "<<picked[r]/N<<" "<<miss[r]/N<<" "<<fails[r]/N/15;cout<<endl;}
