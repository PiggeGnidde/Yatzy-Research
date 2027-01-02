#include "wp1core.hpp"
int main(){
 for(int m=0;m<64;m++)for(int j=0;j<6;j++)if(m>>j&1)cap[m]+=5*(j+1);
 for(int m=1;m<32768;m++){set<int> ds{63};
 for(int j=0;j<6;j++)if(!(m>>j&1)){auto old=ds;for(int d:old)for(int k=1;k<=5;k++)ds.insert(max(0,d-k*(j+1)));}
 set<int> keys;for(int d:ds)keys.insert(id(m,d));for(int key:keys)states[__builtin_popcount(m)].push_back(key);}
 Board B(5,nullptr);
 P u;u.fill(1./6);Model M(u,u,0);
 for(int l=1;l<=15;l++){
 #pragma omp parallel for schedule(dynamic,32)
 for(int key:states[l]){Policy pol;M.V[key]=solve(B,M,key,pol);}
 }
 cerr<<setprecision(12)<<M.V[id(32767,63)]<<endl;
 struct Compact {uint16_t hold[2][252]; uint8_t score[252];};
 vector<Compact*> cache(32768*65);
 for(int rate:{0,1,5,20,100}){
 mt19937 gen(772+rate), noise(323+rate);
 uniform_int_distribution<int> dice(1,6),randomMask(0,31),pct(1,100);
 long changes=0,decisions=0;
 for(int game=0;game<12000;game++){
 int key=id(32767,63);
 for(int round=0;round<15;round++){
 if(!cache[key]){
 Policy p;solve(B,M,key,p);auto q=cache[key]=new Compact;
 for(int i=0;i<252;i++){q->score[i]=p.score[B.F+i];for(int j=0;j<2;j++)q->hold[j][i]=p.hold[j][B.F+i];}}
 auto q=cache[key];A x={};int c;
 for(int r=2;r>=0;r--){
 for(int&i:x)if(!i)i=dice(gen);
 c=B.idx.at(B.sortg(x));int h=r?q->hold[r-1][c-B.F]:c;
 if(r){
 ++decisions;
 if(pct(noise)<=rate){
 A temp=x;int bits=randomMask(noise);
 for(int i=0;i<5;i++)if(bits>>i&1)temp[i]=0;
 int other=B.idx.at(B.sortg(temp)); changes+=other!=h;h=other;
 }}
 bool end=h==c;
 putchar(x[0]);putchar(end?1+(round==14):0);
 if(end){putchar(0);break;}
 int counts[7]={};for(auto f:B.hands[h])counts[f]++;
 A order={0,1,2,3,4};shuffle(order.begin(),order.end(),gen);
 for(int j:order)if(--counts[x[j]]<0)x[j]=0;
 putchar(!x[0]);
 }
 int f=q->score[c-B.F],d=key%65;
 key=id((key/65)^(1<<f),d==64?64:d-(f<6?B.a[c].s[f]:0));
 }
 }
 cerr<<rate<<" "<<changes<<" "<<decisions<<"\n";
 }
}
