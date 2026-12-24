#define main block_search
#include "evolve.cpp"
#undef main
int main(int argc,char**argv){
 Program p;p.load(argv[1]);rng.seed(488);
 FILE* fp=fopen(argv[2],"rb");int n;
 while((n=fgetc(fp))!=EOF){
 groups.push_back(pred.size());Row r[48];if(fread(r,sizeof(Row),n,fp)!=n)abort();
 for(int i=0;i<n;i++){for(int j=0;j<I;j++)regis[j].push_back(r[i].x[j]);pred.push_back(r[i].base);teacher.push_back(r[i].t);}}
 groups.push_back(pred.size());fclose(fp);
 root=I;for(auto g:p.code)apply(g);
 int N=pred.size();vector<float> prev(N);Col alt[256];
 double best=loss();cerr<<"initial "<<best<<endl;
 for(int it=0;it<atoi(argv[4]);it++){
 auto mutant=p.code;int pos=R(mutant.size());Gene &g=mutant[pos];
 switch(R(6)){
 case 0:g.a=R(I+pos);break;case 1:g.b=R(I+pos);break;
 case 2:g.op=(g.op&240)+R(16);break;
 case 3:g.op=(g.op&15)+16*R(16);break;
 case 4:swap(g.a,g.b);break;
 default:g.op=(g.op&15)+16*clamp((g.op>>4)+2*R(2)-1,0,15);break;}
 if(!memcmp(&g,&p.code[pos],3))continue;
 prev=pred;bool dirty[256]={};
 for(int i=I+pos;i<root;i++){
 auto t=mutant[i-I],old=p.code[i-I];if(i>I+pos&&!dirty[t.a]&&!dirty[t.b])continue;
 dirty[i]=true;auto &a=dirty[t.a]?alt[t.a]:regis[t.a],&b=dirty[t.b]?alt[t.b]:regis[t.b],&c=alt[i];c.resize(N);
 for(int j=0;j<N;j++){c[j]=alu(t.op&15,a[j],b[j]);pred[j]+=(add(t.op>>4,c[j])-add(old.op>>4,regis[i][j]))/1024.f;}}
 double v=loss();if(v<best){
 best=v;p.code=mutant;for(int i=I;i<root;i++)if(dirty[i])regis[i].swap(alt[i]);
 cerr<<it<<" "<<pos<<" "<<best<<endl;}
 else prev.swap(pred);
 }
 p.save(argv[3]);}
