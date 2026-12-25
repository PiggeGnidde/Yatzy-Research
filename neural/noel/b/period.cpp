#include "policy.h"
int main(){
 setup();load("4200839");ifstream f("train.dat",ios::binary);unsigned short d[6];int n=0,fixed=0,pairs=0,other=0;
 while(f.read((char*)d,sizeof(d))){
 auto [m,r,j,k,u,row]=d;if(!k)continue;n++;
 budget=16;play(m,r,j,k);if(used<16){fixed++;continue;}
 int b[4];for(int i=0;i<4;i++){budget=13+i;b[i]=play(m,r,j,k);}
 if(b[0]==b[2]&&b[1]==b[3]&&b[0]!=b[1])pairs++;else other++;
 }
 cout<<n<<" "<<fixed<<" "<<pairs<<" "<<other<<endl;
}
