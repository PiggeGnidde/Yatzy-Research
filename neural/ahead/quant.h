#include "both.h"
int len[462];
void prepare(){setup();for(int j=0;j<462;j++)len[j]=accumulate(a[j].begin(),a[j].end(),0);}
using L=long long;
constexpr L scale=7776LL*7776;
int W;L quant(L t){return clamp(t+32768,0LL,65535LL)>>(16-W);}
void plan(Duo &p,int m,int r,int depth,int limit,L *v,L*stop,int*row){
 for(int i=420;i<465;i++)v[i]=scale*p.value(bits(m,r,i));
 fill(stop+210,stop+462,-(1LL<<60));
 for(int u=m;u;u&=u-1){int i=__builtin_ctz(u);
 for(int j=210;j<462;j++){L t=scale*quant(v[ids[j][i]]/scale+512*score[i][j]);if(t>stop[j])stop[j]=t,row[j]=i;}}
 L b[462];copy(stop+210,stop+462,b+210);
 for(int k=0;k<2;k++){
 bool deep=depth>>k&1;
 for(int j=209;j>=0;j--){
 L t=0;if(deep)for(int u:up[j])t+=b[u];
 b[j]=t/6;
 v[210*k+j]=deep&&5-len[j]<=limit?(b[j]/scale)*scale:scale*quant(p.value(bits(m,r,210*k+j)));
 }
 if(!k&&(depth&2)){
 copy(v,v+210,b);
 for(int j=1;j<462;j++)for(int i:dn[j])b[j]=max(b[j],b[i]);
 }
 }
}
