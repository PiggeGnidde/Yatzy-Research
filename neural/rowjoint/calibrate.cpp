#include "policy.h"
struct Entry{float m,r,u,q,b,regret,z;};
struct Item{int index,val;float loss;};
int main(int argc,char**argv){
 setup();int mode=atoi(argv[1]);int n=mode==0?15:mode==1?45:180;vector<int> d(n);
 vector<vector<Item>> games;
 Entry e;int last=99;
 while(fread(&e,sizeof e,1,stdin)){
 int m=e.m,r=e.r,u=e.u,i=u<36?u/6:u-30,f=i<6?i+1:0,c=f?u%6:0,g=r-f*c,l=w[m&63]-f;
 if(i<=last)games.emplace_back();
 int ix=mode==0?i:mode==1?u:4*u+(mode==2?(g<=0?0:g>5*l?3:g>3*l?2:1):min(3,__builtin_popcount(m)/3));
 games.back().push_back({ix,int(floor((e.b-e.q-e.regret)*16)),e.regret});
 last=i;
 }
 // use smoothed regret gradients near the top
 vector<double> x(n,0),v(n,0);
 for(int t=0;t<100;t++){
 double g[180]={},h[180]={},loss=0;
 for(int k=t%8;k<games.size();k+=8){
 auto& a=games[k];double p=-1e9,q=-1e9;int winner=0;
 for(auto& o:a){if(o.val+x[o.index]>p){p=o.val+x[o.index];winner=&o-&a[0];}q=max(q,-16.*o.loss);}
 loss+=a[winner].loss;
 double z=0,y=0,l[15],r[15];int j=0;
 for(auto& o:a){z+=l[j]=exp((o.val+x[o.index]-p)/6);y+=r[j]=exp((-16.*o.loss-q)/6);j++;}
 j=0;for(auto& o:a){g[o.index]+=r[j]/y-l[j]/z;h[o.index]+=l[j]/z+r[j]/y;j++;}
 }
 for(int i=0;i<n;i++)x[i]=clamp(x[i]+(g[i]-.07*x[i])/(h[i]+4)*8,-60.,60.);
 if(t%20==19)cerr<<t<<" "<<loss<<endl;
 }
 for(double z:x)cout<<round(z)<<endl;
}
