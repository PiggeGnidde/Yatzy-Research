struct Edge{double w;int j,p,next,inc;};
vector<Edge> G[1<<21];
void policy(int m,int b){
 int target[]={5,10,15,20,25,30,12,22,18,24,15,20,28,30,50};
 auto &out=G[m*64+b];double sum=0,ev=0;
 double d[462]={};int row[252],k[2][462];
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);auto w=V[m^(1<<j)];
 for(int i=0;i<252;i++){int p=pts[j][i];double v=p+w[j<6?min(63,b+p):b];if(z==m||v>d[i+210]+1e-11)d[i+210]=v,row[i]=j;}
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=d[j];d[i]=s/6;}
 if(r<2){iota(k[r],k[r]+462,0);for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j]+1e-12)d[j]=d[i],k[r][j]=k[r][i];}
 }
 double prob[462]={};prob[0]=1;
 for(int r=2;r>=0;r--){
 for(int i=0;i<210;i++){double a=prob[i]/6;prob[i]=0;for(int j:child[i])prob[j]+=a;}
 if(r)for(int i=210;i<462;i++)if(k[r-1][i]!=i){prob[k[r-1][i]]+=prob[i];prob[i]=0;}
 }


 double trans[15][51]={};
 for(int i=0;i<252;i++)trans[row[i]][pts[row[i]][i]]+=prob[i+210];
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);
 for(int p=0;p<=target[j];p++)if(double w=trans[j][p]){

 int B=j<6?min(63,b+p):b;
 int next=(m^(1<<j))*64+B;
 out.push_back({w,j,p,next,p+50*(b<63&&B==63)});
 sum+=w;ev+=w*(p+V[next/64][B]);
 }}
 assert(abs(sum-1)<1e-8&&abs(ev-V[m][b])<1e-7);
}
