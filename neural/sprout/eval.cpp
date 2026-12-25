#include "model.h"
int main(int argc,char**argv){
 setup();readV();int n=atoi(argv[1]);
 for(int z=3;z<argc;z++){
 Model p;p.load(argv[z]);double s=0,s2=0,l[3]={},raw=0;
 #pragma omp parallel for firstprivate(p) reduction(+:l[:3],s,s2,raw)
 for(int g=0;g<n;g++){
 mt19937 rng(atoi(argv[2])+g);int m=32767,r=63;double loss[3]={};float t[O]={},v[O]={};
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 for(int i=0;i<na;i++)v[ix[i]]=p.value(bits(m,r,ix[i]))/512.f;
 int u=pick(m,j,k,v,t,loss+k,rng);if(u<0){int i=-1-u;raw+=score[i][j];if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }raw+=50*(!r);double a=0;for(int k=0;k<3;k++)a+=loss[k],l[k]+=loss[k];s+=a;s2+=a*a;
 }
 printf("%s %d %.6f %.6f %.6f %.6f %.6f %.6f\n",argv[z],n,V[32767][63]-s/n,sqrt((s2/n-s*s/n/n)/n),l[2]/n,l[1]/n,l[0]/n,raw/n);fflush(stdout);
 }}
