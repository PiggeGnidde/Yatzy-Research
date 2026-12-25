#include "quant.h"
int main(int argc,char**argv){
 int mask1=atoi(argv[3]),mask2=atoi(argv[4]);prepare();W=atoi(argv[2]);Duo p;p.load(argv[1]);
 for(int h=1;h<=15;h++){
 #pragma omp parallel for schedule(dynamic,8) firstprivate(p)
 for(int m=1;m<=32767;m++)if(__builtin_popcount(m)==h)for(int r=0;r<=63;r++){
 int v[465],peak[462];double b[462],c[462],extra[462],opt[462];
 for(int j=210;j<462;j++)peak[j]=-1,extra[j]=opt[j]=-1e8;
 for(int u=m;u;u&=u-1){
 int i=__builtin_ctz(u),next=m^(1<<i);
 for(int a=0;a<=(i<6?5:0);a++){int t=420+(i<6?6*i+a:30+i);v[t]=p.value(bits(m,r,t));}
 for(int j=210;j<462;j++){
 int y=score[i][j],s=i<6?max(0,r-y):r;
 int z=quant(v[ids[j][i]]+512*y);
 double bonus=y+50*(r&&!s);
 if(z>peak[j]){
 peak[j]=z;b[j]=V[next][s]+bonus;c[j]=T[next][s]+bonus;}
 if((mask1>>i)&1)extra[j]=max(extra[j],V[next][s]+bonus);if((mask2>>i)&1)opt[j]=max(opt[j],T[next][s]+bonus);
 }}
 for(int j=210;j<462;j++)b[j]=max(b[j],extra[j]),c[j]=max(c[j],opt[j]);
 for(int k=0;k<3;k++){
 for(int j=209;j>=0;j--){b[j]=c[j]=0;for(int u:up[j]){b[j]+=b[u];c[j]+=c[u];}b[j]/=6;c[j]/=6;}
 
 if(k<2)for(int j=1;j<462;j++)for(int u:dn[j]){b[j]=max(b[j],b[u]);c[j]=max(c[j],c[u]);}}
 V[m][r]=b[0];T[m][r]=c[0];
 }}
 cout<<mask1<<" "<<mask2<<" "<<argv[1]<<" "<<W<<" "<<setprecision(12)<<V[32767][63]<<" "<<T[32767][63]<<endl;
}
