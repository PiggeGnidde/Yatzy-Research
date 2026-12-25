#include "policy.h"
#include "Vchip.h"
int main(int argc,char**argv){
 setup();string file=argv[1];load(file.substr(0,file.find("x")));budget=atoi(argv[2]);Vchip chip;mt19937 rng(768);
 auto tick=[&](){chip.clk=0;chip.eval();chip.clk=1;chip.eval();};
 for(int g=0;g<30000;g++){
 int k=g%3,m=g<756?32767:1+rng()%32767,upper=g<756?0:rng()%106,j=210+(g<756?g/3:rng()%252);
 vector<int> hand;for(int i=0;i<6;i++)for(int l=0;l<a[j][i];l++)hand.push_back(i);shuffle(hand.begin(),hand.end(),rng);
 chip.m=m;chip.upper=upper;chip.rolls=k;chip.dice=0;
 for(int i=0;i<5;i++)chip.dice|=(hand[i]+1)<<(3*i);
 chip.start=1;tick();chip.start=0;
 int n=0;while(!chip.done&&n<10001)tick(),n++;
 int c=chip.choice;assert(n<=budget*6+4&&chip.done&&c!=31&&c<=46&&(k||c>=32));
 int result=210+c-32;
 if(c<32){result=j;for(int i=0;i<5;i++)if(!(c>>i&1))result=dn[result][hand[i]];}
 int ref=play(m,max(0,63-upper),j,k);
 if(ref!=result||n!=used*6+4){cerr<<g<<" got "<<result<<" ref "<<ref<<endl;return 1;}
 }
 cout<<"PASS 30000 "<<argv[1]<<" cycles "<<argv[2]<<endl;
}
