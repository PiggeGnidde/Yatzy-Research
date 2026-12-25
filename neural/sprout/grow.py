from pathlib import Path
s=Path('learn.cpp').read_text().replace('F=65','F=81').replace('struct Net{','''struct JointGate{int a,b,op;};
JointGate gates[16];int ng=0,storedCount=0;
float xx[768][80],grad[768][H];
int logic(int a,int b,int op){return (op>>((a<<1)|b))&1;}
void grow(mt19937 &rng,float cost){
 float best=-1; JointGate top{};
 for(int t=0;t<1200;t++){
 JointGate g{int(rng()%64),int(rng()%64),int(rng()%2?8:6)};
 if(g.a==g.b)continue;
 float z[H]={};int n=0;
 for(int i=0;i<768;i++)if(logic(xx[i][g.a],xx[i][g.b],g.op)){
 n++;for(int j=0;j<H;j++)z[j]+=grad[i][j];}
 if(n<6)continue;
 float v=0;for(float x:z)v+=x*x;
 v=v/(n+24)-cost*(g.op==8?2:4);
 if(v>best)best=v,top=g;
 }
 gates[ng++]=top;
}
struct Net{''').replace('x[64]=1;', '''x[64]=1;for(int u=0;u<16;u++){auto g=gates[u];x[65+u]=logic(x[g.a],x[g.b],g.op);}''').replace('for(int i=0;i<64;i++)if(x[i])','for(int i=0;i<65+ng;i++)if(i!=64&&x[i])').replace('for(int i=0;i<F;i++)if(x[i])','''if(ng<16&&storedCount<768){copy(x,x+64,xx[storedCount]);copy(dh,dh+H,grad[storedCount]);storedCount++;}
 for(int i=0;i<65+ng;i++)if(x[i])''').replace('out<<endl;','out<<endl;for(auto g:gates)out<<g.a<<" "<<g.b<<" "<<g.op<<endl;')
i=s.index(' for(int i=0;i<N;i++)ptr(W)');j=s.index(' for(int s=1;',i)
s=s[:i]+''' ifstream input(argv[6]);int e,h,k;input>>e>>h>>k;assert(h==H&&e==enc);
 for(int i=0;i<N;i++)if(i<65*H||i>=81*H){int a;input>>a;ptr(W)[i]=a/8.f;}
 int limit=atoi(argv[7]);
'''+s[j:]
s=s.replace('float ph=float(s)/steps;', '''float ph=float(s)/steps;
 if(s%900==0&&ng<limit){grow(rng,atof(argv[8]));storedCount=0;}''').replace('ptr(Q)[i]=(ph>.55||rng()%1000<ph*1600)?u:v;', 'ptr(Q)[i]=u;').replace('float lr=.005f','float lr=.00055f').replace('clamp(diff,-4.f,4.f)','clamp(diff,-1.8f,1.8f)').replace('float d=ptr(g)[i]/192+reg*clamp(v*16,-1.f,1.f);','float d=ptr(g)[i]/192+reg*clamp(v*16,-1.f,1.f);if(s<steps*0.68&&ptr(Q)[i]==0&&(i<65*H||i>=81*H))d=0;')
Path('grow.cpp').write_text(s)
