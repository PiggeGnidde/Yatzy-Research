int decide(Program &p,int n,int*ix,float*y,int &best,int&again){
 int chosen=-1;again=0;
 for(mode=1;mode>=0;mode--){
 int high=-1000000;best=-1000000;
 for(int i=0;i<n;i++){
 int v=p.value(ix[i])+int(y[i])*1024;
 if(v>best){high=best;best=v;chosen=i;}else high=max(high,v);}
 if(mode==0||best-high>32)break;
 again++;
 }
 return chosen;
}
