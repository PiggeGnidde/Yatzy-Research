#include "core.h"
double w[32][153];
int main(int argc,char**argv){
 setup();double R=atof(argv[1]);
 for(int fifth:{14,7}){
 int row[]={9,11,12,13,fifth};
 int maxp=target[fifth]+102;
 for(int m=1;m<=31;m++)for(int need=0;need<=maxp;need++){
 double d[462]={};
 for(int j=0;j<5;j++)if(m>>j&1)for(int i=0;i<252;i++){
 int next=max(0,need-pts[row[j]][i]);
 double v=m==(1<<j)?(next?0:R):w[m^(1<<j)][next];
 d[i+210]=max(d[i+210],v);
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int u:child[i])s+=d[u];d[i]=s/6;} for(int i=0;i<210;i++)d[i]-=1;
 if(r<2)for(int i=0;i<210;i++)for(int u:child[i])d[u]=max(d[u],d[i]);
 }
 w[m][need]=d[0];
 }
 int j=maxp;while(w[31][j]<=0)j--;
 cout<<fifth<<" "<<j<<" "<<w[31][j]<<" "<<(j==maxp?-1:w[31][j+1])<<endl;
 }}
