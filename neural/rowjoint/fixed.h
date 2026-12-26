#include "specialist.h"
int W1[52][96],W2[96][64],W3[64];
void initfix(){
 loadnet();
 for(int i=0;i<52;i++)for(int j=0;j<96;j++)W1[i][j]=round(A1[i][j]*1024);
 for(int i=0;i<96;i++)for(int j=0;j<64;j++)W2[i][j]=round(A2[i][j]*1024);
 for(int j=0;j<64;j++)W3[j]=round(A3[j]*1024);
}
int estimate(int m,int r,int u){
 int i=u<456?(u-420)/6:u-450,f=i<6?i+1:0,c=f?u%6:0,b=w[m&63],d=r-3*b,g=r-f*c,l=b-f;
 int X[52]={},h[96]={},z[64]={},y=0;
 for(int k=0;k<15;k++)X[k]=1024*(m>>k&1);X[15+i]=1024;X[30+c]=1024;
 int feat[]={r*1024/63,b*1024/21,d*1024/10,g*1024/63,l*1024/21,(g-3*l)*1024/10,1024*(g<=0),1024*(g>5*l),1024*(r==0),1024*(r>5*b),__builtin_popcount(m)*1024/15,clamp(g-3*l,-5,5)*1024/5,clamp(d,-5,5)*1024/5,clamp(g-5*l,-6,6)*1024/6,clamp(r-5*b,-6,6)*1024/6,1024};
 copy(feat,feat+16,X+36);
 for(int k=0;k<52;k++)if(X[k])for(int j=0;j<96;j++)h[j]+=X[k]*W1[k][j];
 for(int k=0;k<96;k++)if(h[k]>0)for(int j=0;j<64;j++)z[j]+=min(65535,(h[k]+512)>>10)*W2[k][j];
 for(int j=0;j<64;j++)y+=clamp((z[j]+512)>>10,0,65535)*W3[j];
 return (3*y+8192)>>14;
}
