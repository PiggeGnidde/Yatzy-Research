#include<bits/stdc++.h>
using namespace std;
struct Obs{unsigned x;float loss[7],time[7];};
struct Program{array<int,7> bit;int leaf[8];double cost,loss,sec;};
int main(int argc,char**argv){
 vector<Obs> data;Obs o;
 while(fread(&o,sizeof o,1,stdin))data.push_back(o);
 mt19937 rng(8166);auto p=rng;
 vector<Obs> co;
 sort(data.begin(),data.end(),[](auto&a,auto&b){return a.x<b.x;});
 for(auto &x:data)if(co.empty()||x.x!=co.back().x)co.push_back(x);else for(int a=0;a<7;a++)co.back().loss[a]+=x.loss[a],co.back().time[a]+=x.time[a];
 cerr<<co.size()<<endl;
 auto fit=[&](Program &t,double lambda){
 double l[8][7]={},s[8][7]={};
 for(auto &x:co){
 int i=0;for(int a=0;a<3;a++)i=2*i+1+(x.x>>t.bit[i]&1);i-=7;
 for(int k=0;k<7;k++)l[i][k]+=x.loss[k],s[i][k]+=x.time[k];}
 t.loss=t.sec=0;
 for(int i=0;i<8;i++){int b=0;for(int k=1;k<7;k++)if(l[i][k]+lambda*s[i][k]<l[i][b]+lambda*s[i][b])b=k;
 t.leaf[i]=b;t.loss+=l[i][b];t.sec+=s[i][b];}
 t.loss/=18500;t.sec/=18500;t.cost=t.loss+lambda*t.sec;
 };
 for(double lambda:{0.,.0004,.003,.02,.08}){
 vector<Program> pop(32);for(auto&t:pop)for(int &b:t.bit)b=rng()%27;
 pop[0].bit={21,22,22,23,23,23,23};
 for(int g=0;g<16;g++){
 while(pop.size()<72){auto t=pop[rng()%12];auto v=pop[rng()%12];
 for(int &b:t.bit)if(rng()%5==0)b=v.bit[&b-t.bit.data()];
 t.bit[rng()%7]=rng()%27;pop.push_back(t);}
 #pragma omp parallel for
 for(int i=0;i<72;i++)fit(pop[i],lambda);
 sort(pop.begin(),pop.end(),[](auto&a,auto&b){return a.cost<b.cost;});
 pop.resize(12);}
 auto t=pop[0];cerr<<lambda<<" "<<t.loss<<" "<<t.sec<<endl;
 for(int a:t.bit)cout<<a<<" ";for(int a:t.leaf)cout<<a<<" ";cout<<endl;}
}
