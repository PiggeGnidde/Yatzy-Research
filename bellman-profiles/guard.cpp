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
 cout<<"seed,variant,mean,change,ci95"<<endl;
 #pragma omp parallel for schedule(dynamic)
 for(int seed=0;seed<6;seed++){
 Player p;p.id=3;p.arm=1;p.guarded=true;
 for(int g=1;g<=1000;g++)p.game(g,61000000+seed*10000+g,true);
 const int N=1500;
 vector<double> ref(N);
 for(int m=0;m<3;m++){
 Player q=p;
 if(m==0){q.guarded=false;q.patterns=Memory(8192);}
 if(m==2){q=Player{};q.id=3;q.arm=1;for(int g=1;g<=1000;g++)q.game(g,61000000+seed*10000+g,true);}
 double S=0,A=0,B=0;
 for(int i=0;i<N;i++){
 double l=q.game(1000,71000000+seed*10000+i,false);if(!m)ref[i]=l;
 double d=l-ref[i];A+=d;B+=d*d;S+=l;
 }
 #pragma omp critical
 cout<<seed<<","<<m<<","<<S/N<<","<<A/N<<","<<1.96*sqrt(max(0.,B-A*A/N)/(N*(N-1.)))<<endl;
 }
 }
}
