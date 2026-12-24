#include "gp.h"
int main(int argc,char**argv){
 beginGame();
 for(int z=1;z<argc;z++){
 Program p;p.load(argv[z]);int m=32767;p.reset(m,63);
 D dice={1,0,2,0,1,1};int ix[48];float y[48];
 for(int k=2;k>=0;k--){
 int n=actions(m,idx.at(dice),k,ix,y);
 vector<pair<int,int>> ranked;
 for(int u=0;u<n;u++)ranked.emplace_back(-(p.value(ix[u])+int(1024*y[u])),ix[u]);
 sort(ranked.begin(),ranked.end());
 cout<<argv[z]<<" "<<k<<" ";
 for(int u=0;u<3;u++){
 int id=ranked[u].second;
 if(id<420){cout<<"keep(";for(int i=6;i>0;i--)cout<<string(a[id%210][i-1],'0'+i);cout<<")";}
 else cout<<"row("<<(id<456?(id-420)/6+1:id-455+6)<<")";
 cout<<" "<<-ranked[u].first<<"/1024 ";}
 cout<<"\n";
 }
 }
 // verify meaning of the first evolved instruction over all holds and gap values
 Program p;p.load("one.gp");Program b;b.load("b4.bin");
 for(int m:{32767,32767-8192})for(int r=0;r<=63;r++){
 p.reset(m,r);b.reset(m,r);for(int i=0;i<465;i++){
 int delta=0;if(i>=210&&i<420&&(m&8192)){auto d=::dice[i%210];delta=16*(d.sum-4*d.size);}
 assert(p.value(i)-b.value(i)==delta);}}
}
