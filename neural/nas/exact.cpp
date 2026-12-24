#ifndef HEADER
#define HEADER "net.h"
#endif
#include HEADER
double exact(int m,int r){
 Net net;net.forward(m,r);float *v=net.v;
 float stop[462];double gain[462],b[462];
 fill(stop+210,stop+462,-1e8f);
 for(int h=m;h;h&=h-1){
 int i=__builtin_ctz(h),l=m^(1<<i);
 double c[51];for(int z=0;z<=(i<6?5:0);z++){
 int y=z*(i+1),s=max(0,r-y);c[y]=U[l][s]+(r&&!s)*50;}
 for(int j=210;j<462;j++){
 int y=score[i][j];float pred=v[ids[j][i]]+y;
 if(pred>stop[j]){stop[j]=pred;gain[j]=c[i<6?y:0]+y;}}
 }
 copy(gain+210,gain+462,b+210);
 for(int k=0;k<3;k++){
 for(int j=209;j>=0;j--){auto &d=up[j];b[j]=(b[d[0]]+b[d[1]]+b[d[2]]+b[d[3]]+b[d[4]]+b[d[5]])*(1./6);}
 if(k==2)break;
 float *q=v+210*k;int best[462];
 for(int j=0;j<462;j++){
 int u=j<210?j:0;
 for(int i:dn[j])if(i!=j){int a=best[i];if(q[a]>q[u]||(q[a]==q[u]&&a<u))u=a;}
 best[j]=u;if(j>=210)b[j]=q[u]>=stop[j]?b[u]:gain[j];
 }}
 return b[0];
}
int main(int argc,char**argv){
 beginGame();vector<int> rs[64];
 for(int h=0;h<64;h++){
 set<int> s={63};for(int f=1;f<=6;f++)if(!(h>>(f-1)&1)){auto old=s;for(int u:old)for(int z=1;z<=5;z++)s.insert(max(0,u-z*f));}
 rs[h].assign(s.begin(),s.end());
 }
 for(int z=1;z<argc;z++){
 FILE *file=fopen(argv[z],"rb");if(!file||fread(&W,1,sizeof W,file)!=sizeof W||fgetc(file)!=EOF)abort();fclose(file);
 for(int k=1;k<=15;k++){
 cerr<<k<<" "<<flush;
 #pragma omp parallel for schedule(dynamic,4)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==k)for(int r:rs[m&63])U[m][r]=exact(m,r);
 }
 cout<<argv[z]<<" "<<setprecision(12)<<U[32767][63]<<endl;
 }}
