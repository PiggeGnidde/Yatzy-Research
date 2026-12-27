struct Rule{int a,h,c;};
vector<string> an,hn,cn;
struct Tests{
 int a[40],h[40],c[60],na=0,nh=0,nc=0;
 Tests(State&s,int j){
 auto y=s.A[j],w=s.A[s.B];
 auto emit=[](bool ok,const char* name,vector<string>&names,int &i,int *ar,int &n){if(i==int(names.size()))names.push_back(name);if(ok)ar[n++]=i;i++;};
 auto side=[&](Act t,vector<string>&names,int*ar,int &n){
 int i=0;
 auto f=[&](bool ok,const char* name){emit(ok,name,names,i,ar,n);};
 f(s.r&&t.c==5,"alla fem");f(s.r&&!t.c,"omslag av alla");
 f(s.r&&t.open,"ledig valör");f(s.r&&t.x&&!t.open,"tagen valör");
 f(s.r&&t.x&&t.c==1,"ensam tärning");f(s.r&&t.x&&t.c==2,"par");f(s.r&&t.x&&t.c>=3,"minst triss");
 f(s.r&&t.type==2,"liten stege");f(s.r&&t.type==3,"stor stege");f(s.r&&t.type==4,"två par");
 f(s.r&&t.type==5,"alla 5–6");f(s.r&&t.type==6,"alla 4–6");
 f(!s.r&&t.x,"sifferrad");f(!s.r&&t.x&&t.c<3,"sifferrad under par");f(!s.r&&t.x&&t.c>=3,"sifferrad minst par");
 const char*row[]={"ettor","tvåor","treor","fyror","femmor","sexor","parraden","tvåparsraden","tretal","fyrtal","liten stege (rad)","stor stege (rad)","kåk","chans","yatzy"};
 for(int k=0;k<15;k++)f(!s.r&&t.k==k,row[k]);
 f(!s.r&&!t.v,"nollrad");f(!s.r&&t.k>=6&&!t.v,"strykning nere");f(!s.r&&t.k>=6&&t.v,"poäng nere");f(1,"valfritt");
 };
 side(y,an,a,na);side(w,hn,h,nh);
 int i=0;auto f=[&](bool ok,const char* name){emit(ok,name,cn,i,c,nc);};
 f(1,"alltid");f(s.r==2,"första slaget");f(s.r==1,"andra slaget");f(s.n<=3,"högst tre rader");f(s.n>=9,"minst nio rader");
 f(s.u==1,"en sifferrad kvar");f(!s.u,"inga sifferrader kvar");f(s.L<0,"minus på bonuspar");f(s.L>=5,"bonuspar minst +5");
 f(s.b>=63||s.b+5*s.S<63,"bonus avgjord");
 f(s.L+y.v-3*y.x>=0&&y.x,"alternativets valör når par totalt");
 f(y.q>=w.q-2,"alternativet högst två efter i jämförelsetal");
 f(y.c>=4,"alternativet minst fyra tärningar");f(y.v>=20,"alternativet minst 20 i summa");f(y.v>=24,"alternativet minst 24 i summa");
 f(y.x>=5,"alternativets valör minst fem");f(y.x>=4,"alternativets valör minst fyra");
 f(w.x&&w.x<=2,"förstavalets valör ett eller två");
 f(w.v==0,"förstavalets summa noll");
 f(s.d.p[14]>0,"fem lika");f(s.d.p[12]>0,"kåk på handen");f(s.d.p[9]>0,"minst fyra lika");
 const char *names[]={"par","två par","tretal","fyrtal","liten stege","stor stege","kåk","chans","yatzy"};
 for(int l=6;l<15;l++)for(int k=0;k<=1;k++)f(s.o(l)==k,i==int(cn.size())?(string(names[l-6])+(k?" ledig":" tagen")).c_str():"");
 }
};
using M=unsigned long long;
struct Match{
 M a=0,h=0,c=0;
 Match()=default;
 Match(State&s,int j){
 Tests t(s,j);
 for(int i=0;i<t.na;i++)a|=1ULL<<t.a[i];
 for(int i=0;i<t.nh;i++)h|=1ULL<<t.h[i];
 for(int i=0;i<t.nc;i++)c|=1ULL<<t.c[i];
 }
 bool fits(Rule x){return ((a>>x.a)&(h>>x.h)&(c>>x.c)&1);}
};
