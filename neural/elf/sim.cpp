#include "features.h"
struct GenNet{
 int A[64][24]{},B[23][24]{},C[21]{};
 void load(int b){
 if(!b){ifstream f("goldweights");for(int j=0;j<23;j++)for(int i=0;i<64;i++)f>>A[i][j];
 for(int j=0;j<21;j++)for(int i=0;i<23;i++)f>>B[i][j];for(int&z:C)f>>z;assert(f);return;}
 vector<int> w;ifstream f(string(getenv("PAIRED")?"paired":"weights")+to_string(b));int x;while(f>>x)w.push_back(x);assert(w.size()==1u<<b);
 auto get=[&](int row,int i){int s=row;for(int j=0;j<3;j++)s=((s*2)&((1<<b)-1))^((s>>(b-1))?3:0);return w[s^i];};
 for(int j=0;j<23;j++)for(int i=0;i<64;i++)A[i][j]=get(j,i);
 for(int j=0;j<21;j++){for(int i=0;i<23;i++)B[i][j]=get(j+32,i);C[j]=get(53,j);}}
 static int wrap(int z){return ((z+1048576)&2097151)-1048576;}
 static int act(int z){z=wrap(z);int x=abs(z),d=z<0?(x<16?113:x<88?86:x<369?60:x<512?16:0):(x<32?112:x<73?103:x<124?84:x<169?71:x<209?63:x<248?56:x<287?49:x<323?45:x<358?42:x<393?39:x<427?37:x<462?34:x<497?31:x<512?29:0);
 return clamp(((z<0?z>>4:z)+d+16)>>5,-2048,2047);}
 int eval(Program&p,int u){
 int q[64],h[24]={},l[24]={};int16_t d[256];p.start(u,d,q);
 for(int i=0;i<64;i++)if(q[i])for(int j=0;j<24;j++)h[j]+=(q[i]>>5)*A[i][j];
 for(int j=0;j<23;j++){int t=act(h[j]);for(int i=0;i<24;i++)l[i]+=t*B[j][i];}
 int v=wild(bits(p.pk.ctx.m,p.pk.ctx.r,u))+int(1024*origin(u));
 for(int i=0;i<21;i++)v+=act(l[i])*C[i];return wrap(v);}
};
int main(int argc,char**argv){
 beginGame();readV();readGP("four");config(101212);drop=4;
 for(int b:{0,7,8,9})if((b==0)==(getenv("GOLD")!=nullptr)){GenNet net;net.load(b);double sum=0,sq=0,raw=0;int games=atoi(argv[1]);
 #pragma omp parallel for reduction(+:sum,sq,raw)
 for(int g=0;g<games;g++){Program p;mt19937 gen(732800+g);int m=32767,r=63;double loss=0;
 for(int h=0;h<15;h++){p.reset(m,r);float t[465];teach(m,r,t);int j=roll(0,gen);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=-1,high=INT_MIN;float opt=-1e9;
 for(int i=0;i<n;i++){int u=ix[i],val=net.eval(p,u)+int(y[i])*1024;if(val>high)high=val,best=i;opt=max(opt,t[u]+y[i]);}
 loss+=opt-(t[ix[best]]+y[best]);int u=ix[best];
 if(u<420)j=roll(u%210,gen);else{int i=u<456?(u-420)/6:u-450;raw+=y[best];if(i<6){if(r&&r<=y[best])raw+=50;r=max(0,r-int(y[best]));}m^=1<<i;break;}
 }}sum+=loss;sq+=loss*loss;}
 cout<<b<<" "<<games<<" "<<sum/games<<" "<<sqrt((sq-sum*sum/games)/games/(games-1))<<" "<<raw/games<<endl;}return 0;}
