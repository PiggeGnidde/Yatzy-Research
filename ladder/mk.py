s=open('prune.cpp').read()
s=s[:s.index(' ifstream in("a2')] + '''
 put(265,7);put(7,-13);put(54,-20);
 auto binary=[&](int j){return multi[j]==0;};
 auto newweight=[&](int j){if(!binary(j))return rnd(2)?1:-1;return (rnd(2)?1:-1)*(1+rnd(j>=H?25:15));};
 for(int K:{5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100}){
 W fixed=w;
 if(K==10){
 put(353,16);put(364,14);put(419,21);put(260,1);put(378,1);
 }
 int rounds=K==5?0:K==10&&seed<4?0:460;
''' +s[s.index(' for(int gen=0;'):]
s=s.replace('vector<int> active;for(int j:valid)if(w[j])active.push_back(j);','vector<int> active;for(int j:valid)if(w[j]&&!fixed[j])active.push_back(j);int size=2;for(auto val:w)if(val)size++;')
s=s.replace('if(rnd(100)<(gen%4==0?80:42))','if(active.empty()||rnd(100)<(gen%4==0?80:42))').replace('active.size()+2<K','size<K').replace('weight(j)','newweight(j)')
a=s.index(' u=weight(a);');b=s.index(' Move q{',a)
s=s[:a]+''' if(!binary(a))u=-2*w[a];else{
 u=rnd(2)?newweight(a)-w[a]:(rnd(2)?1:-1)*(1+rnd(4));
 if(abs(w[a]+u)>30||w[a]+u==0)continue;
 }
 }
''' +s[b:]
s=s.replace('string file="a3/', 'string file="B/').replace(' ofstream out(file', ''' int nn=2;for(float v:w)nn+=v!=0;
 while(nn<K){
 double best=1e99;int pos=-1,wt=0;
 for(int ix=0;ix<180;ix++){int j=valid[rnd(valid.size())];if(w[j])continue;int z=newweight(j);double y=eval({j,-1,(float)z,0},0,N);if(y<best)best=y,pos=j,wt=z;}
 put(pos,wt);nn++;
 }
 ofstream out(file''')
s=s.replace('vector<int> valid;','vector<int> valid;int multi[512]={};').replace('datax[r*H+f][j][a]=v;', 'datax[r*H+f][j][a]=v;if(v!=1)multi[r*H+f]=1;')
s=s.replace('valid.push_back(j);','if(j!=259&&j!=55&&j!=46&&j!=47&&j!=53&&j!=56&&j!=68&&j!=51)valid.push_back(j);')
open('integer.cpp','w').write('#define HUMAN\n'+s)
