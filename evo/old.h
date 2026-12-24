// Fixed order: F = score available rows. H = compare keep candidates.
const char *name[]={"ones","twos","threes","fours","fives","sixes","pair","two pairs","trips","quads","small straight","large straight","house","chance","yatzy"};
vector<string> names;
template<class Func> inline void features(int i,int m,int b,int r,Func emit,bool describe=false){
 const Dice &d=D[i];int u=m&63,bal=b+3*usum[u]-63,n=pc(m),nu=pc(u);
 int f=0;
 auto add=[&](int a,int v,auto title){if(describe)names.push_back(title());if(v)emit(f,a,v);f++;};
 #define A(val,txt) add(a,(val),[&](){return string(txt);})
 if(!r){
 int a=0;
 for(int j=6;j<15;j++){a=j;A(1,name[j]);}
 for(int j=6;j<15;j++){a=j;A(d.p[j]==0,string("scratch ")+name[j]);}
 for(int j=6;j<15;j++){a=j;A(n<=5,string("last 5 ")+name[j]);}
 for(int j=6;j<15;j++){a=j;A(n<=3,string("last 3 ")+name[j]);}
 for(int j=6;j<15;j++){a=j;A(n>=10,string("first 6 ")+name[j]);}
 int start=f;
 for(a=0;a<6;a++){
 f=start;int x=a+1,c=d.c[x],p=x*c,z=p-3*x;bool live=b<63&&b+5*usum[u]>=63;
 A(1,"upper");A(x,"face");A(z,"delta");A(c,"count");A(c>=3,"3+");A(c>=4,"4+");A(c<3,"<3");
 A(max(z,0),"positive delta");A(min(z,0),"negative delta");
 A(live&&bal+z<0&&z<0,"shortfall worsened");A(live?min(0,z+max(0,bal)):0,"uncovered negative delta");
 A(live&&bal+z>=0,"at par after");A(live&&bal+z>=0&&bal<0,"back to par");
 A(live&&nu==1&&b+p<63,"last upper misses");A(live&&nu==1&&b+p>=63,"last upper bonus");
 A(live&&b+p>=63,"secure bonus");A(live&&bal>=4,"surplus 4+");
 A(live&&bal<0?z:0,"behind delta");A(live&&nu<=3?z:0,"last 3 upper delta");
 A(live&&nu<=2&&bal+z<0,"last 2 short");A(live&&nu<=2&&bal+z>=0,"last 2 safe");
 A(live&&bal+z>=2,"2 ahead");A(live&&bal+z>=4,"4 ahead");
 A(!live,"bonus settled");A(!live?x:0,"settled face");A(x==1,"ones");A(x==2,"twos");
 A(n>=10,"early upper");A(n<=5,"late upper"); A(nu==1,"last upper");
 if(a==0)describe=false;
 }
 return;
 }
 int a=0;
 auto op=[&](int j){return (m>>j)&1;};
 A(1,"reroll");A(r==1,"reroll on second");A(n<=4,"reroll late");
 bool meta=describe;int start=f,end=f;
 for(int x=6;x>=1;x--)if(d.c[x]||describe){
 a++;f=start;int c=d.c[x],o=op(x-1);
 A(c,"count");A(x,"face");A(c*x,"sum");A(c>=2,"pair+");A(c>=3,"trips+");A(c>=4,"quads+");
 A(o,"upper open");A(o*c,"open count");A(o*x,"open face");A(o*c*x,"open sum");
 A(o&&c>=2,"open pair+");A(o&&c>=3,"open trips+");A(o&&c>=4,"open quads+");
 A(o&&nu<=2,"last two upper");A(o&&nu==1,"last upper");
 A(o&&bal<0,"behind");A(o&&bal>=4,"ahead");A(o&&bal>=x,"spare one");
 A(o&&b>=63,"bonus secured");A(o&&c*x+b>=63&&b<63,"bonus met");
 A(o&&bal+c*x-3*x>=0,"meets par");A(o&&bal+c*x-3*x>=0&&nu<=2,"late meets par");
 A(o&&nu==1&&b+c*x<63,"last short");A(o&&nu==1&&b+c*x>=63,"last enough");
 A(o&&n<=5,"late upper");A(o&&r==1,"second upper");
 A(o&&r==1?x:0,"second open face"); A(o&&r==1?c:0,"second open count");
 A(c>=2&&x>=5,"high pair+");A(x==6,"six");A(x==5,"five");A(x<=2,"low");
 A(c>=3&&x>=5,"high trips+");A(c>=3&&x<=2,"low trips+");
 A(c>=2&&r==1,"pair+ second");A(c>=3&&r==1,"trips+ second");
 for(int j:{6,7,8,9,12,13,14}){
 A(op(j),string("open ")+name[j]);
 A(op(j)?x:0,string("face if open ")+name[j]);
 A(op(j)?c:0,string("count if open ")+name[j]);
 A(op(j)&&c>=2,string("pair+ if open ")+name[j]);
 A(op(j)&&c>=3,string("trips+ if open ")+name[j]);
 A(op(j)&&x>=5,string("high if open ")+name[j]);
 A(op(j)&&n<=3,string("late open ")+name[j]);
 }
 A(op(14)&&c>=4,"quads+ yatzy open");A(op(14)&&r==1?c:0,"second yatzy count");
 A(op(14)&&r==1&&c>=3,"second yatzy trips+");A(op(9)&&c>=4,"quads+ quads open");
 A(n==1&&o,"only upper"); A(n==1&&op(14)?c:0,"only yatzy count");
 end=f;describe=false;
 }
 // Index can be recovered for hands with no individual candidate only in synthetic metadata.
 f=end;describe=meta;
 for(int j:{11,10}){
 a+=op(j);int q=pc(d.mask&(j==11?124:62));string_view dummy;
 #define S(val,txt) A(op(j)?(val):0,string(name[j])+" "+txt)
 S(1,"base");S(q,"length");S(q>=3,"3+");S(q>=4,"4+");S(q==5,"made");
 S(r==1,"second");S(r==1?q:0,"second length");S(n<=5,"late");S(n==1,"only");
 S(op(10)&&op(11),"both open");S(nu==0,"upper done");
 }
 a+=!!d.lo;
 #define P(val,txt) A(d.lo?(val):0,"two groups " txt)
 P(1,"base");P(d.p[7],"sum");P(op(7),"two pairs open");P(op(12),"house open");P(op(12)&&op(7),"both open");
 P(op(7)?d.p[7]:0,"open sum");P(op(12)?d.p[7]:0,"house sum");P(r==1,"second");P(n<=4,"late");
 for(int l:{5,4}){a++;int q=0;for(int x=l;x<=6;x++)q+=d.c[x];
 #define B(val,txt) A(val,to_string(l)+"+ "+txt)
 B(1,"base");B(q,"count");B(r==1,"second");B(op(13),"chance open");B(n==1&&op(13),"only chance");
 B(op(7),"two pairs open");B(op(6),"pair open");B(op(8),"trips open");B(n<=4,"late");
 }
 a++;
 A(1,"stop");A(r==1,"stop second");
 for(int j=6;j<15;j++){
 A(op(j)&&d.p[j]>0,string("made ")+name[j]);A(op(j)*d.p[j],string("points ")+name[j]);}
 A(op(12)&&d.p[12]>=21,"house 21+");A(op(7)&&d.p[7]>=20,"two pairs 20+");
 A(op(13)&&d.p[13]>=24,"chance 24+");
}
