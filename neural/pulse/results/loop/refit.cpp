#define main searchmain
#include "train.cpp"
#undef main
int main(int argc,char**argv){
 vector<Gene> gs;ifstream in(argv[1]);Gene g;
 while(in>>g.x[0]){for(int j=1;j<6;j++)in>>g.x[j];in>>g.a>>g.b>>g.h>>g.k;gs.push_back(g);}
 int h=2*gs.size();vector<float>w,r;
 for(int k=0;k<2;k++){
 auto f=fopen(k?"s42.dat":"stats.dat","rb");Pair x;
 while(fread(&x,sizeof(x),1,f)){
 dataSet.push_back(x);pred.push_back(x.gap);
 w.push_back((k?1.f:.6f)/(1+.09f*x.teacher*x.teacher));r.push_back(x.teacher-x.gap);
 }fclose(f);}
 int n=r.size();vector<vector<int8_t>> a(h,vector<int8_t>(n));vector<int> coeff;
 for(int j=0;j<h;j+=2){
 auto u=gs[j/2];coeff.push_back(u.h);coeff.push_back(u.k);
 for(int t=0;t<2;t++)hist[endreg+t].resize(n*2);
 validate(u,true);
 for(int t=0;t<2;t++){
 auto &v=hist[endreg+t];for(int i=0;i<n;i++){a[j+t][i]=(v[2*i]>>3)-(v[2*i+1]>>3);
 r[i]-=a[j+t][i]*coeff[j+t]/1024.f;}}
 endreg+=2;}
 int n0=filesystem::file_size("stats.dat")/sizeof(Pair);
 for(int i=n0;i<n;i++)for(int j=0;j<92;j++)r[i]+=a[j][i]*coeff[j]/1024.f;
 vector<int> order(h);iota(order.begin(),order.end(),0);
 rng.seed(123);
 for(int it=0;it<24;it++){
 shuffle(order.begin(),order.end(),rng);
 for(int j:order){
 float xy=0,xx=1;
 #pragma omp simd reduction(+:xy,xx)
 for(int i=0;i<n;i++){float x=a[j][i],v=w[i]*x;xy+=v*clamp(r[i],-4.f,4.f);xx+=v*x;}
 float ideal=coeff[j]+xy/xx*1024;int q=abs(ideal);
 int z=q<atoi(argv[2])?0:(1<<(31-__builtin_clz(q)));if(q>1.5*z)z*=2;
 z=ideal<0?-z:z;
 if(argc>3)z=q<atoi(argv[2])?0:round(ideal/atoi(argv[3]))*atoi(argv[3]);if(z!=coeff[j]){float d=(z-coeff[j])/1024.f;coeff[j]=z;for(int i=0;i<n;i++)r[i]-=a[j][i]*d;}
 }}
 for(int i=0;i<gs.size();i++){auto &u=gs[i];for(auto k:u.x)cout<<k<<" ";cout<<u.a<<" "<<u.b<<" "<<coeff[2*i]<<" "<<coeff[2*i+1]<<endl;}
}
