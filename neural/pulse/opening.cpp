#include "policy.h"
int main(int argc,char**argv){
 setup();readV();load(argv[1]);float t[465]={};teach(32767,63,t);
 auto name=[](int u){if(u>=210)return string("row")+to_string(u-210);string s;
 for(int f=5;f>=0;f--)s+=string(a[u][f],char(49+f));return s.empty()?string("0"):s;};
 cout<<"hand rolls play optimal loss\n";
 for(int j=210;j<462;j++)for(int k=2;k>=0;k--){
 int u=play(32767,63,j,k);
 auto label=[&](int i){return i<420?i%210:210+(i<456?(i-420)/6:i-450);};
 int ix[48];float y[48],b=-1e9,q=-1e9;int n=actions(32767,j,k,ix,y),best=-1;
 for(int l=0;l<n;l++){float v=t[ix[l]]+y[l];if(v>b)b=v,best=label(ix[l]);if(label(ix[l])==u)q=v;}
 assert(q>-1e8);string h;for(int f=5;f>=0;f--)h+=string(a[j][f],char(49+f));
 cout<<h<<" "<<k<<" "<<name(u)<<" "<<name(best)<<" "<<b-q<<"\n";
 }}
