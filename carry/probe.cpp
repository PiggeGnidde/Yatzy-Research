#include "base.h"
static double W[32768][64][252];
static unsigned char act[32768][64][4][252];
int mode,mandatory;
inline double expectation(double*d){
 for(int i=209;i>=0;i--){
 int*e=child[i];d[i]=(d[e[0]]+d[e[1]]+d[e[2]]+d[e[3]]+d[e[4]]+d[e[5]])/6;
 }
 return d[0];
}
double solve(int m,int b){
 double d[462]={};auto &A=act[m][b];
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);auto w=W[m^(1<<j)];
 for(int h=0;h<252;h++){
 int p=pts[j][h];double v=p+w[j<6?min(63,b+p):b][h];
 if(z==m||v>d[h+210])d[h+210]=v,A[0][h]=j;
 }}
 double start=0;
 for(int r=1;r<=max(mode,2);r++){
 if(r==3&&m==32767)return start;
 expectation(d);
 int best[462];iota(best,best+462,0);
 if(mandatory&&r==mode&&m!=32767)fill(d+210,d+462,-1);
 for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j]+1e-12)d[j]=d[i],best[j]=best[i];
 for(int h=0;h<252;h++)A[r][h]=min(210,best[h+210]);
 if(r==mode)copy(d+210,d+462,W[m][b]);
 if(r==2&&(mode==0||m==32767)){
 start=expectation(d);
 if(mode==0)fill(W[m][b],W[m][b]+252,start);
 }
 if(r==mode&&m!=32767)break;
 }
 return start;
}
string name(int h){
 string s;for(int j=0;j<6;j++)s+=string(hands[h][j],49+j);return s.empty()?"-":s;
}
int roll(int h,mt19937 &rng){
 uniform_int_distribution<int> die(0,5);
 while(h<210)h=child[h][die(rng)];
 return h;
}
void sim(){
 long long hist[375]={},raw[15]={},same[15]={},nroll=0,reuse=0,bonus=0,ya=0,ya6=0,tot=0;
 int n=1000000;mt19937 rng(24122026);
 for(int t=0;t<n;t++){
 int m=32767,b=0,h=0,total=0;
 for(int u=0;u<15;u++){
 auto &a=act[m][b];int r=u&&mode?mode:2;
 if(!u||!mode)h=roll(0,rng),nroll++;
 bool keep=u&&mode;
 for(;r;r--){
 int k=a[r][h-210];if(k==210)continue;
 keep=false;h=roll(k,rng);nroll++;
 }
 int j=a[0][h-210],p=pts[j][h-210];total+=p;raw[j]+=p;if(keep)reuse++,same[j]++;
 if(j==14&&p)ya++,ya6+=name(h)=="66666";
 if(j<6)b=min(63,b+p);
 m^=1<<j;
 }
 if(b==63)bonus++,total+=50;
 tot+=total;hist[total]++;
 }
 cout<<"MC "<<1.*tot/n<<" bonus "<<1.*bonus/n<<" ya "<<1.*ya/n<<" ya6 "<<1.*ya6/n<<" rolls "<<1.*nroll/n<<" reuse "<<1.*reuse/n<<endl;
 for(int j=0;j<15;j++)cout<<j<<" "<<1.*raw[j]/n<<" "<<1.*same[j]/n<<endl;
 for(int k:{0,250,300,320,330,340,350,360,370,374})cout<<k<<" + "<<accumulate(hist+k,hist+375,0LL)<<endl;
 for(int i=0;i<375;i++)if(hist[i]){cout<<"lo "<<i<<endl;break;}
 for(int i=374;i>=0;i--)if(hist[i]){cout<<"hi "<<i<<endl;break;}
}
#include "init.h"
fill(W[0][63],W[0][63]+252,50);
for(auto v:{2}){
 mode=v%10;mandatory=v>=10;
 double start=0;
 for(int k=1;k<=15;k++){
 #pragma omp parallel for schedule(dynamic,8)
 for(int m=1;m<=32767;m++)if(__builtin_popcount(m)==k)for(int b=0;b<=63;b++)if(ok[63^(m&63)][b]){
 double x=solve(m,b);if(m==32767)start=x;
 }
 }
 cout<<setprecision(12)<<"mode "<<v<<" EV "<<start<<endl;
 for(int h=210;h<462;h++){
 string x=name(h);if(x=="55566"||x=="66666"||x=="11111"||x=="12345"||x=="23456"||x=="55661"||x=="15566"||x=="33345"||x=="12346"||x=="66655"||x=="55666"||x=="12366"){
 auto &a=act[32767][0];cout<<x<<" "<<(a[2][h-210]==210?"stay":name(a[2][h-210]))<<" "<<(int)a[0][h-210]<<" "<<W[32767][0][h-210]<<endl;
 }}
 vector<pair<double,string>> rank;for(int i=0;i<252;i++)rank.push_back({W[32767][0][i],name(i+210)});sort(rank.rbegin(),rank.rend());for(auto [v,x]:rank)cout<<"OPEN "<<x<<" "<<v<<endl;
 for(string str:{"66666","55566","55666","11111","12345","44446","66665","56666","55555"}){
 int h=210;while(h<462&&name(h)!=str)h++;if(h==462)continue;
 int m=32767,b=0;
 for(int u=0;u<8;u++){
 auto &a=act[m][b];int i=h-210,k=a[2][i],j=a[0][i],p=pts[j][i];
 cout<<"HAND "<<str<<" "<<m<<" EV "<<W[m][b][i]<<" KEEP "<<(k==210?"stay":name(k))<<" ROW "<<j<<" "<<p<<" ALT ";
 for(int z=m;z;z&=z-1){int l=__builtin_ctz(z),v=pts[l][i];if(v)cout<<l<<":"<<v+W[m^(1<<l)][l<6?min(63,b+v):b][i]<<" ";}
 cout<<endl;
 if(k!=210)break;
 if(j<6)b=min(63,b+p);m^=1<<j;
 }}

}
}
