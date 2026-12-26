#include <cstdlib>
int sharemask=getenv("MASK")?atoi(getenv("MASK")):32767;
#include "rule.h"
#include "fixed.h"
bool fx=getenv("FIXED");
int len[462],draws[210][216];int cap,samples,precision;
int quant(int x){return clamp(x+32768,0,65535)>>(16-precision);}
int lookup[216][5];
int multiplicity[462][210];
void prepare(){
 setup();
 for(int j=210;j<462;j++)for(int u:legal[j]){
 int count=1;for(int f=0;f<6;f++){int c=a[j][f],t=a[u][f];for(int l=1;l<=t;l++)count=count*(c+1-l)/l;}
 multiplicity[j][u]=count;}
 mt19937 gen(8321);
 for(int j=0;j<462;j++)len[j]=accumulate(a[j].begin(),a[j].end(),0);
 for(int i=0;i<216;i++){lookup[i][0]=i%6;lookup[i][1]=i/6%6;lookup[i][2]=i/36;}
 for(int j=0;j<216;j++){
 int x=j%6,y=j/6%6,z=j/36;
 lookup[j][2]=samples==36?(x+y+1)%6:z;lookup[j][3]=(x+y+z+1+(samples==36?x+1:0))%6;lookup[j][4]=(x-y+9)%6;}
 for(int j=0;j<210;j++)for(int t=0;t<216;t++){
 int u=j;for(int k=0;k<5-len[j];k++)u=up[u][lookup[t][k]];draws[j][t]=u;}
}
bool allsecond=getenv("WIDE");
int firstcap=-1;bool perfect=getenv("PERFECT");
struct Policy:Player{
 bool fast=false;int code[15]={},branch=0;void program(int idx){ifstream f("programs");for(int l=0;l<=idx;l++)for(int &x:code){f>>x;assert(f);}}

 int look[462],nextval[462];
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
 for(int j=0;j<=(i<6?5:0);j++){int a=i<6?420+6*i+j:450+i;int nr=i<6?max(0,r-j*(i+1)):r;
 v[a]=twin&&(sharemask>>i&1)?32*estimate(m,r,a,0,true):perfect?int(round(512*(50*(r&&!nr)+V[m^(1<<i)][nr]-V[m][r]))):val(m,r,a);}
 for(int j=210;j<462;j++){int t=quant(v[ids[j][i]]+512*score[i][j]);if(t>stop[j])stop[j]=t,row[j]=i;}}
 if(samples>0){
 long long tmp[462];for(int j=210;j<462;j++)tmp[j]=7776LL*stop[j];
 for(int j=209;j>=0;j--){long long z=0;for(int u:up[j])z+=tmp[u];tmp[j]=z/6;expected[j]=tmp[j]/7776;}
 if(firstcap>=0){
 for(int j=0;j<210;j++)nextval[j]=v[j]=quant(val(m,r,j));
 for(int j=210;j<462;j++)nextval[j]=stop[j];
 for(int j=1;j<462;j++)for(int l:dn[j])nextval[j]=max(nextval[j],nextval[l]);
 for(int j=210;j<462;j++)tmp[j]=7776LL*nextval[j];
 for(int j=209;j>=0;j--){long long z=0;for(int u:up[j])z+=tmp[u];tmp[j]=z/6;look[j]=tmp[j]/7776;}}
 }
 }
 int alt[462],arow[462],ae[210];bool active=false;
 void anchor(int m,float *pred){
 active=true;
 double tmp[462];
 for(int j=210;j<462;j++){
 float best=-1e9;
 for(int u=m;u;u&=u-1){int l=__builtin_ctz(u);float z=pred[ids[j][l]]+score[l][j];
 if(z>best)best=z,arow[j]=l;}
 tmp[j]=best;alt[j]=quant(round(512*best));}
 for(int j=209;j>=0;j--){double z=0;for(int u:up[j])z+=tmp[u];tmp[j]=z/6;ae[j]=quant(round(512*tmp[j]));}
 }
 int spec[465];
 void intanchor(int m,int r){
 active=true;
 for(int l=420;l<465;l++)if(m&1<<(l<456?(l-420)/6:l-450))spec[l]=estimate(m,r,l,v[l]);
 long tmp[462];
 for(int j=210;j<462;j++){
 alt[j]=-1;
 for(int u=m;u;u&=u-1){int l=__builtin_ctz(u);int z=clamp(1024+spec[ids[j][l]]+16*score[l][j],0,2047);
 if(z>alt[j])alt[j]=z,arow[j]=l;}
 tmp[j]=7776L*alt[j];}
 for(int j=209;j>=0;j--){long z=0;for(int u:up[j])z+=tmp[u];tmp[j]=z/6;ae[j]=tmp[j]/7776;}
 }
