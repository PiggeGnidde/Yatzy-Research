s=open('dp.cpp').read().replace('double ev=0','double decisions=0,second=0,slow=0,changes=0,clocksum=0,secondsum=0,over=0,over5=0;long longest=0;double ev=0').replace('ev,drop,cnt)','ev,drop,cnt,decisions,second,slow,changes,clocksum,secondsum,over,over5) reduction(max:longest)').replace('if(u<420)mass', '''decisions+=mass[j];clocksum+=mass[j]*p.cycles;
 if(k==1){second+=mass[j];secondsum+=mass[j]*p.cycles;slow+=mass[j]*p.slow;changes+=mass[j]*(u!=p.basechoice);over+=mass[j]*(p.cycles>100000000);over5+=mass[j]*(p.cycles>500000000);longest=max(longest,p.cycles);}
 if(u<420)mass''').replace('<<total<<endl','<<total<<" "<<decisions<<" "<<second<<" "<<slow<<" "<<changes<<" "<<over<<" "<<over5<<" "<<clocksum/1e8<<" "<<secondsum/second/1e8<<" "<<longest<<endl')
open('run.cpp','w').write(s)
