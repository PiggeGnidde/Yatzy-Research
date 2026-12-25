#ifdef MANY
#include "counts.h"
#else
#include "duo.h"
#endif
int main(int argc,char**argv){
 setup();readV();int n=atoi(argv[1]);
 for(int z=2;z<argc;z++){
 Duo p;p.load(argv[z]);double s=0,s2=0,l[3]={},part[3]={},rounds[15]={};
 #pragma omp parallel for firstprivate(p) reduction(+:l[:3],s,s2,part[:3],rounds[:15])
 for(int g=0;g<n;g++){
 mt19937 rng(9471000+g);int m=32767,r=63;double loss[3]={};float t[O]={},v[O]={};
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y),chosen=0;float best[2]={-1e9,-1e9};
 for(int i=0;i<na;i++){
 int u=ix[i],a=u>=420;
 v[u]=p.value(bits(m,r,u))/512.f;
 best[a]=max(best[a],t[u]+y[i]);if(v[u]+y[i]>v[ix[chosen]]+y[chosen])chosen=i;}
 int b=ix[chosen]>=420;
 double route=max(best[0],best[1])-best[b],local=best[b]-(t[ix[chosen]]+y[chosen]);
 part[2]+=route;part[b]+=local;rounds[d]+=route+local;
 int u=pick(m,j,k,v,t,loss+k,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }double a=0;for(int k=0;k<3;k++)a+=loss[k],l[k]+=loss[k];s+=a;s2+=a*a;
 }
 assert(abs(s-part[0]-part[1]-part[2])<n*1e-4);
 cout<<argv[z]<<" "<<n<<" "<<V[32767][63]-s/n<<" "<<sqrt((s2/n-s*s/n/n)/n);
 for(int i=2;i>=0;i--)cout<<" "<<l[i]/n;
 for(auto a:part)cout<<" "<<a/n;for(auto a:rounds)cout<<" "<<a/n;cout<<endl;
 }}
