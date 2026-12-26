#include "model.h"
int main(int argc,char**argv){
 setup();readV();int n=atoi(argv[1]);unsigned first=atoi(argv[2]);
 for(int f=3;f<argc;f++){string file=argv[f];Mono p;p.load(file.substr(0,file.find(':')));int loops=file.find(':')==string::npos?0:stoi(file.substr(file.find(':')+1));
 double loss=0,sq=0,points=0,by[3]={};
 #pragma omp parallel for reduction(+:loss,sq,points,by[:3])
 for(int g=0;g<n;g++){mt19937 rng(first+g);int m=32767,r=63;double v=0;
 for(int turn=0;turn<15;turn++){
 float t[465];teach(m,r,t);int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 int raw=0;array<int,5> hand;int z=0;for(int i=0;i<6;i++)for(int l=0;l<a[j][i];l++)hand[z++]=i+1;
 shuffle(hand.begin(),hand.end(),rng);for(int x:hand)raw=8*raw+x;
 auto d=choose(p,m,r,j,k,raw,loops);int ix[48];float y[48],opt=-1e9;int na=actions(m,j,k,ix,y);
 for(int i=0;i<na;i++)opt=max(opt,t[ix[i]]+y[i]);
 int i=d.action-32,s=i<0?0:score[i][j];double e=opt-(t[d.next]+s);v+=e;by[k]+=e;
 if(i<0)j=roll(d.next%210,rng);else{points+=s;if(i<6){if(r&&r<=s)points+=50;r=max(0,r-s);}m^=1<<i;break;}
 }}loss+=v;sq+=v*v;}
 cout<<file<<" "<<n<<" "<<setprecision(9)<<loss/n<<" "<<sqrt(max(0.,sq-loss*loss/n)/n/(n-1))<<" "<<points/n;for(int k=2;k>=0;k--)cout<<" "<<by[k]/n;cout<<endl;}}

