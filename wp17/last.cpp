#include "base.h"
struct Stats{double a[17];};
static Stats stats[32768][64];
int order[15],upper[64],bh[32768][64];
void solve(int m,int b,int z){
 double d[462]={};int row[252],k[2][462];
 for(int mask=z;mask;mask&=mask-1){
 int j=__builtin_ctz(mask);int next=m^(1<<j);
 for(int i=0;i<252;i++){int p=pts[j][i];double v=p+V[next][bh[next][j<6?min(63,b+p):b]];if(mask==z||v>d[i+210]+1e-11)d[i+210]=v,row[i]=j;}
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=d[j];d[i]=s/6;}
 if(r<2){iota(k[r],k[r]+462,0);for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j]+1e-11)d[j]=d[i],k[r][j]=k[r][i];}
 }
 V[m][b]=d[0];
 double prob[462]={};prob[0]=1;
 for(int r=2;r>=0;r--){
 for(int i=0;i<210;i++){double a=prob[i]/6;prob[i]=0;for(int j:child[i])prob[j]+=a;}
 if(r)for(int i=210;i<462;i++)if(k[r-1][i]!=i){prob[k[r-1][i]]+=prob[i];prob[i]=0;}
 }
 double trans[15][51]={};auto &out=stats[m][b];out={};
 for(int h=0;h<252;h++)trans[row[h]][pts[row[h]][h]]+=prob[h+210];
 for(int mask=z;mask;mask&=mask-1){
 int j=__builtin_ctz(mask),next=m^(1<<j);
 for(int p=0;p<=50;p++)if(double w=trans[j][p]){
 int nb=bh[next][j<6?min(63,b+p):b];auto &t=stats[next][nb];
 for(int i=0;i<17;i++)out.a[i]+=w*t.a[i];
 out.a[j]+=w*p;out.a[16]+=w*p*(p+2*V[next][nb]);
 }}
 assert(abs(accumulate(out.a,out.a+16,0.)-d[0])<1e-7);
}
#include "init.h"
iota(order,order+15,0);
for(int m=0;m<64;m++)for(int j=0;j<6;j++)if(m>>j&1)upper[m]+=5*(j+1);
for(int m=0;m<32768;m++)for(int b=0;b<=63;b++)bh[m][b]=(b+upper[m&63]<63?0:b);
V[0][63]=50;stats[0][63].a[15]=50;stats[0][63].a[16]=2500;
cout<<setprecision(13);
for(int variant=0;variant<4;variant++){
 iota(order,order+15,0);
 if(variant==1)rotate(order,order+14,order+15);
 if(variant==2)reverse(order,order+15);
 if(variant==3){V[0][63]=0;stats[0][63]={};}
 for(int n=15;n>=1;n--){
 for(int k=n==15?1:n+1;k<=15;k++){
 int tail=0;for(int i=0;i<k-n;i++)tail|=1<<order[14-i];
 #pragma omp parallel for schedule(dynamic,4)
 for(int m=1;m<=32767;m++)if(__builtin_popcount(m)==k&&(m&tail)==tail){
 int z=m^tail;
 for(int b=0;b<=63;b++)if(ok[63^(m&63)][b]&&bh[m][b]==b)solve(m,b,z);
 }}
 auto &r=stats[32767][0];double ev=V[32767][0];
 cout<<variant<<","<<n<<","<<ev<<","<<sqrt(r.a[16]-ev*ev);
 for(int j=0;j<16;j++)cout<<","<<r.a[j];cout<<endl;

 double gap=1000;int worst=-1;
 for(int h=0;h<252;h++){
 double alt=-1e9;
 for(int j=0;j<15;j++)if(j!=9){
 int p=pts[j][h];alt=max(alt,p+V[32767^(1<<j)][j<6?p:0]);
 }
 double diff=alt-pts[9][h]-V[32767^512][0];
 if(diff<gap)gap=diff,worst=h;
 }
 cerr<<setprecision(13)<<"min gap "<<gap<<" hand ";for(int j=0;j<6;j++)cerr<<string(hands[210+worst][j],49+j);cerr<<endl;
 for(int last=0;last<15;last++){
 for(int j=0;j<15;j++)if(j!=last){
 int mask=32767^(1<<j);
 for(int b=0;b<=63;b++)if(ok[63^(mask&63)][b])solve(mask,b,mask^(1<<last));
 }
 for(int prev=0;prev<15;prev++)if(prev!=last){
 solve(32767,0,32767^(1<<last)^(1<<prev));
 cout<<prev<<","<<last<<","<<V[32767][0]<<endl;
 }
 }
 return 0;
 }
 }
}
