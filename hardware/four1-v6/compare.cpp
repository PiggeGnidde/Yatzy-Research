#define main training_main
#include "learn.cpp"
#undef main
int weights[3072],rom[32768],edge[2048],hand[512];
void load(const string& path,int *a,int n){ifstream f(path+".hex");for(int i=0;i<n;i++) {unsigned v; f>>hex>>v;assert(f);a[i]=v;}}
void start(string dir){
 prepare();load(dir+"/prev",weights,3072);load(dir+"/hands",hand,512);load(dir+"/edges",edge,2048);
 int data[2048];load(dir+"/cont",data,2048);
 int addr=0;for(int k=1;k<=4;k++)for(int m=1;m<=32767;m++)if(__builtin_popcount(m)==k)rom[m]=data[addr++];
 for(int i=0;i<210;i++)for(int j=0;j<6;j++)assert(edge[8*i+j]==up[i][j]);
}
int extra[512],v40[2560],v48[3072],d40[21],d48[21];
void reads(){load("mid",extra,512);load("f40",v40,2560);load("f48",v48,3072);
ifstream f("d40.txt"),g("d48.txt");for(auto &u:d40)f>>u;for(auto &u:d48)g>>u;}
int residual(int mode,int m,int r,int j,int h,int k){
 auto x=item({m,r,h+512*k,j,0,0});int v=0;
 int *lut=mode&16?v40:mode&32?v48:weights;
for(int i=0;i<(mode&16?2560:3072);i+=64){int t=1;while(t<32)t=2*t+x.x[lut[i+t]];v+=2*(signed char)lut[i+t];}
if(mode&48)for(int z=0;z<21;z++)v+=lastlayer[z]*(mode&16?d40[z]:d48[z]);
if((mode&64)&&!k&&__builtin_popcount(m)>4)for(int i=0;i<512;i+=64){int t=1;while(t<32)t=2*t+x.x[extra[i+t]];v+=2*(signed char)extra[i+t];}
 return v;
}
struct End{
 int row[462],b[462],q[2][210];
 void init(int m,int r,int mode){
 fill(b,b+462,-1);
 unsigned data=rom[m];
 for(int u=m;u;u&=u-1,data>>=8){int i=__builtin_ctz(u);
 int values[6];
 int mask=m^(1<<i),lo=mask&~63,nu=__builtin_popcount(mask&63);
 for(int y=0;y<=(i<6?5:0);y++){
 int rest=max(0,r-y*(i+1));double q=V[mask][rest];
 int base=round(V[lo][0])+3*w[mask&63]-8;
 if(nu>2)base=0;
 int x=mode&8?(nu==0?round(q*16)*16:nu>2?round(q*4)*64:(base*4+clamp(int(round(4*(q-base))),0,255))*64):round(q*256);
 values[y]=x+256*(r&&!rest?50:0);}
 for(int j=210;j<462;j++){int z=values[i<6?a[j][i]:0]+256*score[i][j];if(z>b[j])b[j]=z,row[j]=i;}}
 int t[462];copy(b,b+462,t);
 for(int k=0;k<2;k++){
 for(int i=209;i>=0;i--){int z=3;for(int j:up[i])z+=t[j];q[k][i]=t[i]=z/6;}
 if(!k)for(int i=0;i<210;i++)for(int j:up[i])t[j]=max(t[j],t[i]);}
 }
 int choose(int j,int k){int h=ids[j][row[j]],v=b[j];if(k)for(int u:legal[j])if(q[k-1][u]>v)h=u+(k-1)*210,v=q[k-1][u];return h;}
};
int pickraw(int raw,int m,int r,int k,int mode,int&value,int &h){
 int best=-1000000,tie=0,choice=-1,ix[32]={};for(int t=1;t<32;t++)ix[t]=up[ix[t&(t-1)]][((raw>>(3*__builtin_ctz(t)))&7)-1];int j=ix[31];
 bool ok=__builtin_popcount(m)<=4&&(__builtin_popcount(m&63)<=2||!r||r>5*w[m&63]);
 if(ok&&(k?mode&2:mode&1)){End e;e.init(m,r,mode);h=e.choose(j,k);if(h>=420)return 32+idrow(h);for(int t=0;t<31;t++)if(ix[t]==h%210)return t;abort();}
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
 start(argv[1]);reads();int n=atoi(argv[2]);
 for(int z=3;z<argc;z++){
 int mode=atoi(argv[z]);double sum=0,sq=0;
 #pragma omp parallel for reduction(+:sum,sq) schedule(dynamic,32)
 for(int i=0;i<n;i++){double x=game(8801000+i,mode);sum+=x;sq+=x*x;}
 cout<<n<<" "<<mode<<" "<<sum/n<<" "<<sqrt((sq-sum*sum/n)/n/(n-1))<<endl;}
}
