#include "common.h"
#include "dp.h"
int codes[7776][256];
int main(){
 setup();auditsetup();
 for(int i=0;i<7776;i++)for(int k=0;k<256;k++){
 auto c=h[base[i]];for(int u=1;u<=6;u++)c[u]=k>>u&1?(k&128?1:c[u]):0;
 codes[i][k]=ids[c];}
 ofstream out("training",ios::binary);
 #pragma omp parallel for ordered schedule(dynamic)
 for(int g=0;g<40000;g++){
 mt19937 rng(1245825+g);int m=32767,b=0;
 vector<Sample> batch;
 while(m){
 double d[3][462]={},fin[462]={};int pol[3][462]={};
 for(int z=m;z;z&=z-1){
 int l=__builtin_ctz(z);auto w=V[m^(1<<l)];
 for(int q=210;q<462;q++){int p=D[lookup[q]].p[l];double v=p+w[l<6?min(63,b+p):b];if(z==m||v>d[0][q])d[0][q]=v,pol[0][q]=l;}
 }
 double ev[3][462]={};
 for(int r=1;r<=2;r++){
 copy(d[r-1],d[r-1]+462,d[r]);
 for(int q=209;q>=0;q--){double s=0;for(int u:child[q])s+=d[r][u];d[r][q]=s/6;}
 copy(d[r],d[r]+462,ev[r]);
 iota(pol[r],pol[r]+462,0);
 for(int q=0;q<210;q++)for(int u:child[q])if(d[r][q]>d[r][u])d[r][u]=d[r][q],pol[r][u]=pol[r][q];
 }
 int i=roll(rng);
 for(int r=2;r>=1;r--){
 int k[16],n=options(i,m,k);Sample s{i,m,b,r,{}};
 double best=1e6;int use=0;
 for(int j=0;j<n;j++){
 double l=d[r][base[i]]-ev[r][codes[i][k[j]]];s.loss[j]=l;
 if(l<best)best=l,use=k[j];}
 batch.push_back(s);
 if(g%4==0&&rng()%4==0)use=k[rng()%n];
 draw(i,use,roll(rng));
 }
 Sample s{i,m,b,0,{}};int j=pol[0][base[i]];
 for(int z=m;z;z&=z-1){int l=__builtin_ctz(z);int p=D[i].p[l];s.loss[l]=d[0][base[i]]-p-V[m^(1<<l)][l<6?min(63,b+p):b];}
 batch.push_back(s);
 if(g%4==0&&rng()%10==0)j=__builtin_ctz(m);
 if(j<6)b=min(63,b+D[i].p[j]);m^=1<<j;
 }
 #pragma omp ordered
 out.write((char*)batch.data(),batch.size()*sizeof(Sample));
 }
}
