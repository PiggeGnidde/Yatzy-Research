from pathlib import Path
s=Path('eval.cpp').read_text().split('int bench_main(int argc')[0]
s=s.replace('loss+=b-q;', '''loss+=b-q;if(b-q>0.00005){
 int best=-1;for(int z=0;z<nn;z++)if(t[ix[z]]+y[z]==b)best=ix[z];
 printf("%d %d %d %d %d %d %d %d %d %g\\n",seed,i+1,m,r,j,k,h,best,raw,b-q);}''')
Path('audit.cpp').write_text(s+'''
int main(int argc,char**argv){
 start(argv[1]);load(string(argv[1])+"/prev",weights,3072);
 #pragma omp parallel for schedule(dynamic,32)
 for(int i=0;i<20000;i++)game(170000+i,7);
}''')
