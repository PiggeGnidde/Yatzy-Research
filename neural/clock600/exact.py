from pathlib import Path
src=Path('late.cpp').read_text().replace('#include "probe.h"','''#include "later.h"
vector<array<unsigned char,31>> orders[462];
void initorders(){
 for(int j=210;j<462;j++){
 vector<int> h;for(int f=0;f<6;f++)for(int t=0;t<a[j][f];t++)h.push_back(f);
 do{
 array<unsigned char,31> ix={};for(int m=1;m<=30;m++)ix[m]=up[ix[m&(m-1)]][h[__builtin_ctz(m)]];
 orders[j].push_back(ix);
 }while(next_permutation(h.begin(),h.end()));
 }}
using Split=vector<pair<int,double>>;
const Split& split(int j,unsigned bits){
 static thread_local unordered_map<unsigned long long,Split> cache;
 auto& x=cache[((unsigned long long)j<<32)|bits];if(x.size())return x;
 int counts[210]={};bool use[210]={};for(unsigned b=bits;b;b&=b-1)use[legal[j][__builtin_ctz(b)]]=true;
 for(auto& seq:orders[j])for(auto u:seq)if(use[u]){counts[u]++;break;}
 for(int u:legal[j])if(counts[u])x.emplace_back(u,counts[u]/double(orders[j].size()));
 return x;
}''').replace('p.load("12-26-12");','configure(p,"m015fff");initorders();').replace('31616','31611').replace('31615','31610')
src=src.replace('int hi,u;', 'int hi=0,u;')
a=src.index(' if(id<420)');b=src.index(' }}}',a)
src=src[:a]+''' if(id<420&&hi>0){
 if(k==1&&l==0&&p.expected[0]>=hi)mass[0][b]+=q;
 else{
 unsigned bits=0;int x=0;
 for(int v:legal[j]){
 if((k==2?p.v[v+210]:v?p.expected[v]:-1)==hi)bits|=1u<<x;
 x++;}
 assert(bits);
 if(!(bits&(bits-1)))mass[id%210][b]+=q;
 else for(auto [v,frac]:split(j,bits))mass[v][b]+=q*frac;
 }
 }else{int i=p.row[j];assert(p.stop[j]>0||hi==0);if(!p.stop[j])i=31-__builtin_clz(m);out[i][score[i][j]][b]+=q;}
''' +src[b:]
src=src.replace('if(id<420&&hi>0)', 'if(id<420&&(hi>0||(k==1&&l==0&&p.expected[0]>0)))')
Path('exact.cpp').write_text(src)
