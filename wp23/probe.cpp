#include "red/game.h"
using namespace std;
#define DECL(name) int name(int,int,int,int,const int*,int,double);
DECL(red1) DECL(blue1) DECL(red2) DECL(blue2)
int main(){
 int d[][5]={{1,2,3,4,6},{1,1,2,3,4},{1,1,1,5,6}};
 cout<<"strategy,turn,hand,left,action,count,out_of\n";
 for(auto [name,bot]:vector<pair<string,decltype(&red1)>>{{"red1",red1},{"blue1",blue1},{"red2",red2},{"blue2",blue2}}){
 for(int i=0;i<3;i++){
 map<int,int> c;
 for(int k=0;k<10000;k++)c[bot(i==2?2:1,i==2?4:3,102,100,d[i],i==2?2:0,(k+.5)/10000)]++;
 for(auto [a,n]:c){cout<<name<<","<<(i==2?2:1)<<",";for(int x:d[i])cout<<x;cout<<","<<(i==2?2:0)<<","<<a<<","<<n<<",10000\n";}
 }}
}
