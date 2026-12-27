from pathlib import Path
s=Path('eval.cpp').read_text().split('int main(int argc')[0]
s=s.replace('double game(int seed,int mode){','double game(int seed,int mode,double *parts){').replace('loss+=b-q;', 'loss+=b-q;parts[(i>=11?3:0)+2-k]+=b-q;')
s+='''
int main(int argc,char**argv){
 start(argv[1]);int n=50000;
 vector<array<double,9>> d(n);
 #pragma omp parallel for schedule(dynamic,32)
 for(int i=0;i<n;i++){
 double discard[6]={};
 d[i][6]=game(39711100+i,7,d[i].data());
 d[i][7]=game(39711100+i,1,discard);
 d[i][8]=d[i][7]-d[i][6];
 }
 for(int j=0;j<9;j++){double x=0,y=0;for(auto &u:d){x+=u[j];y+=u[j]*u[j];}
 cout<<n<<" "<<j<<" "<<x/n<<" "<<sqrt((y-x*x/n)/(n-1)/n)<<endl;}
}
'''
Path('holdout.cpp').write_text(s)
