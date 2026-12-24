#include<bits/stdc++.h>
using namespace std;
constexpr int H=375,B=5000,A=16;
vector<string> names;
int budgets[]={100,250,500,1000,5000};
struct Kernel{
 double p[H][46]={},cdf[H][46]={},L=0,n=0,gain[H]={};
 int hi=0,lo=46;
 void read(string file,int start,int end){
 ifstream in(file+".dat");int t,l,s,k;
 while(in>>t>>l>>s>>k)if(t>=start&&t<end)p[s][l]+=k,n+=k,L+=l*k,hi=max(hi,l),lo=min(lo,l);
 assert(n>0);L/=n;
 for(int h=0;h<H;h++)for(int l=lo;l<=hi;l++){
 p[h][l]/=n;cdf[h][l]=p[h][l]+(h?cdf[h-1][l]:0);
 for(int j=0;j<h;j++)gain[j]+=(h-j)*p[h][l]/L;
 }
 }
};
using Rule=array<unsigned char,H>;
using Policy=array<Rule,B+1>;
Policy dyn,rate,base,fix,raw,frozenRule;
struct Game{
 Kernel K[A];
 double v[B+1][H];
 void read(int t,int e){for(int a=0;a<names.size();a++)K[a].read(names[a],t,e);}
 void run(Policy &pi,bool train=false,int goal=-1,int limit=B){
 for(int h=0;h<H;h++)v[0][h]=goal<0?h:(h>=goal);
 for(int b=1;b<=limit;b++){
 int list[A][H],cnt[A]={};
 for(int h=H-1;h>=0;h--){
 v[b][h]=-1;
 if(!train){int a=pi[b][h];list[a][cnt[a]++]=h;}
 }
 for(int a=0;a<names.size();a++)if(train||cnt[a]){
 auto &k=K[a];int top=H-1;double tail=0;
 int n=train?H:cnt[a];
 for(int j=0;j<n;j++){
 int h=train?H-1-j:list[a][j];
 for(;top>h;top--){
 double z=0;
 for(int l=k.lo;l<=min(b,k.hi);l++)z+=k.p[top][l]*v[b-l][top];
 tail+=z;
 }
 double w=0;
 for(int l=k.lo;l<=min(k.hi,b);l++)w+=k.cdf[h][l]*v[b-l][h];
 for(int l=max(k.lo,b+1);l<=k.hi;l++)w+=k.cdf[H-1][l]*v[0][h];
 w+=tail;
 if(w>v[b][h]+1e-10){v[b][h]=w;if(train)pi[b][h]=a;}
 }
 }
 }
 }
};
int main(int argc,char**argv){
 for(int i=1;i<argc;i++)names.push_back(argv[i]);assert(names.size()<=A);
 auto g=make_unique<Game>();g->read(0,4);
 for(int a=0;a<names.size();a++)cerr<<names[a]<<" L "<<g->K[a].L<<endl;
 for(int h=0;h<H;h++){
 int a=0;for(int i=1;i<names.size();i++)if(g->K[i].gain[h]>g->K[a].gain[h])a=i;
 for(int b=0;b<=B;b++)rate[b][h]=a,fix[b][h]=(h?1:0),raw[b][h]=1;
 }
 g->run(dyn,true);fwrite(&dyn,1,sizeof dyn,stdout);return 0;ofstream out("policy.csv");out<<"record,rate";
 int times[]={20,25,30,35,38,40,42,45,50,60,75,90,100,150,200,250,350,500,750,1000,1500,2500,5000};
 for(int t:times)out<<","<<t;out<<endl;
 for(int h=0;h<H;h++){out<<h<<","<<names[rate[1][h]];for(int t:times)out<<","<<names[dyn[t][h]];out<<endl;}
 cerr<<"trained";for(int b:budgets)cerr<<" "<<g->v[b][0];cerr<<endl;
 double best[5]={};int chosen[5]={};
 int opening[5]={};
 for(int t:{0,45,48,55,60,70,80,90,100,120,150,200,250,350,500,750,1000,1500,2500,5000}){
 frozenRule.fill(t?dyn[t]:rate[1]);g->run(frozenRule);
 for(int a=0;a<names.size();a++){
 auto &k=g->K[a];
 double hit[B+1]={};
 for(int h=1;h<H;h++)for(int l=1;l<=45;l++)if(k.p[h][l])
 for(int b=l;b<=B;b++)hit[b]+=k.p[h][l]*g->v[b-l][h];
 for(int b=1;b<=B;b++)for(int l=1;l<=min(b,45);l++)hit[b]+=k.p[0][l]*hit[b-l];
 for(int i=0;i<5;i++){int b=budgets[i];if(hit[b]>best[i])best[i]=hit[b],chosen[i]=t,opening[i]=a;}}
 }
 for(int i:chosen)cerr<<" "<<i;cerr<<endl;
 cout<<"block,budget,mean,raw300,secured300,rate,dynamic,locked,last45,freezeAt,opening\n";
 #pragma omp parallel for schedule(dynamic)
 for(int t=4;t<=10;t++){
 auto obj=make_unique<Game>();auto &x=*obj;x.read(t==10?4:t,t==10?10:t+1);
 double z[5][7];int c=0;
 for(auto pi:{&base,&raw,&fix,&rate,&dyn}){
 x.run(*pi);for(int i=0;i<5;i++)z[i][c]=x.v[budgets[i]][0];c++;}
 auto frozen=make_unique<Policy>();
 for(int i=0;i<5;i++){
 Rule r=chosen[i]?dyn[chosen[i]]:rate[1];r[0]=opening[i];frozen->fill(r);x.run(*frozen,false,-1,budgets[i]);z[i][5]=x.v[budgets[i]][0];
 for(int j=1;j<=45;j++)(*frozen)[j]=dyn[j];
 x.run(*frozen,false,-1,budgets[i]);z[i][6]=x.v[budgets[i]][0];
 }
 if(t==10){
 ofstream pro("probability.csv");pro<<"rule,threshold,100,250,500,1000,5000\n";
 for(int y:{1,300,320,340})for(auto pi:{&base,&raw,&rate,&dyn}){
 x.run(*pi,false,y);pro<<(pi==&base?"mean":pi==&raw?"300":pi==&rate?"rate":"dynamic")<<","<<y;
 for(int b:budgets)pro<<","<<x.v[b][0];pro<<endl;}
 }
 #pragma omp critical
 {for(int i=0;i<5;i++){
 cout<<t<<","<<budgets[i]<<setprecision(10);for(double v:z[i])cout<<","<<v;cout<<","<<chosen[i]<<","<<names[opening[i]]<<endl;
 }}
 }
}
