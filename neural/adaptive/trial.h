#include "rule.h"
int len[462],draws[210][216];int cap,samples,precision;
int quant(int x){return clamp(x+32768,0,65535)>>(16-precision);}
int lookup[216][5];
void prepare(){
 setup();
 mt19937 gen(8321);
 for(int j=0;j<462;j++)len[j]=accumulate(a[j].begin(),a[j].end(),0);
 for(int i=0;i<216;i++){lookup[i][0]=i%6;lookup[i][1]=i/6%6;lookup[i][2]=i/36;}
 for(int b=0;b<6;b++){
 for(int k=2;k<5;k++){
 int p[36];iota(p,p+36,0);shuffle(p,p+36,gen);
 for(int j=0;j<36;j++)lookup[36*b+j][k]=p[j]%6;
 }}
 for(int j=0;j<210;j++)for(int t=0;t<216;t++){
 int u=j;for(int k=0;k<5-len[j];k++)u=up[u][lookup[t][k]];draws[j][t]=u;}
}
struct Policy:Player{
 bool split=false; vector<Rule> rr[3];
 void load(string file){
 Player::load("b4");int a,b,c;assert(sscanf(file.c_str(),"%d-%d-%d",&a,&b,&c)==3);split=a>0;
 if(file.find(":")!=string::npos){auto fn=file.substr(file.find(":")+1);keep.load(fn);write.load(fn);}
 int counts[]={a,b,c};string files[]={"first","both","bonus"};
 for(int i=0;i<3;i++){ifstream f(files[i]);ifstream e(files[i]+".extra");int cnt=0;rr[i].resize(counts[i]);for(auto &r:rr[i]){auto &in=cnt++<12?f:e;in>>r.i>>r.j>>r.k>>r.op>>r.step;assert(in);}}
 }
 int val(int m,int r,int u){
 int z=Player::val(m,r,u);
 if(u>=456)return z;
 auto x=signals(m,r,u);
 for(int i=u>=420?2:u>=210?0:1;i<=(u>=420?2:split&&u>=210?0:1);i++)for(auto &a:rr[i])z+=32*a.step*a.hit(x);
 return z;}
 int v[465],stop[462],row[462],expected[462],work;
 void reset(int m,int r){
 fill(v,v+465,-1);fill(stop+210,stop+462,-1);work=0;
 for(int u=m;u;u&=u-1){int i=__builtin_ctz(u);
 for(int j=0;j<=(i<6?5:0);j++){int a=i<6?420+6*i+j:450+i;v[a]=val(m,r,a);}
 for(int j=210;j<462;j++){int t=quant(v[ids[j][i]]+512*score[i][j]);if(t>stop[j])stop[j]=t,row[j]=i;}}
 if(samples){
 long long tmp[462];for(int j=210;j<462;j++)tmp[j]=7776LL*stop[j];
 for(int j=209;j>=0;j--){long long z=0;for(int u:up[j])z+=tmp[u];tmp[j]=z/6;expected[j]=tmp[j]/7776;}}
 }
 int slow=0,basechoice,order[462],na;
 int choose(int m,int r,int j,int k,int&high){
 slow=work=0;high=stop[j];int choice=ids[j][row[j]];if(!k)return choice;
 int second=-1;
 for(int u:legal[j]){
 int a=u+210*(k-1);if(v[a]<0)v[a]=quant(val(m,r,a));
 if(v[a]>high||(v[a]==high&&a<choice))second=high,choice=a,high=v[a];else second=max(second,v[a]);}
 basechoice=choice;
 if(k==2||high-second>cap)return choice;
 int threshold=high-cap;
 high=stop[j];choice=ids[j][row[j]];
 for(int u:legal[j])if(v[u]>=threshold){
 int z=v[u];
 if(5-len[u]<=samples){
 slow=1;z=expected[u];int cost[]={7776,1296,216,36,6};
 int count=1;for(int f=0;f<6;f++){int c=a[j][f],t=a[u][f];for(int l=1;l<=t;l++)count=count*(c+1-l)/l;}
 work+=cost[len[u]]*count;}
 if(z>high||(z==high&&u<choice))choice=u,high=z;}
 return choice;
 }
};
