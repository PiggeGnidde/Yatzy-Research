s=open('../low/full.cpp').read()
s=s[s.index(' double d[462]'):s.index(' auto nxt=')].replace(' double *dest=F[m][b];','').replace('v>d[i+210]','v>d[i+210]+1e-11')
open('policy.h','w').write('''struct Edge{double w;int j,p,next,inc;};
vector<Edge> G[1<<21];
void policy(int m,int b){
 int target[]={5,10,15,20,25,30,12,22,18,24,15,20,28,30,50};
 auto &out=G[m*64+b];double sum=0,ev=0;
'''+s+'''
 int B=j<6?min(63,b+p):b;
 int next=(m^(1<<j))*64+B;
 out.push_back({w,j,p,next,p+50*(b<63&&B==63)});
 sum+=w;ev+=w*(p+V[next/64][B]);
 }}
 assert(abs(sum-1)<1e-8&&abs(ev-V[m][b])<1e-7);
}
''')
