#include <bits/stdc++.h>
using namespace std;
constexpr int L=512, X=6;
struct Cell{
 int hit=1,n=2;
 void add(bool ok){hit+=ok;n++;}
};
struct Person{
 Cell tx[6][8],rx[8][6];
 static int act(Cell* c,int k,mt19937 &r,bool train){
   if(train && r()%10==0) return r()%k;
   int t=0,b=0;
   for(int a=0;a<k;a++){
     int d=c[a].hit*c[b].n-c[b].hit*c[a].n;
     if(d>0){t=1;b=a;}
     else if(!d && r()%++t==0)b=a;
   }
   return b;
 }
 void play(int x,int k,mt19937 &r,bool noise){
    int s=act(tx[x],k,r,true);
    int h=noise?r()%k:s;
    int a=act(rx[h],6,r,true);
    tx[x][s].add(a==x);rx[h][a].add(a==x);
 }
 void copy(int x,int s){tx[x][s].add(true);rx[s][x].add(true);}
};
struct Code{
 int message[6],label[8];
 Code(Person p,int k,mt19937 &r){
    for(int x=0;x<6;x++)message[x]=p.act(p.tx[x],k,r,false);
    for(int s=0;s<k;s++)label[s]=p.act(p.rx[s],6,r,false);
 }
 double test(const Code &dec)const{
    int n=0;
    for(int x=0;x<6;x++) n+=dec.label[message[x]]==x;
    return n/6.;
 }
 double mi()const{
    int n[8]={};
    for(int s:message)n[s]++;
    double h=0;
    for(int i:n)if(i)h-=i/6.*log2(i/6.);
    return h;
 }
};
vector<int> faces;
struct Stats{
 double a=0,b=0,perfect=0,h=0,foreign=0,ancestral=0;
 void add(const Code& own,const Code& other,const Code& founder){
   double q=own.test(own);
   a+=q;b+=q*q;perfect+=q==1;h+=own.mi();foreign+=own.test(other);ancestral+=own.test(founder);
 }
 void print(bool lineage=true){
   cout<<a/L<<","<<sqrt(max(0.,b-a*a/L)/L/(L-1))<<","<<perfect/L<<","<<h/L<<","<<foreign/L<<",";if(lineage)cout<<ancestral/L;cout<<"\n";
 }
};
int main(){
 ifstream f("../wp1/events",ios::binary);
 unsigned char e[3]; bool first=true;
 while(f.read((char*)e,3)){if(first)faces.push_back(e[0]-1);first=e[1]>0;}
 assert(faces.size()==450000);
 cout<<"arm,K,practice,demos,generation,accuracy,se,perfect,signal_bits,crossplay,ancestor\n";
 vector<Code> founders;
 for(int k:{1,2,4,6,8})for(int noise=0;noise<=(k==6);noise++){
   vector<Person> p(L);
   vector<mt19937> r;
   for(int j=0;j<L;j++)r.emplace_back(240000+j);
   for(int n=0;n<=2048;n++){
     if(n==0||n==32||n==128||n==512||n==2048){
       vector<Code> a;
       for(int j=0;j<L;j++){mt19937 z(630000+j+n*L);a.emplace_back(p[j],k,z);}
       Stats b;
       for(int j=0;j<L;j++)b.add(a[j],a[(j+1)%L],a[j]);
       cout<<(noise?"jam_train":"learn")<<","<<k<<","<<n<<",0,0,";b.print(false);
       if(n==2048&&k==6&&!noise)founders=a;
     }
     if(n<2048)for(int j=0;j<L;j++)p[j].play(faces[r[j]()%faces.size()],k,r[j],noise);
   }
 }
 for(string arm:{"isolated","isolated88","unpaired","teacher","foreign_teacher","no_practice"}){
   vector<Code> prev=founders;
   for(int g=1;g<=20;g++){
     int practice=arm=="no_practice"?0:arm=="isolated88"?88:64;
     int demos=(arm=="isolated"||arm=="isolated88")?0:24;
     vector<Code> a;
     for(int j=0;j<L;j++){
       mt19937 d(80000+g*L+j),r(100000+g*L+j),z(120000+g*L+j);
       Person child;
       for(int i=0;i<demos;i++){
         int x=faces[d()%faces.size()],y=faces[d()%faces.size()];
         int donor=arm=="foreign_teacher"?(j+1)%L:j;
         child.copy(x,prev[donor].message[arm=="unpaired"?y:x]);
       }
       for(int i=0;i<practice;i++)child.play(faces[r()%faces.size()],6,r,false);
       a.emplace_back(child,6,z);
     }
     Stats b;for(int j=0;j<L;j++)b.add(a[j],a[(j+1)%L],founders[j]);
     if(g==1||g==5||g==10||g==20){
       cout<<arm<<",6,"<<practice<<","<<demos<<","<<g<<",";b.print();
     }
     prev=move(a);
   }
 }
}
