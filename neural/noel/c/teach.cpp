#include "teach.h"
int main(){
 setup();readV();mt19937 rng(1204);
 for(int g=0;g<24000;g++){int m=32767,r=63;
 for(int h=0;h<15;h++){
 float t[465]={};teach(m,r,t);int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),b=0;
 for(int i=1;i<n;i++)if(t[ix[i]]+y[i]>t[ix[b]]+y[b])b=i;
 int u=ix[b],row=u<420?15:u<456?(u-420)/6:u-450;
 unsigned short rec[6]={(unsigned short)m,(unsigned short)r,(unsigned short)j,(unsigned short)k,(unsigned short)(u<420?u%210:j),(unsigned short)row};
 fwrite(rec,2,6,stdout);
 if(row==15){j=roll(u%210,rng);continue;}
 if(row<6)r=max(0,r-score[row][j]);m^=1<<row;break;
 }}}
}