int cal[180]={};int mode=-1;
 void calibration(){if(getenv("CAL")){mode=atoi(getenv("CAL"));ifstream f("cal"+to_string(mode));for(int& x:cal)if(!(f>>x))break;}}
 int fallback=0;int slow=0,basechoice,extra;int refined[210];long cycles; 
 int choose(int m,int r,int j,int k,int&high){
 int result=original(m,r,j,k,high);
 if(mode>=0&&!k){
 high=-1;
 for(int u=m;u;u&=u-1){int l=__builtin_ctz(u),id=ids[j][l],pts=score[l][j],b=l<6?bucket(m,r,l,pts/(l+1)):r==0?0:r>5*w[m&63]?3:r>3*w[m&63]?2:1;
 int ix=mode==0?l:mode==1?id-420:4*(id-420)+b;
 int z=quant(v[id]+512*pts+32*cal[ix]);
 if(z>high)high=z,result=id,row[j]=l;}
 }
 if(!fx)return result;
 int written=__builtin_popcount(m),full=written*(cycles_nn+3)+2*(15-written);
 int normal=written*31616+2*(15-written)-371*(37*__builtin_popcount(m&63)+42*__builtin_popcount(m&32704));
 if(!k)cycles=full;
 else if(k==1&&slow)cycles+=(full-normal)*(1L+work);
 else if(result>=420)cycles+=full;
 if(getenv("ROUTE")&&(k==2||(k==1&&!slow))){int mask=m&sharemask;long diff=__builtin_popcount(mask)*(cycles_nn+3-31616)+371*(37*__builtin_popcount(mask&63)+42*__builtin_popcount(mask&32704));cycles+=diff*(1L+(k==2?work:0));}
 if(allsecond&&k==1)cycles-=2*31*24938L+5;
 if(result>=420){high=alt[j];return ids[j][arow[j]];}
 return result;
 }
 int original(int m,int r,int j,int k,int&high){
 fallback=slow=work=extra=0;int h=__builtin_popcount(m);cycles=((k?31:0)+h)*(31566L+rr[0].size()+rr[1].size()+rr[2].size())+2*(15-h);if(!k&&samples<0)cycles-=h*(26-rr[1].size());long saved=fast?371L*(37*__builtin_popcount(m&63)+42*__builtin_popcount(m&32704)):0;long held=fast?371L*18*31:0;cycles-=saved+(k?held:0);high=stop[j];int choice=ids[j][row[j]];if(!k)return choice;high=-1;
 int second=-1;
 for(int u:legal[j]){
 int a=u+210*(k-1);if(v[a]<0){int raw=val(m,r,a);if(samples<0&&a<210){refined[a]=quant(raw);auto x=signals(m,r,a);for(int l=12;l<rr[1].size();l++)raw-=32*rr[1][l].step*rr[1][l].hit(x);}v[a]=quant(raw);}
 if(v[a]>high||(v[a]==high&&a<choice))second=high,choice=a,high=v[a];else second=max(second,v[a]);}
 int lead=choice%210; if(high<stop[j])choice=ids[j][row[j]];basechoice=choice;
 unsigned x=m|(r<<15)|((k==2)<<21)|(len[lead]<<22)|(int(high>=1024)<<25)|(int(high>=1008)<<26);
 int pc=0;for(int l=0;l<3;l++)pc=pc*2+1+(x>>code[pc]&1);
 branch=code[pc];cycles+=4;
 int margin=(1<<branch)-1;if(branch==0)margin=-1;
 if(allsecond&&k==1)margin=2048;
 if(high-second>margin){high=max(high,stop[j]);return choice;}
 cycles+=31*(31566L+rr[0].size()+rr[1].size()+rr[2].size());cycles-=held;int threshold=high-margin;
 int uniq[]={252,126,56,21,6},ordered[]={7776,1296,216,36,6};
 int budget=k==2?960:3840;
 long per=(h+31*(k==2))*31615L+2*(15-h)+1-saved-(k==2?held:0);
 long scan=31*24938L;
 if(samples!=36){
 while(true){
 int used=0;
 for(int u:legal[j])if(v[u+210*(k-1)]>=threshold)
 used+=multiplicity[j][u]*(samples==5?uniq[len[u]]:len[u]==4?6:len[u]==3?36:216);
 cycles+=scan+1;
 if(used<=budget)break;
 fallback++;
 margin>>=1;
 if(!margin||high-second>margin){cycles-=scan;high=max(high,stop[j]);return choice;}
 threshold=high-margin;
 }}
 high=(active&&k==1)?alt[j]:stop[j];choice=ids[j][row[j]];
 for(int u:legal[j])if(v[u+210*(k-1)]>=threshold){
 slow=1;int z=0,q=len[u]==4?6:len[u]==3?36:samples;
 if(samples==5){q=uniq[len[u]];z=k==2?look[u]:active?ae[u]:expected[u];}
 else {for(int l=0;l<q;l++){int d=draws[u][l];z+=k==2?nextval[d]:stop[d];}z/=q;}
 int count=multiplicity[j][u]; work+=q*count;
 if(samples==5)cycles+=count*((per-1)*q+2*ordered[len[u]]+24*(5-len[u])+2);
 else cycles+=count*(per*q+24*(q==6?1:q==36?2:3)+2);
 if(z>high||(z==high&&u+210*(k-1)<choice))choice=u+210*(k-1),high=z;}
 assert(work<=(samples==36?966:budget)&&cycles<=1000000000L);
 return choice;
 }
};

