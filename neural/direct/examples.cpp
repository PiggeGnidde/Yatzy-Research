#define main internal_main
#include "direct.cpp"
#undef main
int main(int argc,char**argv){
 setup();auto f=fopen(argv[1],"rb");if(!f||fread(&W,1,sizeof W,f)!=sizeof W)abort();
 Net net;net.forward(32767,63);int j=idx.at({1,0,2,0,1,1});
 for(int k=2;k>=0;k--){
 float y[48];int ix[48];int n=actions(32767,j,k,ix,y);
 vector<pair<float,int>> order;
 for(int i=0;i<n;i++)order.emplace_back(-net.v[ix[i]]-y[i],ix[i]);
 sort(order.begin(),order.end());
 for(int p=0;p<3;p++){auto [v,t]=order[p];cout<<k<<" "<<t<<" ";
 if(t>=420)cout<<"row "<<(t<456?(t-420)/6:t-450)+1;
 else for(int i=0;i<6;i++)cout<<string(a[t%210][i],49+i);
 cout<<" "<<-v<<endl;}
 }}
