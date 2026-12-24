#include "red/game.h"
using namespace std;
#define DECL(name) int name(int,int,int,int,const int*,int,double);
DECL(red1) DECL(blue1) DECL(red2) DECL(blue2)
using Hand=array<int,5>;
using Dist=map<Hand,double>;
map<Hand,Dist> cache;
void roll(Hand d,int i,double p,Dist&out){
 if(i==5){sort(d.begin(),d.end());out[d]+=p;return;}
 if(d[i])roll(d,i+1,p,out);
 else for(int f=1;f<=6;f++){d[i]=f;roll(d,i+1,p/6,out);}
}
Dist& expand(Hand d){
 sort(d.begin(),d.end());auto &out=cache[d];
 if(out.empty())roll(d,0,1,out);
 return out;
}
void evaluate(string name,decltype(&red1) bot){
 Dist current=expand({});
 double voluntary=0,forced=0,fp=0,kept=0,total=0;
 for(int r=2;r>=0;r--){
 Dist next;
 for(auto [h,p]:current){
 // Both implementations use cumulative weights. Each action has a single interval.
 auto actAt=[&](double u){return bot(1,3,102,100,h.data(),r,u);};
 function<void(double,double,int,int)> sweep=[&](double l,double u,int a,int b){
 if(a!=b&&u-l>1e-13){
 double mid=(l+u)/2;int c=actAt(mid);
 sweep(l,mid,a,c);sweep(mid,u,c,b);return;
 }
 double w=(u-l)*p;
 if(a<2){
 total+=w;
 if(!value(a,h.data())){
 if(a==1)kept+=w;
 if(value(1-a,h.data()))voluntary+=w;
 else{forced+=w;if(a==1)fp+=w;}
 }
 }else{
 assert(a>32&&a<64&&r);
 auto d=h;for(int i=0;i<5;i++)if(a>>i&1)d[i]=0;
 for(auto &[out,q]:expand(d))next[out]+=w*q;
 }
 };
 sweep(0,1,actAt(1e-14),actAt(1-1e-14));
 }
 current=move(next);
 }
 assert(abs(total-1)<1e-9);
 cout<<name<<setprecision(12)<<","<<voluntary<<","<<forced<<","<<fp/forced<<","<<kept/(voluntary+forced)<<endl;
}
int main(){
 cout<<"team,voluntary,forced,keepPairGivenForced,keepPairGivenZero\n";
 evaluate("red1",red1);evaluate("blue1",blue1);
 evaluate("red2",red2);evaluate("blue2",blue2);
}
