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
int target[15]={5,10,15,20,25,30,12,22,18,24,15,20,28,30,50};
static double f[32768][4][48];
for(int delta=0;delta<4;delta++)for(int l=delta;l<=45;l++)f[0][delta][l]=1;
for(int size=1;size<=15;size++){
#pragma omp parallel for schedule(dynamic,8)
for(int m=1;m<32768;m++)if(__builtin_popcount(m)==size){
 for(int delta=0;delta<4;delta++){
 alignas(64) double d[462][48]={};
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);
 for(int i=0;i<252;i++){
 int cost=target[j]-pts[j][i];if(cost>45)continue;
 int next=j<6?delta:max(0,delta-cost);
 auto w=f[m^(1<<j)][next];auto out=d[i+210];
 for(int a=cost+next;a<=45;a++)out[a]=max(out[a],w[a-cost]);
 }}
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){
 int *c=child[i];for(int l=0;l<46;l++)d[i][l]=(d[c[0]][l]+d[c[1]][l]+d[c[2]][l]+d[c[3]][l]+d[c[4]][l]+d[c[5]][l])/6;
 }
 if(r<2)for(int i=0;i<210;i++)for(int j:child[i])for(int l=0;l<46;l++)d[j][l]=max(d[j][l],d[i][l]);
 }
 for(int l=delta;l<=45;l++)f[m][delta][l]=d[0][l];
 }
}}
for(int i=0;i<46;i++)cout<<374-i<<" "<<setprecision(15)<<f[32767][max(0,i-42)][i]<<endl;
}
