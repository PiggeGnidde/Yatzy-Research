#include "packed.h"
// No lookahead or Bellman table. Inputs are a binary weight file, five dice,
// roll number (1..3), upper-section subtotal, and a 15-character open-row mask.
int main(int argc,char**argv){
 if(argc!=6){cerr<<"Usage: ./predict models/r28.bin 65331 1 0 111111111111111\n";return 1;}
 string d=argv[2],mask=argv[5];int turn=atoi(argv[3]),upper=atoi(argv[4]);
 if(d.size()!=5||d.find_first_not_of("123456")!=string::npos||turn<1||turn>3||upper<0||upper>105||mask.size()!=15||mask.find_first_not_of("01")!=string::npos||mask.find('1')==string::npos)return 1;
 beginGame();Packed pack;pack.loadFile(argv[1]);
 D count={};for(auto ch:d)count[ch-'1']++;
 int m=0;for(int f=0;f<15;f++)m|=(mask[f]-'0')<<f;
 int j=idx.at(count),ix[48];float y[48];int n=actions(m,j,3-turn,ix,y);
 pack.reset(m,max(0,63-upper));
 vector<pair<float,int>> order;
 for(int i=0;i<n;i++)order.emplace_back(-(pack.value(ix[i])+y[i]),ix[i]);
 sort(order.begin(),order.end());
 for(auto [nv,id]:order){
 if(id<420){cout<<"Spara ";if(id%210==0)cout<<"inga";for(int f=0;f<6;f++)cout<<string(a[id%210][f],'1'+f);}
 else{int i=id<456?(id-420)/6:id-450;cout<<"Rad "<<i+1<<" ("<<score[i][j]<<" p)";}
 cout<<"\t"<<-nv<<"\n";
 }
}
