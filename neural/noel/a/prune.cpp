#include "policy.h"
int main(int argc,char**argv){
 setup();load(argv[1]);vector<int> hits(H.q.size());
 ifstream f("train.dat",ios::binary);unsigned short d[6];
 while(f.read((char*)d,sizeof d)){
 auto [m,r,j,k,u,row]=d;if(!k)continue;
 int x[32]={};for(int l=0;l<15;l++)x[l]=m>>l&1;x[15]=r;x[16]=k;
 for(int l=0;l<6;l++)x[17+l]=a[j][l];
 for(int i=5;i>=0;i--)if(int c=a[j][i]){
 x[23]=i;x[24]=c;x[25]=m>>i&1;
 int z=0;while(true){hits[z]++;auto g=H.q[z];if(g.l<0){x[26+i]=g.v!=0;break;}z=x[g.f]<=g.t?g.l:g.h;}
 }}
 for(int h=2;h<argc;h++){
 int t=atoi(argv[h]);string name="5"+string(argv[1])+argv[h];ofstream out("h"+name);
 auto v=H.q;
 for(int i=v.size()-1;i>=0;i--){
 auto&g=v[i];if(g.l>=0&&min(hits[g.l],hits[g.h])<=t)g=v[hits[g.l]>hits[g.h]?g.l:g.h];}
 out<<v.size()<<endl;for(auto u:v)out<<u.f<<" "<<u.t<<" "<<u.l<<" "<<u.h<<" "<<u.v<<"\n";
 for(int i=0;i<4;i++){string s="_"+to_string(i);filesystem::copy_file("r773"+s,"r"+name+s,filesystem::copy_options::overwrite_existing);}
 }}
