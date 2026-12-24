#include "engine.h"
const char *name[]={"1","2","3","4","5","6","pair","pairs","trips","quads","small","large","house","chance","yatzy"};
string hand(int i){string s;for(int x=0;x<6;x++)s+=string(hands[i][x],char(49+x));return s;}
int main(int argc,char**argv){
 init();int g=atoi(argv[1]);double R=atof(argv[2]);
 double x=solve(g,R,1);int D=max(0,332-g),U=min(42,374-g);
 string tag=string(argv[1])+"_"+argv[3];ofstream info("open"+tag+".csv");
 info<<"dice,roll,decision,net,afterRollProbability\n";
 double d[462]={};int pol[3][462];int row[462];
 for(int i=210;i<462;i++){
 row[i]=-1;for(int j=0;j<15;j++){
 int loss=target[j]-pts[j][i-210],next=j<6?D:max(0,D-loss),u=U-loss+D-next;if(u<0)continue;
 double v=f[M^(1<<j)][next][u];if(v>d[i])row[i]=j,d[i]=v;
 }}
 double v[3][462];
 for(int r=0;r<3;r++){
 if(r){
 for(int i=209;i>=0;i--){d[i]=0;for(int j:child[i])d[i]+=d[j];d[i]/=6;}
 for(int i=0;i<210;i++)d[i]-=1;
 }
 iota(pol[r],pol[r]+462,0);
 if(r)for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j]+1e-11)d[j]=d[i],pol[r][j]=pol[r][i];
 for(int i=210;i<462;i++)v[r][i]=d[i];
 }
 double prob[462]={};prob[0]=1;double drop[3]={},kept[3]={},start=0,rows[15][31]={};
 for(int r=2;r>=0;r--){
 for(int i=0;i<210;i++){for(int j:child[i])prob[j]+=prob[i]/6;prob[i]=0;}
 for(int i=210;i<462;i++){
 int k=pol[r][i],j=row[i];double p=prob[i];prob[i]=0;if(r==2)start+=p*v[r][i];
 string act;
 if(v[r][i]<=1e-10)drop[2-r]+=p,act="restart";
 else if(k<210){prob[k]+=p;act="keep-"+hand(k);}
 else {kept[2-r]+=p;int points=pts[j][i-210];if(points<=30)rows[j][points]+=p;act="score-"+string(name[j])+"-"+to_string(points);}
 info<<hand(i)<<","<<3-r<<","<<act<<","<<setprecision(11)<<v[r][i]<<","<<p<<"\n";
 }
 }
 assert(abs(start-1-x)<1e-6);
 cout<<tag<<" R "<<R<<" residual "<<x<<" drop ";for(double z:drop)cout<<z<<" ";cout<<" score ";for(double z:kept)cout<<z<<" ";cout<<endl;
 for(int j=0;j<15;j++){
 cout<<name[j]<<" viable:";for(int p=0;p<=target[j];p++){
 int loss=target[j]-p,next=j<6?D:max(0,D-loss),u=U-loss+D-next;
 if(find(pts[j],pts[j]+252,p)==pts[j]+252)continue;
 if(u>=0&&f[M^(1<<j)][next][u]>0)cout<<" "<<p<<"("<<fixed<<setprecision(2)<<f[M^(1<<j)][next][u]<<")";
 }cout<<endl;}
}
