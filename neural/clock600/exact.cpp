#include "later.h"
vector<array<unsigned char,31>> orders[462];
void initorders(){
 for(int j=210;j<462;j++){
 vector<int> h;for(int f=0;f<6;f++)for(int t=0;t<a[j][f];t++)h.push_back(f);
 do{
 array<unsigned char,31> ix={};for(int m=1;m<=30;m++)ix[m]=up[ix[m&(m-1)]][h[__builtin_ctz(m)]];
 orders[j].push_back(ix);
 }while(next_permutation(h.begin(),h.end()));
 }}
using Split=vector<pair<int,double>>;
const Split& split(int j,unsigned bits){
 static thread_local unordered_map<unsigned long long,Split> cache;
 auto& x=cache[((unsigned long long)j<<32)|bits];if(x.size())return x;
 int counts[210]={};bool use[210]={};for(unsigned b=bits;b;b&=b-1)use[legal[j][__builtin_ctz(b)]]=true;
 for(auto& seq:orders[j])for(auto u:seq)if(use[u]){counts[u]++;break;}
 for(int u:legal[j])if(counts[u])x.emplace_back(u,counts[u]/double(orders[j].size()));
 return x;
}
double P[32768][64][10];
int main(int argc,char**argv){
 double eps=atof(argv[1]);int credit=atoi(argv[2]);assert(credit<=9);
 prepare();precision=11;samples=5;Policy p;configure(p,"m015fff");initorders();P[32767][63][credit]=1;
 double ev=0,drop=0,used=0,cycles=0,spend=0;
 for(int h=15;h;h--){
 #pragma omp parallel for schedule(dynamic,1) reduction(+:ev,drop,used,cycles,spend) firstprivate(p)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==h)for(int r=0;r<=63;r++){
 auto pr=P[m][r];double all=accumulate(pr,pr+credit+1,0.0);
 if(all<=eps){drop+=all;continue;}
 p.reset(m,r);
 double mass[462][10]={},out[15][51][10]={};
 copy(pr,pr+credit+1,mass[0]);
 for(int k=2;k>=0;k--){
 for(int j=0;j<210;j++)for(int l=0;l<=credit;l++){
 double q=mass[j][l]/6;mass[j][l]=0;
 if(q)for(int u:up[j])mass[u][l]+=q;}
 for(int j=210;j<462;j++){
 int hi=0,u;
 if(k==2)u=p.choose(m,r,j,2,hi);
 else u=ids[j][p.row[j]];
 if(k==1){
 hi=p.stop[j];for(int v:legal[j])if(v&&(p.expected[v]>hi||(p.expected[v]==hi&&v<u)))hi=p.expected[v],u=v;}
 for(int l=0;l<=credit;l++){
 double q=mass[j][l];if(!q)continue;mass[j][l]=0;
 int id=u,b=l;
 if(k==1){if(l)b--;else{spend+=q;if(p.expected[0]>=hi)id=0;}}
 long c=h*31611+2*(15-h);
 if(k==2)c+=31*31611;
 if(k==1){
 long leaves=9030+(l?0:7776);
 c+=leaves*(h*31610+2*(15-h))+31*2+(30+(l==0))*2+24*(75+(l?0:5));
 used+=q;}
 cycles+=q*c;
 if(id<420&&(hi>0||(k==1&&l==0&&p.expected[0]>0))){
 if(k==1&&l==0&&p.expected[0]>=hi)mass[0][b]+=q;
 else{
 unsigned bits=0;int x=0;
 for(int v:legal[j]){
 if((k==2?p.v[v+210]:v?p.expected[v]:-1)==hi)bits|=1u<<x;
 x++;}
 assert(bits);
 if(!(bits&(bits-1)))mass[id%210][b]+=q;
 else for(auto [v,frac]:split(j,bits))mass[v][b]+=q*frac;
 }
 }else{int i=p.row[j];assert(p.stop[j]>0||hi==0);if(!p.stop[j])i=31-__builtin_clz(m);out[i][score[i][j]][b]+=q;}
 }}}
 for(int u=m;u;u&=u-1){int i=__builtin_ctz(u);
 for(int y=0;y<=50;y++)for(int l=0;l<=credit;l++)if(out[i][y][l]){
 int s=i<6?max(0,r-y):r;ev+=out[i][y][l]*(y+50*(r&&!s));
 #pragma omp atomic
 P[m^(1<<i)][s][l]+=out[i][y][l];}}
 }
 cerr<<h<<" "<<flush;}
 double total=drop;for(auto &a:P[0])for(double q:a)total+=q;assert(abs(total-1)<1e-8);
 cout<<setprecision(13)<<credit<<" "<<eps<<" "<<ev<<" "<<ev+400*drop<<" "<<drop<<" "<<used<<" "<<spend<<" "<<cycles/1e8<<endl;
}
