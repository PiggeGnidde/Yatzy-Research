#include "common.h"
#include "features.h"
const int H=256;
void init(){
 setup();for(int i=0;i<64;i++)for(int x=1;x<=6;x++)if(i>>(x-1)&1)usum[i]+=x;
 for(int r:{0,1}){
 names.resize(r*H);features(0,32767,0,r,[](int,int,int){},true);
 }
}
#ifdef HUMAN
const int SCALE=4;
#else
const int SCALE=1;
#endif
F baseline(int i,int m,int r){
 F q;q.fill(-10000);
 if(r){int k[16];int n=options(i,m,k);for(int a=0;a<n;a++)q[a]=(a>0&&a<=pc(D[i].mask))?SCALE*D[i].c[__builtin_ctz(k[a])]:0;}
 else for(int a=0;a<15;a++)if(m>>a&1)q[a]=D[i].p[a];
 return q;
}
int select(const F &v){
 return max_element(v.begin(),v.end())-v.begin();
}
using W=array<float,512>;
W initial(){
 W w={};
 for(int j=0;j<9;j++)w[j]=-float(array<int,9>{10,13,11,5,0,2,10,21,2}[j]);
 auto set=[&](string n,float v,int offset=0){for(int i=offset;i<names.size();i++)if(names[i]==n){w[i]=v;return;}cerr<<"missing "<<n<<endl;};
 set("upper",4);set("face",-3);set("positive delta",2);set("shortfall worsened",-10);set("last upper misses",-25);set("last upper bonus",5);
 auto s=[&](string n,float v){set(n,v,H);};
 s("count",1);s("face",.25);s("open count",1.4);s("count if open yatzy",1);s("count if open house",.4);
 s("large straight 4+",6);s("small straight 4+",5);
 s("made house",6);s("points house",.15);s("made yatzy",30);
 s("made large straight",18);s("made small straight",16);
 s("two groups both open",4);s("two groups open sum",.2);s("two groups house sum",.15);
 s("only upper",50);s("only yatzy count",9);s("large straight only",40);s("small straight only",40);
 return w;
}
