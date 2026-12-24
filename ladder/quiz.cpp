#define HUMAN
#define main unusedsim
#include "sim.cpp"
#undef main
int main(){
 init();
 for(auto [k,r,hand]:vector<array<int,3>>{{5,2,55661},{10,2,55661},{10,1,12345},{15,2,33341},{15,1,66655},{15,0,13456}}){
 int i=0;for(int a=hand;a;a/=10)i=6*i+(a%10)-1;
 Policy p("B/4-"+to_string(k)+".w");
 cout<<k<<" "<<hand<<" "<<p.act(i,32767,0,r)<<endl;
 }}
