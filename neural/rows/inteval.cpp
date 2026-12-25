#include "policy.h"
struct Net{
 int h;vector<int> mat[4],scale[4];short bias[45];
 void load(string f){int shift=0;if(f[0]=='~'){shift=f[1]-48;f=f.substr(2);}
 ifstream in(f,ios::binary);in.read((char*)&h,4);assert(in&&h>0&&h<=128);in.read((char*)bias,90);
 for(int l=0;l<4;l++){auto &v=mat[l];int k=l==3?45:h;scale[l].resize(k);in.read((char*)scale[l].data(),k*4);
 v.resize((l?h:83)*k);for(auto &u:v){int z=(signed char)in.get();u=shift?int(round(z/double(1<<shift))):z;}
 for(int &q:scale[l])q*=1<<shift;assert(in);}}
 void run(int m,int r,float*out)const{
 float x[128],y[128];int n=0,W=w[m&63],d=r-3*W;
 for(int i=0;i<15;i++)x[n++]=(m>>i&1)*2-1;
 x[n++]=clamp(d,-20,20)/10.f;x[n++]=r/32.f;x[n++]=W/10.f;x[n++]=__builtin_popcount(m)/7.f;x[n++]=!r;x[n++]=r>5*W;
 for(int i=-12;i<=12;i++)x[n++]=d>i;
 int a[]={0,1,2,3,4,5,6,8,9,10,12,15,16,18,20,24,25,30};
 for(int i:a)x[n++]=r<=i;for(int i:a)x[n++]=r-5*W> -i;x[n++]=1;assert(n==83);
 int a0[128],a1[128];for(int i=0;i<n;i++)a0[i]=lround(512*x[i]);
 for(int l=0;l<4;l++){int k=l==3?45:h;fill(a1,a1+k,0);
 auto u=mat[l].data();for(int i=0;i<n;i++,u+=k)if(a0[i])for(int j=0;j<k;j++)a1[j]+=a0[i]*u[j];
 n=k;for(int j=0;j<k;j++){int q=(1LL*a1[j]*scale[l][j]+524288)>>20;
 a0[j]=clamp(q,0,32767);if(l==3)out[j]=(q+bias[j])/256.f;}}
 }

};
constexpr int N=16;
static double P[32768][64][N];
struct Stat{double ev=0,drop=0,extra=0,changed=0,total=0;};
int main(int argc,char**argv){
 firstcap=8;precision=11;cap=16;samples=5;prepare();Policy p;p.load("12-26-12");p.program(atoi(argv[1]));if(atoi(argv[1])<0)fill(p.code+7,p.code+15,0);double cut=atof(argv[2]);
 Net net[N];int num=argc-3;assert(num<=N);Stat s[N];int corr[N][153]={};int fast[N]={},fine[N]={};float gap[N]={};
 for(int b=0;b<num;b++){P[32767][63][b]=1;string name=argv[b+3];
 if(name=="oracle"){readV();continue;}if(name=="base")continue;if(name=="wide"||name=="small"){ifstream in(name);for(auto&c:corr[b])in>>c;assert(in);continue;}
 if(name[0]=='@'){assert(sscanf(name.c_str(),"@%d,%d,%f",&fast[b],&fine[b],&gap[b])==3);assert(fast[b]<b&&fine[b]<b);}
 else net[b].load(name);}
 for(int h=15;h>0;--h){
 #pragma omp parallel for schedule(dynamic,1) firstprivate(p)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==h){
 Stat loc[N];
 for(int r=0;r<=63;r++){
 auto pr=P[m][r];bool active=false;
 for(int b=0;b<num;b++)if(pr[b]<=cut)loc[b].drop+=pr[b];else active=true;
 if(!active)continue;
 p.reset(m,r);double mass[462]={},stop[462]={},late[462]={};mass[0]=1;
 for(int k=2;k>=0;k--){
 for(int j=0;j<210;j++){double q=mass[j]/6;mass[j]=0;for(int u:up[j])mass[u]+=q;}
 for(int j=210;j<462;j++)if(mass[j]){
 int hi,u=p.choose(m,r,j,k,hi);if(u<420)mass[u%210]+=mass[j];else {stop[j]+=mass[j];if(!k)late[j]+=mass[j];}mass[j]=0;}}
 unsigned char pick[N][462];float margin[N][462];int rows[15],nr=0;
 for(int u=m;u;u&=u-1)rows[nr++]=__builtin_ctz(u);
 for(int b=0;b<num;b++){
 if(pr[b]<=cut){bool needed=false;for(int a=b+1;a<num;a++)if(pr[a]>cut&&gap[a]&&(fast[a]==b||fine[a]==b))needed=true;if(!needed)continue;}
 float bias[45];bool base=string(argv[b+3])=="base";bool hw=string(argv[b+3])=="wide"||string(argv[b+3])=="small";bool oracle=string(argv[b+3])=="oracle";if(!oracle&&!base&&!gap[b]&&!hw)net[b].run(m,r,bias);
 double out[15][51]={};
 for(int j=210;j<462;j++)if(stop[j]){
 int i=p.row[j];
 if(hw){int best=-1;
 for(int l=0;l<nr;l++){int a=rows[l],id=ids[j][a];int key=a<6?(id-420)*4+bucket(m,r,a,(id-420)%6):144+a-6;
 int v=quant(p.v[id]+512*score[a][j]+32*corr[b][key]);if(v>best)best=v,i=a;}
 int orig=p.row[j];out[orig][score[orig][j]]+=stop[j]-late[j];out[i][score[i][j]]+=late[j];if(i!=orig&&pr[b]>cut)loc[b].changed+=late[j]*pr[b];continue;}
 if(gap[b]){bool again=margin[fast[b]][j]<gap[b];i=pick[again?fine[b]:fast[b]][j];if(again&&pr[b]>cut)loc[b].extra+=stop[j]*pr[b];}
 else if(oracle){double best=-1e9;for(int u=m;u;u&=u-1){int l=__builtin_ctz(u),v=score[l][j],z=l<6?max(0,r-v):r;double q=V[m^(1<<l)][z]+v+50*(r&&!z);if(q>best)best=q,i=l;}}
 else if(!base){float best=-1e9,next=-1e9;
 for(int l=0;l<nr;l++){int a=rows[l];float v=bias[ids[j][a]-420]+score[a][j];if(v>best)next=best,best=v,i=a;else next=max(next,v);}
 margin[b][j]=best-next;}
 pick[b][j]=i;out[i][score[i][j]]+=stop[j];if(i!=p.row[j]&&pr[b]>cut)loc[b].changed+=stop[j]*pr[b];}
 if(pr[b]<=cut)continue;
 for(int a=0;a<nr;a++){int i=rows[a];for(int y=0;y<=50;y++)if(out[i][y]){int z=i<6?max(0,r-y):r;double q=pr[b]*out[i][y];
 loc[b].ev+=q*(y+50*(r&&!z));
 #pragma omp atomic
 P[m^(1<<i)][z][b]+=q;}}
 }}
 #pragma omp critical
 for(int b=0;b<num;b++){s[b].ev+=loc[b].ev;s[b].drop+=loc[b].drop;s[b].extra+=loc[b].extra;s[b].changed+=loc[b].changed;}
 }cerr<<h<<" "<<flush;}
 for(int b=0;b<num;b++){double total=s[b].drop;for(int r=0;r<64;r++)total+=P[0][r][b];assert(abs(total-1)<1e-8);
 cout<<argv[1]<<" "<<argv[3+b]<<" "<<setprecision(13)<<cut<<" "<<s[b].ev<<" "<<s[b].ev+400*s[b].drop<<" "<<s[b].changed<<" "<<s[b].extra<<" "<<total<<endl;}
}
