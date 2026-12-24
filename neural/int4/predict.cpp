#ifndef HEADER
#define HEADER "net2.h"
#endif
#include HEADER
// No lookahead or Bellman table. Inputs are a binary weight file, five dice,
// roll number (1..3), upper-section subtotal, and a 15-character open-row mask.
int main(int argc,char**argv){
 if(argc!=6){cerr<<"Usage: ./predict frozen.bin 65331 1 0 111111111111111\n";return 1;}
 string d=argv[2],mask=argv[5];int turn=atoi(argv[3]),upper=atoi(argv[4]);
 if(d.size()!=5||d.find_first_not_of("123456")!=string::npos||turn<1||turn>3||upper<0||upper>105||mask.size()!=15||mask.find_first_not_of("01")!=string::npos||mask.find('1')==string::npos)return 1;
 beginGame();ifstream in(argv[1],ios::binary|ios::ate);if(!in||in.tellg()!=N/2){cerr<<"Wrong model size\n";return 1;}
 in.seekg(0);float wts[N];for(int i=0;i<N;i+=2){
 int u=in.get();for(int z=0;z<2;z++){
 int h=z?u%16:u/16;
 #ifdef POW2
 float levels[]={0,1,2,4,8,16,32,64};
 #else
 float levels[]={0,1,2.5,5,9,15,25,43};
 #endif
 wts[i+z]=(h>=8?-1:1)*levels[h%8]/16;
 }}memcpy(&W,wts,sizeof W);
 D count={};for(auto ch:d)count[ch-'1']++;
 int m=0;for(int f=0;f<15;f++)m|=(mask[f]-'0')<<f;
 int j=idx.at(count),ix[48];float y[48];int n=actions(m,j,3-turn,ix,y);
 Ctx c;c.initC(m,max(0,63-upper));Cell cell;
 vector<pair<float,int>> order;
 for(int i=0;i<n;i++)order.emplace_back(-(cell.eval(c,ix[i])+y[i]),ix[i]);
 sort(order.begin(),order.end());
 for(auto [nv,id]:order){
 if(id<420){cout<<"Spara ";if(id%210==0)cout<<"inga";for(int f=0;f<6;f++)cout<<string(a[id%210][f],'1'+f);}
 else{int i=id<456?(id-420)/6:id-450;cout<<"Rad "<<i+1<<" ("<<score[i][j]<<" p)";}
 cout<<"\t"<<-nv<<"\n";
 }
}
