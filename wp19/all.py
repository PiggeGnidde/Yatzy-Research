s=open('match.cpp').read().replace('for(int m=1;m<M;m++)ev','''for(int r=1;r<512;r++)if(bits(r)==5){
int idx=0;for(int j=0;j<9;j++)if(r>>j&1)rows[idx++]=6+j;
for(auto &u:moves)u.clear();
for(int m=1;m<M;m++)ev''').replace('mode<3','mode<1').replace('cout<<mode','cout<<r').replace('for(int d=-60;d<=60;d++)','for(int d=-20;d<=20;d+=20)').replace('for(int d=-H;d<=H;d++){','''int lo=20,hi=20;
int caps[]={12,22,18,24,15,20,28,30,50};
for(int j=0;j<5;j++){
 if(!(m>>j&1))lo+=caps[rows[j]-6];
 if(!(t>>j&1))hi+=caps[rows[j]-6];
}
if(b)swap(lo,hi);
for(int d=-min(H,lo);d<=min(H,hi);d++){''')
# current player lead can be as low as -20 minus opponent points, high +20 plus own
s=s.replace('if(b)swap(lo,hi);','swap(lo,hi);').replace('if(d>-H)assert','if(d>-min(H,lo))assert').replace('cout<<r<<','cout<<r<<')
open('all.cpp','w').write(s+'}\n')
