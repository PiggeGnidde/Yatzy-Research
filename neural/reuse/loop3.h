#include "rank.h"
using Mask64=uint64_t;
Mask64 pins(int m,int r,int j,int i){
 int v=score[i][j],d=r-3*w[m&63],z=d+(i<6?3*(i+1)-v:0);
 Mask64 x=m|(r<<15)|(1ULL<<(21+i))|(Mask64(v)<<36);
 for(int k=0;k<8;k++)x|=Mask64(z>k-4)<<(42+k);
 x|=Mask64(i<6)<<50|Mask64(!r)<<51|Mask64(r>5*w[m&63])<<52|Mask64(v==0)<<53|Mask64(d>0)<<54;
 x|=Mask64(i<6&&r<=v)<<55|Mask64(i<6&&r-v>5*(w[m&63]-i-1))<<56;
 x|=Mask64(i)<<57|Mask64(v>=15)<<61|Mask64(d<=-4)<<62;
 return x;
}
struct Fix {
 vector<Rule> a;
 void load(string s){ifstream f(s);Rule t;while(f>>t.i>>t.j>>t.k>>t.op>>t.step)a.push_back(t);assert(a.size());}
 int apply(PairChoice& q,int m,int r,int j,int& high,int depth=3)const{
 int i=q.order[0];high=-1;
 for(int k=0;k<min(depth,q.n);k++){int l=q.order[k],v=q.v[l];Mask64 x=pins(m,r,j,l);
 for(auto t:a)v+=t.step*t.hit(x);
 v=clamp(v,0,2047);if(v>high)i=l,high=v;}
 return i;}
};
long cost(int n,int rules,int depth=3){
 int k=min(n,depth);
 return k*(rules+1L)+(k-1)*30L+31614L*((k-1)*n-k*(k-1)/2);}
