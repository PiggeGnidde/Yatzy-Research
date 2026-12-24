#include "gp.h"
#include "batch.h"
string key(int id){
 if(id>=420)return "R"+to_string(id<456?(id-420)/6:id-450);
 string t;for(int f=6;f;f--)t+=string(a[id%210][f-1],char(48+f));return t.empty()?"0":t;}
int main(){
 beginGame();readV();readGP("r128.loop");int m=32767,r=63;float t[465];teach(m,r,t);int v[2][13][465];
 for(feedback=0;feedback<2;feedback++)for(steps=1;steps<=12;steps++)batch(m,r,v[feedback][steps]);
 for(int j=210;j<462;j++)for(int k=0;k<3;k++){
 string hand;for(int f=6;f;f--)hand+=string(a[j][f-1],char(48+f));
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),b=0;
 for(int i=1;i<n;i++)if(t[ix[i]]+y[i]>t[ix[b]]+y[b])b=i;
 cout<<hand<<" "<<k<<" "<<key(ix[b]);
 for(int l=0;l<2;l++)for(int z=1;z<=12;z++){
 int q=0;auto w=[&](int i){return v[l][z][ix[i]]+1024*int(y[i]);};
 for(int i=1;i<n;i++)if(w(i)>w(q))q=i;
 cout<<" "<<key(ix[q])<<":"<<w(q);}
 cout<<endl;
 }}
