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

using Key=uint64_t;
struct Trace{Key key=0; int last=0,answer=0; float strength=0;};
struct Memory{
 vector<Trace> data;
 Memory(int size):data(size){}
 Trace &slot(Key k){return data[((k*11400714819323198485ull)>>24)%data.size()];}
 double read(Key k,int g){
 auto &x=slot(k);
 return x.key==k?x.strength*exp2(-(g-x.last)/5000.):0;
 }
 void update(Key k,int g,int ans,int reps){
 auto &x=slot(k);double u=read(k,g);
 if(x.answer!=ans)u*=0.15;
 x={k,g,ans,float(1-(1-u)*pow(0.55,reps))};
 }
};
struct Player{
 struct Stats{int n=0;double sum[3]={},sq[3]={};};
 unordered_map<Key,Stats> evidence;
 bool guarded=false;
 int id,arm;bool noSlip=false;
 Memory exact{10000},patterns{8192};
 long long mistakes=0,reps=0;
 double game(int g,int seed,bool train,int budget=0){
 mt19937 rng(seed),attention(seed+300000000),practice(seed+600000000);
 int m=32767,b=0;double sum=0;
 struct Error{Key k,p;int ans;bool costly;};
 vector<Error> errors;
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
 auto uniform=[&](){return attention()/4294967296.;};
 double slip=uniform(),u=uniform(),w=uniform();
 int j=0;
 if(id>=2)j=play(t,210);
 Key key=(((Key(m)*64+min(63,b))*3+r)*462+base[i]);
 Key pat=1;
 for(int v:{r,(t.n-1)/5,int(t.L>=0),t.len})pat=pat*20+v;
 for(int p=0;p<min(2,t.len);p++){
 auto &act=t.A[p];pat=((pat*20+act.type)*8+act.x)*8+act.c;
 }
 bool mem=id==0||id==3,gen=id!=0;
 bool calc=(id==1||id==3)&&t.n<=2;
 if(guarded){
 // Identify all candidates. Learn net gain over the original recommendation.
 Key context=pat*4+j;
 if(t.len==3){
 auto &a=t.A[2];context=((context*20+a.type)*8+a.x)*8+a.c;
 }
 for(int k=1;k<t.len;k++)context=context*4+min(3,(t.A[0].q-t.A[k].q)/8);
 int original=j;
 auto it=evidence.find(context);
 if(it!=evidence.end()&&it->second.n>=5){
 const auto &v=it->second;double best=0;
 for(int k=0;k<t.len;k++){
 double avg=v.sum[k]/v.n;
 double lower=avg-2*sqrt(max(0.,v.sq[k]/v.n-avg*avg)/(v.n-1));
 if(lower>best){best=lower;j=k;}
 }
 }
 if(train&&!calc){
 auto &v=evidence[context];v.n++;
 for(int k=0;k<t.len;k++){
 double d=loss(original)-loss(k);v.sum[k]+=d;v.sq[k]+=d*d;
 }
 }
 }else if(gen&&u<patterns.read(pat,g))j=patterns.slot(pat).answer;
 if(mem&&w<exact.read(key,g))j=exact.slot(key).answer;
 assert(j<t.len);
 int action=r?codes[i][t.A[j].k]:t.A[j].k;
 if(calc)action=pol[r][base[i]];
 if(!noSlip&&slip<0.01&&t.len>1){
 j=(j+1)%t.len;calc=false;action=r?codes[i][t.A[j].k]:t.A[j].k;
 }
 double L=calc?0:loss(j);sum+=L;
 if(train&&L>1e-8){
 mistakes++;
 int best=0;
 for(int l=1;l<t.len;l++)if(loss(l)<loss(best)-1e-8)best=l;
 errors.push_back({key,pat,best,L>0.5});
 }
 if(r){
 int die=roll(rng),mul=1;i=0;
 for(int x=1;x<=6;x++)for(int l=0;l<h[action][x];l++)i+=(x-1)*mul,mul*=6;
 i+=die%(7776/mul)*mul;
 }else{int v=D[i].p[action];if(action<6)b+=v;m^=1<<action;}
 }}
 if(train){
 vector<int> order(errors.size());iota(order.begin(),order.end(),0);
 shuffle(order.begin(),order.end(),practice);
 for(int n=0;n<(int)errors.size();n++){
 auto e=errors[n];
 bool extra=arm==1?e.costly:arm==2&&order[n]<budget;
 reps+=extra;
 if(id==0||id==3)exact.update(e.k,g,e.ans,1+extra);
 if(id!=0)patterns.update(e.p,g,e.ans,1+extra);
 }
 }
 return sum;
 }
};
int main(){
 init();State dummy(0,32767,0,1);Match test(dummy,0);
 ifstream in("rules");Rule r;while(in>>r.a>>r.h>>r.c)rules.push_back(r);
 for(int k=0;k<2;k++){ifstream model("forest"+to_string(k));for(int l=0;l<110;l++){
 int n;model>>n;assert(model&&n<=96);for(int i=0;i<n;i++){auto &a=trees[k][l][i];model>>a.f>>a.t>>a.l>>a.r>>a.v;}}}


auditsetup();
 for(int i=0;i<7776;i++)for(int k=0;k<256;k++){
 auto c=h[base[i]];for(int u=1;u<=6;u++)c[u]=k>>u&1?(k&128?1:c[u]):0;
 codes[i][k]=ids[c];}

assert(abs(V[32767][0]-248.439989)<1e-5);

 const int N=3000;
 #pragma omp parallel for schedule(dynamic)
 for(int id=0;id<4;id++){
 Player players[3];
 for(int a=0;a<3;a++)players[a].id=id,players[a].arm=a;
 ofstream out("profile"+to_string(id)+".csv");
 out<<"profile,games,arm,loss,ci95,perfect,extra,mistakes,delta_vs_plain,delta_ci95"<<endl;
 for(int g=1;g<=100000;g++){
 players[0].game(g,20000000+g,true);
 players[1].game(g,20000000+g,true);
 players[2].game(g,20000000+g,true,players[1].reps-players[2].reps);
 if(g!=10&&g!=100&&g!=1000&&g!=10000&&g!=100000)continue;
 vector<double> ref(N);
 for(auto &p:players){
 double S=0,Q=0,Z=0,A=0,B=0;
 for(int i=0;i<N;i++){
 double l=p.game(g,40000000+i,false);if(!p.arm)ref[i]=l;
 double d=l-ref[i];A+=d;B+=d*d;
 S+=l;Q+=l*l;Z+=l<1e-8;
 }
 auto ci=[&](double s,double q){return 1.96*sqrt(max(0.,q-s*s/N)/(N*(N-1.)));};
 out<<id<<","<<g<<","<<p.arm<<","<<S/N<<","<<ci(S,Q)<<","<<Z/N<<","<<p.reps<<","<<p.mistakes<<","<<A/N<<","<<ci(A,B)<<endl;
 }
 }
 }
 return 0;
}
