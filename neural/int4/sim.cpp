#ifndef HEADER
#define HEADER "net2.h"
#endif
#include HEADER
int main(int argc,char**argv){
 beginGame();readV();
 int n=atoi(argv[1]);
 for(int z=2;z<argc;z++){
 FILE *file=fopen(argv[z],"rb");if(!file||fread(&W,1,sizeof W,file)!=sizeof W||fgetc(file)!=EOF)abort();fclose(file);
 double s=0,s2=0,l[3]={};
 #pragma omp parallel for reduction(+:l[:3],s,s2)
 for(int g=0;g<n;g++){
 mt19937 rng(4000000+g);int m=32767,r=63;double loss[3]={};float t[O]={},v[O]={};Ctx c;Cell cell;
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);c.initC(m,r);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 for(int i=0;i<na;i++)v[ix[i]]=cell.eval(c,ix[i]);
 int u=pick(m,j,k,v,t,loss+k,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }double a=0;for(int k=0;k<3;k++)a+=loss[k],l[k]+=loss[k];s+=a;s2+=a*a;
 }
 printf("%s %d %.6f %.6f %.6f %.6f %.6f\n",argv[z],n,V[32767][63]-s/n,sqrt((s2/n-s*s/n/n)/n),l[2]/n,l[1]/n,l[0]/n);fflush(stdout);
 }}
