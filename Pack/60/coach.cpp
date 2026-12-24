#include "policy.h"
#include "rules.h"
struct Node{int f,t,l,r;float v;};
Node trees[2][110][96];vector<Rule> rules;
int play(State&s,int level){
 if(level==-1||s.len==1)return 0;
 int j0=s.B;
 if(level==0)return j0;
 if(level<100){
 Match p[3];for(int j=0;j<s.len;j++)if(j!=j0)p[j]=Match(s,j);
 for(int l=0;l<min(level,(int)rules.size());l++)for(int j=0;j<s.len;j++)if(p[j].fits(rules[l]))return j;
 return j0;
 }
 float best=1e6;
 for(int j=0;j<s.len;j++){
 auto x=features(s,j);float v=0;
 for(int l=0;l<level-100;l++){
 auto tr=trees[!!s.r][l];int a=0;
 while(tr[a].f>=0){auto &p=tr[a];a=x[p.f]<=p.t?p.l:p.r;}
 v+=tr[a].v;}
 if(v<best)best=v,j0=j;}
 return j0;
}
int main(int argc,char**argv){
 init();State dummy(0,32767,0,1);Match test(dummy,0);
 ifstream in("rules");Rule r;while(in>>r.a>>r.h>>r.c)rules.push_back(r);
 for(int k=0;k<2;k++){ifstream model("forest"+to_string(k));for(int l=0;l<110;l++){
 int n;model>>n;assert(model&&n<=96);for(int i=0;i<n;i++){auto &a=trees[k][l][i];model>>a.f>>a.t>>a.l>>a.r>>a.v;}}}
 if(argc!=6){cerr<<"./coach LEVEL DICE ROLLS_LEFT OPEN_ROWS UPPER_POINTS\n";return 1;}
 int level=stoi(argv[1]),i=0,rn=stoi(argv[3]),m=0,b=stoi(argv[5]);string dice=argv[2],rows=argv[4];
 if(level< -1||level>100+int(size(trees[0]))||dice.size()!=5||rn<0||rn>2||rows.size()!=15||b<0||b>105)return 1;
 for(char c:dice){if(c<'1'||c>'6')return 1;i=6*i+c-'1';}
 for(int a=0;a<15;a++){if(rows[a]=='1')m|=1<<a;else if(rows[a]!='0')return 1;}
 if(!m)return 1;
 State s(i,m,b,rn);int chosen=play(s,level);
 string row[]={"Ettor","Tvåor","Treor","Fyror","Femmor","Sexor","Ett par","Två par","Tretal","Fyrtal","Liten stege","Stor stege","Kåk","Chans","Yatzy"};
 for(int j=0;j<s.len;j++){int k=s.A[j].k;string label;
 if(!rn)label=row[k]+" ("+to_string(D[i].p[k])+" p)";
 else{for(int x=1;x<=6;x++)if(k>>x&1)label+=string((k&128)?!!D[i].c[x]:D[i].c[x],char('0'+x));
 label=label.empty()?"Slå om alla":"Spara "+label;}
 cout<<(j==chosen?"* ":"  ")<<label<<"   A="<<s.A[j].q<<(j==s.B?"   B":"")<<endl;}
}
