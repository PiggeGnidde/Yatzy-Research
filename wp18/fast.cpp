#include "base.h"
#include<omp.h>
using D=double __attribute__((vector_size(64)));
struct alignas(64) Val{double v[64];};
static Val full[32768];
thread_local Val *work=nullptr;
vector<int> masks[16],B[64];
int bh[64][64],shifted[6][64][64][31][8];
inline D mx(D x,D y){return x>y?x:y;}
void solve(int m,int z,Val *out,Val *in){
 auto &bs=B[m&63];
 for(int l=0;l<(int)bs.size();l+=8){
 D d[462];
 for(int mask=z;mask;mask&=mask-1){
 int j=__builtin_ctz(mask);auto v=in[m^(1<<j)].v;
 D a;
 if(j<6){
 D lut[31];for(int p=0;p<=5*(j+1);p+=j+1){
 for(int i=0;i<8;i++)lut[p][i]=v[shifted[j][m&63][l][p][i]]+p;
 }
 for(int h=0;h<252;h++){D x=lut[pts[j][h]];d[210+h]=mask==z?x:mx(d[210+h],x);}
 }else{
 for(int i=0;i<8;i++)a[i]=v[bs[min(l+i,(int)bs.size()-1)]];
 for(int h=0;h<252;h++){D x=a+double(pts[j][h]);d[210+h]=mask==z?x:mx(d[210+h],x);}
 }}
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){auto c=child[i];d[i]=((d[c[0]]+d[c[1]])+(d[c[2]]+d[c[3]])+(d[c[4]]+d[c[5]]))*(1./6);}
 if(r<2)for(int i=0;i<210;i++)for(int j:child[i])d[j]=mx(d[j],d[i]);
 }
 for(int i=0;i<8&&l+i<bs.size();i++)out[m].v[bs[l+i]]=d[0][i];
 }
}
int main(int argc,char**argv){
 for(int i=0;i<=5;i++)gen({},i,0);
 for(int i=0;i<210;i++)for(int j=0;j<6;j++){auto a=hands[i];a[j]++;child[i][j]=ids[a];}
 for(int i=0;i<252;i++){
 auto a=hands[i+210];int p=0,t=0,sum=0;
 for(int j=0;j<6;j++){
 int n=a[j],x=j+1;pts[j][i]=x*n;sum+=x*n;
 if(n>=2){if(p)pts[7][i]=2*(p+x);p=x;}
 if(n>=3)t=x;
 if(n>=4)pts[9][i]=4*x;
 if(n==5)pts[14][i]=50;
 }
 pts[6][i]=2*p;pts[8][i]=3*t;pts[13][i]=sum;
 if(t&&pts[7][i])pts[12][i]=sum;
 if(!p&&(sum==15||sum==20))pts[sum==15?10:11][i]=sum;
 }
 ok[0][0]=1;
 for(int m=1;m<64;m++){
 int j=__builtin_ctz(m);
 for(int b=0;b<64;b++)if(ok[m&(m-1)][b])for(int k=0;k<=5;k++)ok[m][min(63,b+k*(j+1))]=1;
 }
for(int u=0;u<64;u++){
 int maxadd=0;for(int j=0;j<6;j++)if(u>>j&1)maxadd+=5*(j+1);
 for(int b=0;b<=63;b++){bh[u][b]=b+maxadd<63?0:b;if(bh[u][b]==b&&ok[63^u][b])B[u].push_back(b);}
}
for(int u=0;u<64;u++)for(int j=0;j<6;j++)if(u>>j&1)
for(int l=0;l<B[u].size();l+=8)for(int p=0;p<=30;p++)for(int i=0;i<8;i++)shifted[j][u][l][p][i]=bh[u^(1<<j)][min(63,B[u][min(l+i,(int)B[u].size()-1)]+p)];
for(int m=1;m<=32767;m++)masks[__builtin_popcount(m)].push_back(m);
full[0].v[63]=50;
for(int k=1;k<=15;k++){
 #pragma omp parallel for schedule(dynamic,16)
 for(int m:masks[k])solve(m,m,full,full);
}
cerr<<setprecision(13)<<full[32767].v[0]<<endl;
string line;
while(getline(cin,line)){
 istringstream is(line);vector<string> orders;string s;while(is>>s)orders.push_back(s);
 sort(orders.begin(),orders.end(),[](auto&a,auto&b){return lexicographical_compare(a.rbegin(),a.rend(),b.rbegin(),b.rend());});

 vector<array<double,15>> vals(orders.size());
 for(int n=atoi(argv[1]);n<=atoi(argv[2]);n++){
 #pragma omp parallel
 {
 if(!work)work=new Val[32768];
 string prev;
 #pragma omp for schedule(static)
 for(int t=0;t<orders.size();t++){
 auto s=orders[t];
 int tail=0;bool reuse=prev.size()>0;
 for(int k=n+1;k<=15;k++){
 int pos=15+n-k;
 tail|=1<<(s[pos]-'a');
 reuse=reuse&&s[pos]==prev[pos];
 if(!reuse)for(int m:masks[k])if((m&tail)==tail)solve(m,m^tail,work,k==n+1?full:work);
 }
 vals[t][n]=work[32767].v[0];prev=s;
 }
 }
 }
 cout<<setprecision(12);
 for(int t=0;t<orders.size();t++){
 cout<<orders[t];for(int n=atoi(argv[1]);n<=atoi(argv[2]);n++)cout<<" "<<vals[t][n];cout<<endl;}
 cout<<"end"<<endl;
}
}
