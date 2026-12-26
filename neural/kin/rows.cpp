#include "policy.h"
int main(){
 precision=11;samples=5;firstcap=8;prepare();readV();Policy p;p.load("12-26-12");mt19937 gen(34433);
 for(int g=0;g<22000;g++){
 int m=32767,r=63;
 for(int d=0;d<15;d++){int j=roll(0,gen);float t[465];teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),b=0;
 for(int i=1;i<n;i++)if(t[ix[i]]+y[i]>t[ix[b]]+y[b])b=i;
 int u=ix[b];if(u<420){j=roll(u%210,gen);continue;}
 for(int z=0;z<2;z++){
 int jj=z?roll(0,gen):j;
 float high=-1e9;
 for(int v=m;v;v&=v-1){int i=__builtin_ctz(v);high=max(high,t[ids[jj][i]]+score[i][jj]);}
 for(int v=m;v;v&=v-1){int i=__builtin_ctz(v),a0=ids[jj][i];float q=t[a0],base=p.val(m,r,a0)/512.f;
 float row[]={float(m),float(r),float(a0-420),q,base,high-q-score[i][jj],float(z)};
 fwrite(row,sizeof(float),7,stdout);}
 }
 int l=u<456?(u-420)/6:u-450;if(l<6)r=max(0,r-score[l][j]);m^=1<<l;break;}}}}
