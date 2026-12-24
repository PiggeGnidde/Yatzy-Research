#include<bits/stdc++.h>
using namespace std;
using Hand=array<int,6>;
vector<Hand> hands;
map<Hand,int> ids;
int child[462][6],pts[15][252];
double V[32768][64];
bool ok[64][64];
void gen(Hand a,int left,int lo){
 if(!left){ids[a]=hands.size();hands.push_back(a);return;}
 for(int j=lo;j<6;j++){a[j]++;gen(a,left-1,j);a[j]--;}
}
int main(){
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
 V[0][63]=50;
 for(int size=1;size<=15;size++){
 #pragma omp parallel for schedule(dynamic,8)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==size)
 for(int b=0;b<64;b++)if(ok[63^(m&63)][b]){
 double d[462]={};fill(d+210,d+462,-1.);
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);auto w=V[m^(1<<j)];
 for(int i=0;i<252;i++){int p=pts[j][i];if(!p&&(m&(1<<13)))continue;d[i+210]=max(d[i+210],p+w[j<6?min(63,b+p):b]);}
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=d[j];d[i]=s/6;}
 if(r<2)for(int i=0;i<210;i++)for(int j:child[i])d[j]=max(d[j],d[i]);
 }
 V[m][b]=d[0];
 }
 }
int target[15]={5,10,15,20,25,30,12,22,18,24,15,20,28,30,50};
cerr<<setprecision(14)<<V[32767][0]<<endl;
static double F[32768][64][46];
for(int j=0;j<=45;j++) F[0][63][j]=1;
for(int size=1;size<=15;size++){
#pragma omp parallel for schedule(dynamic,4)
for(int m=1;m<32768;m++)if(__builtin_popcount(m)==size){
 int upper=0;for(int j=0;j<6;j++)if(m>>j&1)upper+=target[j];
 for(int b=max(0,63-upper);b<64;b++)if(ok[63^(m&63)][b]){
 double d[462]={};fill(d+210,d+462,-1.);int row[252],k[2][462];
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);auto w=V[m^(1<<j)];
 for(int i=0;i<252;i++){int p=pts[j][i];if(!p&&(m&(1<<13)))continue;double v=p+w[j<6?min(63,b+p):b];if(v>d[i+210])d[i+210]=v,row[i]=j;}
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=d[j];d[i]=s/6;}
 if(r<2){iota(k[r],k[r]+462,0);for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j])d[j]=d[i],k[r][j]=k[r][i];}
 }
 double prob[462]={};prob[0]=1;
 for(int r=2;r>=0;r--){
 for(int i=0;i<210;i++){double a=prob[i]/6;prob[i]=0;for(int j:child[i])prob[j]+=a;}
 if(r)for(int i=210;i<462;i++)if(k[r-1][i]!=i){prob[k[r-1][i]]+=prob[i];prob[i]=0;}
 }
 double *dest=F[m][b];int maxD=b==63?45:45-(105-upper-b);
 for(int i=0;i<252;i++)if(prob[i+210]>0){
 int j=row[i],p=pts[j][i],cost=target[j]-p;
 auto nxt=F[m^(1<<j)][j<6?min(63,b+p):b];
 for(int l=cost;l<=maxD;l++)dest[l]+=prob[i+210]*nxt[l-cost];
 }
 }
}
}
for(int i=0;i<46;i++)cout<<374-i<<" "<<setprecision(15)<<F[32767][0][i]<<endl;
}
