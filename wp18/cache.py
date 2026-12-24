s=open('calc.cpp').read()
s=s[:s.index(' #pragma omp parallel for schedule(static)')]+'''
 vector<array<double,15>> vals(orders.size());
 for(int n=atoi(argv[1]);n<=atoi(argv[2]);n++){
 #pragma omp parallel
 {
 if(!work)work=new Val[32768];
 string prev;
 #pragma omp for schedule(static)
 for(int t=0;t<orders.size();t++){
 auto s=orders[t];
 int tail=0;bool reuse=prev.size()>0;
 for(int k=n+1;k<=15;k++){
 int pos=15+n-k;
 tail|=1<<(s[pos]-'a');
 reuse=reuse&&s[pos]==prev[pos];
 if(!reuse)for(int m:masks[k])if((m&tail)==tail)solve(m,m^tail,work,k==n+1?full:work);
 }
 vals[t][n]=work[32767].v[0];prev=s;
 }
 }
 }
 cout<<setprecision(12);
 for(int t=0;t<orders.size();t++){
 cout<<orders[t];for(int n=atoi(argv[1]);n<=atoi(argv[2]);n++)cout<<" "<<vals[t][n];cout<<endl;}
 cout<<"end"<<endl;
}
}
'''
open('fast.cpp','w').write(s)
