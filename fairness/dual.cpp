#include<bits/stdc++.h>
using namespace std;
using A=array<int,6>;
map<A,int> ids;
A d[462];int child[210][6],s[462][15],n;
double V[32768][108],P[32768][108],Z[15],C[15];
void make(A a,int k,int lo){
 if(k==0){ids[a]=n;d[n++]=a;return;}
 for(int j=lo;j<6;j++){a[j]++;make(a,k-1,j);a[j]--;}
}
int main(int argc,char**argv){
int B=atoi(argv[1]),T=atoi(argv[2]),Y=atoi(argv[3]),L=atoi(argv[4]),G=atoi(argv[5]);
if(!B)T=0;
int cap[64][108]={};bool use[64][108]={};
for(int m=0;m<64;m++){
 int maxadd=0;bool reach[108]={true};
 for(int j=1;j<=6;j++)if(m>>(j-1)&1)maxadd+=5*j;else for(int u=105;u>=0;u--)for(int k=1;k<=5&&u+k*j<=105;k++)reach[u+k*j]|=reach[u];
 for(int u=0;u<=105;u++){int v=u+maxadd<T?0:min(u,T);cap[m][u]=v;if(reach[u])use[m][v]=true;}
}

for(int k=0;k<=5;k++)make({},k,0);
for(int i=0;i<210;i++)for(int j=0;j<6;j++){A a=d[i];a[j]++;child[i][j]=ids[a];}
for(int i=210;i<n;i++){
 auto a=d[i];auto b=s[i];int pairs=0;
 for(int j=0;j<6;j++){
 int v=j+1;b[13]+=b[j]=a[j]*v;
 if(a[j]>=2){b[6]=2*v;pairs++;b[7]+=2*v;}
 if(a[j]>=3)b[8]=3*v;
 if(a[j]>=4)b[9]=4*v;
 if(a[j]==5)b[14]=Y;}
 if(pairs<2)b[7]=0;
 if(pairs==2&&b[8])b[12]=b[13];
 if((!a[0]||!a[5])&&count(a.begin(),a.end(),1)==5)b[a[0]?10:11]=a[0]?L:G;
}
double low=0,high=200;
for(int iter=0;iter<34;iter++){
double w=(low+high)/2;
fill(Z,Z+15,0);fill(C,C+15,0);
for(int m=0;m<32768;m++)P[m][0]=0;
V[0][T]=B;
P[32767][0]=1;
for(int f=0;f<=1;f++){
for(int t=1;t<=15;t++){
int r=f?16-t:t;

for(int m=1;m<32768;m++){
if(__builtin_popcount(m)!=r)continue;
int freeRows=m&~((1<<10)|(1<<11)|(1<<14));
if(freeRows && (32767 & -(freeRows&-freeRows) & ~0x4c00 & ~m))continue;
int maxu=0;for(int j=0;j<6;j++)if(!(m>>j&1))maxu+=5*(j+1);
for(int u=0;u<=min(T,maxu);u++){if(!use[m&63][u])continue;
 if(f&&!P[m][u])continue;
 double x[462];int h[2][462],row[462];
 for(int i=210;i<n;i++){
 double best=-1;
 for(int l=m;l;l&=l-1){
 int j=__builtin_ctz(l),v=s[i][j];if(j!=10&&j!=11&&j!=14&&(1<<j)!=(freeRows&-freeRows))continue;
double y=(v>0)*(j==14?w:(j==10||j==11?1:0))+V[m^(1<<j)][j<6?cap[(m^(1<<j))&63][u+v]:u];
 if(y>best+1e-11){best=y;row[i]=j;}
 }x[i]=best;
 }
 for(int k=0;k<3;k++){
 for(int i=209;i>=0;i--){double y=0;for(int j:child[i])y+=x[j];x[i]=y/6;}
 if(k==2)break;
 for(int i=0;i<n;i++)h[k][i]=i;
 for(int i=0;i<210;i++)for(int j:child[i])if(x[i]>x[j]+1e-11){x[j]=x[i];h[k][j]=h[k][i];}
 }
 if(!f){V[m][u]=x[0];continue;}
 double p[462]={};p[0]=P[m][u];
 for(int k=2;k>=0;k--){
 for(int i=0;i<210;i++){double y=p[i]/6;p[i]=0;for(int j:child[i])p[j]+=y;}
 if(k)for(int i=210;i<n;i++){double y=p[i];p[i]=0;p[h[k-1][i]]+=y;}
 }
 for(int i=210;i<n;i++){
 int j=row[i],v=s[i][j];P[m^(1<<j)][j<6?cap[(m^(1<<j))&63][u+v]:u]+=p[i];
 if(!v)Z[j]+=p[i];C[j]+=(v>0)*(j==14?w:(j==10||j==11?1:0))*p[i];
 }
}
}
}
 }
double total=accumulate(C,C+15,0.)+B*P[0][T];
assert(abs(total-V[32767][0])<1e-7&&abs(accumulate(P[0],P[0]+106,0.)-1)<1e-8);
cout<<setprecision(14)<<w<<" "<<100*(1-total/(w+2))<<" "<<100*(Z[10]+Z[11])/2<<" "<<100*Z[14]<<endl;
if(Z[14]>(Z[10]+Z[11])/2)low=w;else high=w;
}}
