#define main training_main
#include "learn.cpp"
#undef main
int oldforest[3072],bonus[8192],weights[3072],rom[32768],edge[2048],hand[512];
void load(const string& path,int *a,int n){ifstream f(path+".hex");for(int i=0;i<n;i++) {unsigned v; f>>hex>>v;assert(f);a[i]=v;}}
void start(string dir){
 prepare();load(dir+"/prev",oldforest,3072);load(dir+"/bonus",bonus,8192);load(dir+"/res",weights,3072);load(dir+"/hands",hand,512);load(dir+"/edges",edge,2048);
 int data[2048];load(dir+"/cont",data,2048);
 int addr=0;for(int k=1;k<=4;k++)for(int m=1;m<=32767;m++)if(__builtin_popcount(m)==k)rom[m]=data[addr++];
 for(int i=0;i<210;i++)for(int j=0;j<6;j++)assert(edge[8*i+j]==up[i][j]);
}
int residual(int mode,int m,int r,int j,int h,int k){
 auto x=item({m,r,h+512*k,j,0,0});int v=0;
 bool old=mode==23;
 int *lut=old?oldforest:weights;
 if(!old)v=lastlayer[5]+lastlayer[15]-lastlayer[18];
 for(int i=0;i<(old||((mode&8)&&!k&&__builtin_popcount(m)>4)?3072:2560);i+=64){int t=1;while(t<32)t=2*t+x.x[lut[i+t]];v+=2*(signed char)lut[i+t];}
 return v;
}
int valtab[32768][64];
void decompress(){
 int addr=0;
 for(int u=0;u<64;u++){
 int n=__builtin_popcount(u),ww=w[u];if(n>3)continue;
 int len=n==1?7:n==2?5*ww+2:1;
 for(int k=0;k<=3-n;k++)for(int l=0;l<512;l++)if(__builtin_popcount(l)==k){
 int m=(l<<6)|u;
 int base=n==1||n==2?round(V[l<<6][0])+3*ww-8:0;
 for(int r=0;r<64;r++){
 int digit=n==1?min(6,(r+ww-1)/ww):min(r,len-1);
 valtab[m][r]=base*4+bonus[addr+digit];
 if(n<3||r==0||r>5*ww)assert(valtab[m][r]==round(V[m][r]*4));
 }
 addr+=len;
 }}
 assert(addr==7632);
}
struct End{
 int row[462],b[462],q[2][210];
 void init(int m,int r,bool old){
 fill(b,b+462,-1);
 unsigned data=rom[m];
 for(int u=m;u;u&=u-1,data>>=8){int i=__builtin_ctz(u);
 for(int j=210;j<462;j++){int z=(8*score[i][j]+int(data&255))*64;if(!old){int rest=max(0,r-(i<6?score[i][j]:0));z=16*(4*(score[i][j]+(r&&!rest?50:0))+valtab[m^(1<<i)][rest]);}if(z>b[j])b[j]=z,row[j]=i;}}
 int t[462];copy(b,b+462,t);
 for(int k=0;k<2;k++){
 for(int i=209;i>=0;i--){int z=3;for(int j:up[i])z+=t[j];q[k][i]=t[i]=z/6;}
 if(!k)for(int i=0;i<210;i++)for(int j:up[i])t[j]=max(t[j],t[i]);}
 }
 int choose(int j,int k){int h=ids[j][row[j]],v=b[j];if(k)for(int u:legal[j])if(q[k-1][u]>v)h=u+(k-1)*210,v=q[k-1][u];return h;}
};
int pickraw(int raw,int m,int r,int k,int mode,int&value,int &h){
 int best=-1000000,tie=0,choice=-1,ix[32]={};for(int t=1;t<32;t++)ix[t]=up[ix[t&(t-1)]][((raw>>(3*__builtin_ctz(t)))&7)-1];int j=ix[31];
 bool ok=__builtin_popcount(m)<=4&&(!r||r>5*w[m&63]||(mode!=23&&__builtin_popcount(m&63)<=2));
 if(ok&&(k?mode&2:mode&1)){End e;e.init(m,r,mode==23);h=e.choose(j,k);if(h>=420)return 32+idrow(h);for(int t=0;t<31;t++)if(ix[t]==h%210)return t;abort();}
 int cache[210];fill(cache,cache+210,INT_MIN);
 for(int t=k?0:32;t<47;t++){
 if(t==31||(t>=32&&!(m>>(t-32)&1)))continue;
 int u=t<31?ix[t]+210*(k-1):ids[j][t-32];
 int z=t<31?cache[ix[t]]:INT_MIN;
 if(z==INT_MIN){z=val(m,r,j,u);if(mode&4)z+=residual(mode,m,r,j,u,k);if(t<31)cache[ix[t]]=z;}
 int key=ranker(u);if(z>best||(z==best&&key<tie))best=z,tie=key,choice=t,h=u;
 }value=best;return choice;
}
double game(int seed,int mode){
 Tape tape(seed);int m=32767,r=63;double loss=0;
 for(int i=0;i<15;i++){float t[465];teach(m,r,t);int raw=0,keep=0;
 for(int k=2;k>=0;k--){
 int j=0;for(int l=0;l<5;l++){if(!(keep>>l&1))raw=(raw&~(7<<(3*l)))|((1+tape.dice[i][2-k][l])<<(3*l));j=up[j][((raw>>(3*l))&7)-1];}
 int v,h;keep=pickraw(raw,m,r,k,mode,v,h);
 int ix[48];float y[48],b=-1e9,q=-1e9;int nn=actions(m,j,k,ix,y);
 for(int l=0;l<nn;l++){b=max(b,t[ix[l]]+y[l]);if(ix[l]==h)q=t[h]+y[l];}
 assert(q>-1e8);loss+=b-q;
 if(h>=420){int f=idrow(h);m^=1<<f;if(f<6)r=max(0,r-score[f][j]);break;}
 }}
 return loss;
}
int main(int argc,char**argv){
 start(argv[1]);decompress();int n=atoi(argv[2]);
 for(string s:{"original","mixed"}){ifstream f("ice5/"+s+".tsv");int z,raw,m,u,k,act,v,err;while(f>>z>>raw>>m>>u>>k>>act>>v>>err){int h,y;int p=pickraw(raw,m,max(0,63-u),k,0,y,h);if(p!=act||v!=y){cerr<<"mismatch "<<z<<" "<<act<<" "<<p<<" "<<y<<" "<<v<<endl;abort();}}}
 if(!n){int raw,m,u,k,mode;while(cin>>raw>>m>>u>>k>>mode){int h,v=0;int p=pickraw(raw,m,max(0,63-u),k,mode,v,h);cout<<raw<<" "<<m<<" "<<u<<" "<<k<<" "<<mode<<" "<<p<<" "<<v<<endl;}return 0;}

 int modes[]={23,7,15};vector<array<double,5>> data(n);
 #pragma omp parallel for schedule(dynamic,32)
 for(int i=0;i<n;i++){auto &d=data[i];for(int j=0;j<3;j++)d[j]=game(75413800+i,modes[j]);d[3]=d[0]-d[2];d[4]=d[1]-d[2];}
 for(int j=0;j<5;j++){double x=0,y=0;int zero=0;for(auto &d:data){x+=d[j];y+=d[j]*d[j];zero+=abs(d[j])<1e-5;}
 cout<<n<<" "<<j<<" "<<x/n<<" "<<sqrt((y-x*x/n)/(n-1)/n)<<" "<<zero<<endl;}
}
