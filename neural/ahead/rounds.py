from pathlib import Path
s=Path('qexact.cpp').read_text().replace('prepare();','prepare();readV();')
s=s.replace('cerr<<h<<" "<<flush;', '''double rest=0;
 for(int m=0;m<32768;m++)if(__builtin_popcount(m)==h-1)for(int r=0;r<=63;r++)rest+=P[m][r]*V[m][r];
 cout<<16-h<<" "<<setprecision(12)<<ev+rest<<" "<<ev+rest+400*drop<<endl;''')
Path('rounds.cpp').write_text(s)
