#include "probe.h"
void configure(Policy& p,string mode){
 p.load("12-26-12");
 if(mode[0]=='m'){int mask=stoi(mode.substr(1),nullptr,16);for(int l=11;l>=0;l--)for(int k:{0,2})if(!((mask>>(l+6*k))&1))p.rr[k].erase(p.rr[k].begin()+l);}
 if(mode=="none"||mode=="first")p.rr[2].clear();
 if(mode=="none"||mode=="bonus")p.rr[0].clear();
 if(mode=="few"){auto x=p.rr[0],y=p.rr[2];p.rr[0]={x[0],x[3],x[7],x[10]};p.rr[2]={y[0],y[2],y[4],y[6]};}
}
int decide(Policy& p,int j,int k,int& tickets,int& hi,mt19937& gen,int*raw=nullptr,int*act=nullptr){
 vector<int> hand;for(int f=0;f<6;f++)for(int t=0;t<a[j][f];t++)hand.push_back(f);
 if(getenv("DESC"))reverse(hand.begin(),hand.end());
 if(raw){*raw=0;for(int t=0;t<5;t++)*raw|=(1+hand[t])<<(3*t);}
 int best=-1,id=-1;
 if(k){
 int lo=k==1&&tickets;
 if(k==1&&tickets)tickets--;
 int code[32];code[0]=0;
 for(int mask=0;mask<31;mask++){
 if(mask)code[mask]=up[code[mask&(mask-1)]][hand[__builtin_ctz(mask)]];
 if(mask<lo)continue;
 int u=code[mask]+(k-1)*210;
 int z=k==1?p.expected[u]:p.v[u];
 if(z>best||(!z&&!best))best=z,id=u,act?*act=mask:0;
 }}
 int i=p.row[j];if(p.stop[j]>best||(!best&&!p.stop[j])){id=ids[j][i];best=p.stop[j];if(act)*act=32+i;}
 hi=best;return id;
}
