#include "common.h"
struct Entry{int m,r,code,j,v;float q;};
struct Item{array<unsigned char,96> x;float y;int ix;};
struct Pair{Item a,b;float w,d;};
vector<Pair> p;
Item item(Entry e){
 Item z={};int u=e.code&511,t=(e.code>>9)&3,m=e.m,r=e.r,j=u<420?u%210:e.j;
 int n=countd[j],k=0,l=0,f=0,g=0,s=score[13][j],hits=0,tot=0;
 for(int i=1;i<=6;i++){int y=a[j][i-1];if(y){if(y>=k)l=k,g=f,k=y,f=i;else if(y>=l)l=y,g=i;if(m>>(i-1)&1)hits+=y,tot+=i*y;}}
 int wr=u>=420,c=wr?idrow(u):0,rows=__builtin_popcount(m),mar=6*w[m&63]-2*r+1;
 auto bit=[&](int a,int b,int x){for(int i=0;i<b;i++)z.x[a+i]=x>>i&1;};
 bit(0,15,m);bit(15,6,r);for(int i=0;i<6;i++)bit(21+3*i,3,a[j][i]);
 bit(39,1,t==2);bit(40,4,c);bit(44,1,wr);bit(45,3,wr&&c<6?a[j][c]:0);
 int vals[]={n==0,n==1,n==2,n==3,n==4,k==1,k==2,k==3,k==4,k==n,l==1,l==2,f==1,f==2,f==3,f==4,f==5,f==6,g>=4,s>=12,s>=16,s>=20,hits==0,hits==1,hits>=3,tot>=9,f&&((m>>(f-1))&1),rows<=3,rows<=5,rows<=8,rows<=11,r==0,r>5*w[m&63],mar<0,mar<-4,mar>6,wr&&c<6,t==0,wr&&!score[c][j],n==k+l,k==2&&l==2,s>=4*n,n&&s>=5*n,!(m&63),r<7,r<=12,r<=18,r<=30};
 for(int i=0;i<48;i++)z.x[48+i]=vals[i];
 return z;
}
int main(){prepare();int lut[2560],deltas[21];ifstream f("f40.hex"),df("d40.txt");for(auto &u:lut)f>>hex>>u;for(auto &u:deltas)df>>u;assert(f&&df);Entry a[46];int n=0,id=0;
 while(fread(&a[n],sizeof(Entry),1,stdin)){
 if(!(a[n++].code&4096))continue;
 if(n>=2&&__builtin_popcount(a[0].m)>4&&!(a[0].code&1536)){
 for(int i=0;i<n;i++){
 auto b=item(a[i]);int u=a[i].code&511;
 val(a[i].m,a[i].r,a[i].j,u);
 for(int z=0;z<21;z++)a[i].v+=lastlayer[z]*deltas[z];
 for(int z=0;z<2560;z+=64){int j=1;while(j<32)j=2*j+b.x[lut[z+j]];a[i].v+=2*(signed char)lut[z+j];}
 }
 sort(a,a+n,[](Entry a,Entry b){return a.v>b.v;});
 for(int j=1;j<n;j++){
 int gap=a[0].v-a[j].v;if(gap>1152)break;
 float d=clamp(1024*(a[0].q-a[j].q)-gap,-1152.f,1152.f);
 float wt=1.f/(1+gap/350.f)/(j==1?1:2);
 p.push_back({item(a[0]),item(a[j]),wt,d});
 }}
 n=0;}
 cerr<<p.size()<<endl;
 for(int b=0;b<8;b++){
 unsigned char tree[64]={};
 vector<Item*> rows;rows.reserve(p.size()*2);
 for(auto &v:p){v.a.y=v.d*v.w;v.b.y=-v.a.y;v.a.ix=v.b.ix=1;rows.push_back(&v.a);rows.push_back(&v.b);}
 for(int d=0;d<5;d++){
 double sum[32][96]={},s[32]={};int ct[32][96]={},n[32]={};
 for(auto x:rows){int t=x->ix;s[t]+=x->y;n[t]++;for(int i=0;i<96;i++){ct[t][i]+=x->x[i];sum[t][i]+=x->x[i]*x->y;}}
 for(int t=1<<d;t<2<<d;t++){double best=-1;for(int i=0;i<96;i++){double a=sum[t][i],b=s[t]-a,gain=a*a/(ct[t][i]+30)+b*b/(n[t]-ct[t][i]+30);if(gain>best)best=gain,tree[t]=i;}}
 for(auto x:rows)x->ix=x->ix*2+x->x[tree[x->ix]];
 }
 double sum[64]={},w[64]={};
 for(auto &v:p)if(v.a.ix!=v.b.ix){sum[v.a.ix]+=v.a.y;sum[v.b.ix]+=v.b.y;w[v.a.ix]+=v.w;w[v.b.ix]+=v.w;}
 for(int j=32;j<64;j++)tree[j]=clamp(int(round(.49*sum[j]/(w[j]+15)/2)),-127,127);
 for(auto &v:p)v.d-=2*((signed char)tree[v.a.ix]-(signed char)tree[v.b.ix]);
 for(auto x:tree)printf("%02x\n",x);fflush(stdout);
 }return 0;}
