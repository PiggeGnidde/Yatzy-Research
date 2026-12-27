#define TRAIN
#include "game.cpp"
#include "Vend4.h"
int main(int argc,char**argv){
 init();ifstream f(argv[1],ios::binary);if(!f.read((char*)V,sizeof V))return 2;
 Vend4 v;auto tick=[&]{v.clk=0;v.eval();v.clk=1;v.eval();};
 v.rst=1;tick();v.rst=0;
 int n=0,skip=0;
 auto check=[&](int m,int j,int u,bool en,int left){
 int raw=0;for(int i=0;i<6;i++)for(int k=0;k<a[j][i];k++)raw=raw*8+i+1;
 v.m=m;v.dice=raw;v.upper=u;v.enable=en;v.rolls=left;v.start=1;tick();v.start=0;
 for(int k=0;k<33;k++)tick();
 bool active=en&&!left&&__builtin_popcount(m)<=4&&(u>=63||u+5*w[m&63]<63);
 if(active!=v.use_result){cerr<<"enable "<<m<<" "<<u<<endl;exit(1);}
 if(!active){skip++;return;}
 auto val=[&](int i){return score[i][j]+V[m^(1<<i)][max(0,63-u-(i<6?score[i][j]:0))];};
 int q=v.pick-32;
 if(q<0||q>=15||!(m>>q&1))exit(3);
 for(int i=0;i<15;i++)if((m>>i&1)&&val(i)>val(q)+1e-9){cerr<<"wrong "<<m<<" "<<j<<" "<<i<<" "<<q<<" "<<u<<endl;exit(1);}
 n++;
 };
 for(int m=1;m<32768;m++){
 int w5=w[m&63]*5;
 check(m,245,63,false,0);check(m,340,63,true,1);check(m,215,63,true,2);
 check(m,279,max(0,63-w5),true,0);
 if(__builtin_popcount(m)<=4)for(int j=210;j<462;j++){
 check(m,j,63,true,0);if(w5<63)check(m,j,62-w5,true,0);
 }}
 cout<<"PASS active "<<n<<" bypass "<<skip<<endl;
}
