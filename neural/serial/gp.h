#include "packed.h"
#include "raw.h"
constexpr int I=88;
struct Gene{uint8_t a,b,op;};
static_assert(sizeof(Gene)==3);
inline int16_t sat(int x){return min(32767,max(-32768,x));}
inline int16_t alu(int op,int a,int b){
 switch(op){
 case 0:return sat(a+b);case 1:return sat(a-b);case 2:return min(a,b);case 3:return max(a,b);
 case 4:return sat((a*b)>>8);case 5:return sat(abs(a-b));case 6:return sat(max(a-b,0));
 case 7:return a>0?b:0;case 8:return a==0?b:0;case 9:return a>b?256:0;
 case 10:return a&b;case 11:return a|b;case 12:return a^b;
 case 13:return sat(a+(b>>1));case 14:return a>256?b:0;default:return sat(min(abs(a),abs(b)));
 }}
// 0 is an internal node. Codes 1..8 mean +2^(-6..1), 9..15 mean -2^(-6..0).
inline int add(int k,int a){if(!k)return 0;int t=k<=8?k:k-8;return (((k<=8?a:-a)*4)*(1<<(t-1))+32)>>6;}
int inputW=10,firstW=12,secondW=12,drop=0;int mode=0;
#pragma omp threadprivate(mode)
inline int activate(int v){
 int x=abs(v);
 int c=max({0,118-(x*3>>3),96-(x*3>>4),67-(x*5>>6),42-(x*7>>8),23-(x>>7),12-(x>>9),6-(x>>11),3-(x>>13)});
 if(mode==1)c=x>=1024?0:c;
 if(mode==2)c=x>=512?0:c;
 if(mode==3)c=x>=2048?0:c;
 if(mode==4&&v<0&&x>1024)c=0;
 return max(v,v>>4)+c;
}
int prec=10,width=18;
inline int trim(int x,int width){
 int step=1<<(10-prec),mx=(1<<(width-1))*step;
 return clamp((x+(step>>1))&-step,-mx,mx-step);
}
struct Program{
 Packed pk{};bool pure=false;int A[64][32]{},B[32][32]{},C[32]{},offset[32]{};
 vector<Gene> code;string base;
 void load(string file){
 ifstream in(file,ios::binary);if(!in)abort();base=string(istreambuf_iterator<char>(in),{});pure=base[0]==0;
 int n=1;
 if(!pure){
 int a=(unsigned char)base[1],b=(unsigned char)base[2],f=0;
 for(int i=3;i<11;i++)f+=__builtin_popcount((unsigned char)base[i]);
 n=11+(f*a*(3+((base[0]>>3)&1))+a*b*(3+((base[0]>>4)&1))+4*b+7)/8;
 pk.loadFile(file.c_str());
 for(int i=0;i<pk.count;i++)for(int j=0;j<a;j++)A[pk.active[i]][j]=lround(64*pk.wa[i][j]);
 for(int j=0;j<a;j++)for(int k=0;k<b;k++)B[j][k]=lround(64*pk.wb[j][k]);
 for(int k=0;k<b;k++)C[k]=lround(64*pk.wc[k]);
 }
 if((int)base.size()<n||(base.size()-n)%3||base.size()>n+3*(256-I))abort();
 code.clear();for(int j=n;j<int(base.size());j+=3){Gene g;memcpy(&g,base.data()+j,3);if(g.a>=I+code.size()||g.b>=I+code.size())abort();code.push_back(g);}base.resize(n);
 }
 void save(string file){ofstream f(file,ios::binary);f.write(base.data(),base.size());f.write((char*)code.data(),code.size()*3);}
 void reset(int m,int r){pk.ctx.initC(m,r);fill(offset,offset+32,0);for(int i=0;i<15;i++){int q=trim(i==4?margin():lrintf(1024*pk.ctx.x[i]),inputW);for(int j=0;j<pk.J;j++)offset[j]+=q*A[i][j];}}
 int scale(int f){return 16*lrintf(pk.ctx.s[f]*256);}
 int norm(int f,int y){return clamp(((int(2*pk.ctx.mar)+2*y*f)*scale(f)+4)>>3,-2048,2048);}
 int margin(){return pk.ctx.r==0?2048:!pk.ctx.x[5]?-2048:norm(0,0);}
 int start(int ix,int16_t *d,int *features=nullptr){
 float x[64];pk.ctx.input(ix,x);int y[32],z[32]={};copy(offset,offset+32,y);
 int qv[64];for(int i=0;i<64;i++)qv[i]=lrintf(x[i]*1024);
 int h=margin();qv[4]=h;
 if(ix<420){
 auto u=a[ix%210];auto d=dice[ix%210];int f=d.face,k=d.top;
 qv[58]=qv[61]=0;
 for(int i=1;i<=6;i++)if(u[i-1]&&(pk.ctx.m>>(i-1)&1)){
 qv[58]+=norm(i,u[i-1]-1)-h;qv[61]+=norm(i,u[i-1]-2)-h;}
 if(k&&(pk.ctx.m>>(f-1)&1)){qv[44]=norm(f,k-2)-h;if(k==d.size)qv[63]=norm(f,k-1)-h;}
 }else if(ix<456){
 int f=(ix-420)/6+1,c=(ix-420)%6;
 qv[18]=x[21]?2048:x[50]?-2048:norm(f,c-3);
 qv[45]=qv[18]-h;qv[52]=x[5]?qv[45]:0;
 qv[20]=(scale(f)+2)>>2;qv[48]=(scale(f)*f+8)>>4;
 }
 #ifdef CUT
 qv[58]=qv[63]=0;
 #endif
 for(int i=0;i<64;i++){if(i>=15 && (drop>>0&1)&&i==57)qv[i]=0;
 if((drop&2)&&i==62)qv[i]=0;
 if((drop&4)&&i==60)qv[i]=0;
 int q=trim(qv[i],inputW);if(features)features[i]=q;d[i]=(q+2)>>2;
 if(q&&i>=15)for(int j=0;j<pk.J;j++)y[j]+=q*A[i][j];}
 for(int j=0;j<pk.J;j++){int t=trim(activate((y[j]+32)>>6),firstW);for(int k=0;k<pk.K;k++)z[k]+=t*B[j][k];}
 int v=0;for(int k=0;k<pk.K;k++)v+=trim(activate((z[k]+32)>>6),secondW)*C[k];v=(v+32)>>6;
 for(int i=0;i<15;i++)d[64+i]=(pk.ctx.m>>i&1)*256;
 for(int i=0;i<6;i++)d[79+i]=(ix<420?a[ix%210][i]:0)*256;
 d[85]=pk.ctx.r*8;d[86]=0;d[87]=sat(v>>5);
 return v+int(1024*origin(ix));}
 int value(int ix){int16_t d[256];int v=start(ix,d)+wild(bits(pk.ctx.m,pk.ctx.r,ix)),j=I;for(auto g:code){int t=alu(g.op&15,d[g.a],d[g.b]);v+=add(g.op>>4,t);d[j++]=t;}return v;}
};

void config(int code){inputW=code/10000;firstW=code/100%100;secondW=code%100;prec=5;}
