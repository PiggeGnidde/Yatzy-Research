// Reuse identical training and random draws, then turn one mechanism off at test time.
#define main learning_run
#include "learning.cpp"
#undef main
int main(){
 init();State dummy(0,32767,0,1);Match test(dummy,0);
 for(int k=0;k<2;k++){ifstream model("forest"+to_string(k));for(int l=0;l<110;l++){
 int n;model>>n;assert(model&&n<=96);for(int i=0;i<n;i++){auto &a=trees[k][l][i];model>>a.f>>a.t>>a.l>>a.r>>a.v;}}}
 auditsetup();
 for(int i=0;i<7776;i++)for(int k=0;k<256;k++){
 auto c=h[base[i]];for(int u=1;u<=6;u++)c[u]=k>>u&1?(k&128?1:c[u]):0;
 codes[i][k]=ids[c];}
 assert(abs(V[32767][0]-248.439989)<1e-5);
 cout<<"profile,arm,variant,mean,paired_change,paired_ci95"<<endl;
 #pragma omp parallel for schedule(dynamic)
 for(int n=0;n<8;n++){
 Player p;p.id=n/2;p.arm=n%2;
 for(int g=1;g<=1000;g++)p.game(g,20000000+g,true);
 const int N=3000;
 vector<double> ref(N);
 for(int m=0;m<5;m++){
 Player q=p;
 if(m==1||m==3)q.patterns=Memory(8192);
 if(m==2||m==3)q.noSlip=true;
 if(m==4){q.patterns=Memory(8192);q.exact=Memory(10000);}
 double S=0,A=0,B=0;
 for(int i=0;i<N;i++){
 double l=q.game(1000,40000000+i,false);if(!m)ref[i]=l;
 double d=l-ref[i];A+=d;B+=d*d;S+=l;
 }
 #pragma omp critical
 cout<<p.id<<","<<p.arm<<","<<m<<","<<S/N<<","<<A/N<<","<<1.96*sqrt(max(0.,B-A*A/N)/(N*(N-1.)))<<endl;
 }
 }
}
