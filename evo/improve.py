s=open("old.cpp").read().replace("rng.seed(seed+100)","rng.seed(seed+870)").replace('put(7,-20);put(46,-2);put(266,2);','''if(seed<4){
 ifstream in("a1/"+to_string(seed%2?5:3)+"-"+to_string(seed<2?50:30)+".w");int f;float v;string line;while(in>>f>>v){put(f,v);getline(in,line);}
 }else {put(7,-20);put(55,4);put(265,1.5);}
 ''').replace('int rounds=K==100?1800:550;', '''if(seed<4&&K<=(seed<2?50:30))continue;
 if(K==100){if(!w[422]&&w[348]>12)put(422,10);
 if(!w[432])put(432,7);
 if(!w[438])put(438,12);
 }
 int rounds=K==100?3400:K>=30?1150:520;''')
s=s.replace('if(q.diff<0)','if(q.diff<0)').replace('shuffle(samples.begin(),samples.end(),mt19937(561))','shuffle(samples.begin(),samples.end(),mt19937(562))')
open('evolve.cpp','w').write(s)
