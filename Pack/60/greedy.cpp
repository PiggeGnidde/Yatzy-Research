#include "policy.h"
#include "rules.h"
struct Entry{Match p[2];double v[2]={};};
double gain[40][40][60];int cnt[40][40][60];
void update(Entry&e,int sign){
 for(int j=0;j<2;j++){
 auto f=e.p[j];
 for(M a=f.a;a;a&=a-1)
 for(M h=f.h;h;h&=h-1)
 for(M c=f.c;c;c&=c-1){
 int l=__builtin_ctzll(a),m=__builtin_ctzll(h),n=__builtin_ctzll(c);
 if(j&&e.p[0].fits({l,m,n}))continue;
 gain[l][m][n]+=sign*e.v[j];cnt[l][m][n]+=sign;
 }
 }}
int main(){
 init();ifstream in("training",ios::binary);Sample s;vector<Entry> v;v.reserve(1800000);
 while(in.read((char*)&s,sizeof s)){
 State t(s.i,s.m,s.b,s.r);if(t.len<2)continue;
 Entry e;int p=0;for(int j=0;j<t.len;j++)if(j!=t.B){e.p[p]=Match(t,j);e.v[p++]=s.loss[t.A[t.B].a]-s.loss[t.A[j].a];}
 update(e,1);v.push_back(e);}
 ofstream out("rules");for(int l=1;l<=60;l++){
 Rule r={};double best=0;
 for(int a=0;a<an.size();a++)for(int h=0;h<hn.size();h++)for(int c=0;c<cn.size();c++){
 double g=gain[a][h][c];if(cnt[a][h][c]>=80&&g>best)r={a,h,c},best=g;}
 if(!best)break;
 out<<r.a<<" "<<r.h<<" "<<r.c<<endl;
 cout<<l<<" "<<best/40000<<" "<<cnt[r.a][r.h][r.c]<<" "<<hn[r.h]<<" -> "<<an[r.a]<<" om "<<cn[r.c]<<endl;
 for(int i=0;i<v.size();)if(v[i].p[0].fits(r)||v[i].p[1].fits(r)){update(v[i],-1);v[i]=v.back();v.pop_back();}else i++;
 }}
