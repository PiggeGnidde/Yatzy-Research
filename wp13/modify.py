p='dp.cpp'
s=open(p).read().replace('for(int t:{45,60,90,150,250,500,1000,2500,5000}){','''int opening[5]={};
 for(int t:{0,45,48,55,60,70,80,90,100,120,150,200,250,350,500,750,1000,1500,2500,5000}){''').replace('frozenRule.fill(dyn[t]);g->run(frozenRule);','''frozenRule.fill(t?dyn[t]:rate[1]);g->run(frozenRule);
 for(int a=0;a<names.size();a++){
 auto &k=g->K[a];
 double hit[B+1]={};
 for(int h=1;h<H;h++)for(int l=1;l<=45;l++)if(k.p[h][l])
 for(int b=l;b<=B;b++)hit[b]+=k.p[h][l]*g->v[b-l][h];
 for(int b=1;b<=B;b++)for(int l=1;l<=min(b,45);l++)hit[b]+=k.p[0][l]*hit[b-l];''').replace('if(g->v[b][0]>best[i])best[i]=g->v[b][0],chosen[i]=t;}','if(hit[b]>best[i])best[i]=hit[b],chosen[i]=t,opening[i]=a;}}')
s=s.replace('locked,freezeAt','locked,last45,freezeAt,opening').replace('double z[5][6]','double z[5][7]').replace('frozen->fill(dyn[chosen[i]]);','Rule r=chosen[i]?dyn[chosen[i]]:rate[1];r[0]=opening[i];frozen->fill(r);').replace('z[i][5]=x.v[budgets[i]][0];','''z[i][5]=x.v[budgets[i]][0];
 for(int j=1;j<=45;j++)(*frozen)[j]=dyn[j];
 x.run(*frozen,false,-1,budgets[i]);z[i][6]=x.v[budgets[i]][0];''').replace('<<chosen[i]<<endl;', '<<chosen[i]<<","<<names[opening[i]]<<endl;')
s=s.replace(' #pragma omp critical',''' if(t==10){
 ofstream pro("probability.csv");pro<<"rule,threshold,100,250,500,1000,5000\\n";
 for(int y:{1,300,320,340})for(auto pi:{&base,&raw,&rate,&dyn}){
 x.run(*pi,false,y);pro<<(pi==&base?"mean":pi==&raw?"300":pi==&rate?"rate":"dynamic")<<","<<y;
 for(int b:budgets)pro<<","<<x.v[b][0];pro<<endl;}
 }
 #pragma omp critical''')
open(p,'w').write(s)
