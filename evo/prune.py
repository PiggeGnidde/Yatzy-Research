s=open('evolve.cpp').read()
s=s[:s.index(' if(seed<4)')]+'''
 ifstream in("a2/"+to_string(seed%4)+"-100.w");int f;float v;string line;while(in>>f>>v){put(f,v);getline(in,line);}
 for(int K=100;K>=5;K--){
 int sz=2;for(int j:valid)if(w[j])sz++;
 while(sz>K){
 double minval=1e100;int j0=0;
 for(int j:valid)if(w[j]){
 double d=eval({j,-1,-w[j],0},0,N);
 if(d<minval)minval=d,j0=j;
 }
 put(j0,-w[j0]);sz--;
 }
 int rounds=K==100?1200:(K<30?270:K<55?110:50);
''' +s[s.index(' for(int gen=0;'):]
s=s.replace('string file=to_string(seed)','string file="a3/"+to_string(seed)').replace('mt19937(562)','mt19937(783)').replace('seed+870','seed+912')
open('prune.cpp','w').write(s)
