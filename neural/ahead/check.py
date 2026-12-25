from pathlib import Path
s=Path('tverify55.cpp').read_text().replace('both.h','quant.h').replace('setup();','W=atoi(argv[3]);prepare();').replace('vector<int> hand;', '''if(argc>4){k=1;m=1<<atoi(argv[4]);} 
 vector<int> hand;''').replace('for(int i=0;i<n;i++){int v=p.value(bits(m,max(0,63-upper),ix[i]))+int(y[i])*512;', '''L vs[465],stop[462];int row[462];
 plan(p,m,max(0,63-upper),1,5,vs,stop,row);
 for(int i=0;i<n;i++){int v=ix[i]>=420?quant(p.value(bits(m,max(0,63-upper),ix[i]))+int(y[i])*512):vs[ix[i]]/scale;''').replace('int t=0;while(!dut.done&&t<4100000)', 'long t=0;while(!dut.done&&t<9000000000L)').replace('cycles+=t;', 'cycles+=t;cout<<z<<" "<<k<<" "<<m<<" "<<chosen<<" "<<best<<" "<<t<<endl;')
Path('verify.cpp').write_text(s)
