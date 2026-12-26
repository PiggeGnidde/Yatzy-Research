#include<bits/stdc++.h>
using namespace std;
using D=array<int,6>;
D a[462],up[462],dn[462]; int score[15][462],w[64]; map<D,int> idx;
void init(){
 int n=0;
 for(int k=0;k<=5;k++)for(int x=0;x<46656;x++){D d;int t=x,s=0;for(auto &z:d)z=t%6,t/=6,s+=z;if(s==k)idx[d]=n,a[n++]=d;}
 for(int j=0;j<n;j++){
 auto d=a[j];int p=0,q=0,tr=0;
 for(int i=0;i<6;i++){
 if(j<210){d[i]++;up[j][i]=idx.at(d);d[i]--;}
 dn[j][i]=j;if(d[i]){d[i]--;dn[j][i]=idx.at(d);d[i]++;}
 int f=i+1;score[i][j]=d[i]*f;score[13][j]+=d[i]*f;
 if(d[i]>=2)q=p,p=f;if(d[i]>=3)tr=f;if(d[i]>=4)score[9][j]=4*f;if(d[i]==5)score[14][j]=50;
 }
 score[6][j]=2*p;score[7][j]=q?2*(p+q):0;score[8][j]=3*tr;
 score[10][j]=d[0]&&d[1]&&d[2]&&d[3]&&d[4]?15:0;
 score[11][j]=d[5]&&d[1]&&d[2]&&d[3]&&d[4]?20:0;
 score[12][j]=tr&&q?score[13][j]:0;
 }
 for(int m=0;m<64;m++)for(int i=0;i<6;i++)if(m>>i&1)w[m]+=i+1;
}
double V[32768][64],T[32768][64],U[32768][64];
struct P{double v,t;P operator+(P b)const{return {v+b.v,t+b.t};} P operator*(double f)const{return {v*f,t*f};}bool operator<(P b)const{return v<b.v;}};
template<class X> double calc(int m,int r){
 X b[462];for(int j=210;j<462;j++)b[j]=X{-1e6};
 for(int h=m;h;h&=h-1){
 int i=__builtin_ctz(h),l=m^(1<<i);
 X c[51];for(int z=0;z<=(i<6?5:0);z++){
 int y=z*(i+1),s=max(0,r-y);double bonus=(r&&!s)*50;
 if constexpr(is_same_v<X,P>)c[y]={T[l][s]+bonus,U[l][s]+bonus};else c[y]=V[l][s]+bonus;
 }
 for(int j=210;j<462;j++){
 int y=score[i][j];X v=c[i<6?y:0];if constexpr(is_same_v<X,P>)v.v+=y,v.t+=y;else v+=y;
 b[j]=max(b[j],v);}
 }
 for(int k=0;k<3;k++){
 for(int j=209;j>=0;j--){auto &d=up[j];b[j]=(b[d[0]]+b[d[1]]+b[d[2]]+b[d[3]]+b[d[4]]+b[d[5]])*(1./6);}
 if(k<2)for(int j=1;j<462;j++)for(int i:dn[j])b[j]=max(b[j],b[i]);
 }
 if constexpr(is_same_v<X,P>)return b[0].t;else return b[0];
}
template<class X>void solve(double (&A)[32768][64]){
 for(int k=1;k<=15;k++){
 #pragma omp parallel for schedule(dynamic,8)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==k){
 int W=w[m&63],lim=min(63,5*W+1);
 for(int r=0;r<=lim;r++)A[m][r]=calc<X>(m,r);
 for(int r=lim+1;r<=63;r++)A[m][r]=A[m][lim];
 }}
 cerr<<setprecision(12)<<A[32767][63]<<endl;
}
#ifndef TRAIN
int main(){init();solve<double>(V);fwrite(V,1,sizeof V,fopen("V","wb"));}
#endif


