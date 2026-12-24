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
 double d[462]={};
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);auto w=V[m^(1<<j)];
 for(int i=0;i<252;i++){int p=pts[j][i];d[i+210]=max(d[i+210],p+w[j<6?min(63,b+p):b]);}
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=d[j];d[i]=s/6;}
 if(r<2)for(int i=0;i<210;i++)for(int j:child[i])d[j]=max(d[j],d[i]);
 }
 V[m][b]=d[0];
 }
 }
 cerr<<setprecision(14)<<V[32767][0]<<endl;
 ofstream out("dist/client/values.bin",ios::binary);
 out.write((char*)V,sizeof(V));
}
