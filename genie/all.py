s=open('gap.cpp').read().replace(' int p=pts[j][h],u=', ''' for(int z=m;z;z&=z-1){
 j=__builtin_ctz(z);
 int p=pts[j][h],u=''').replace(' if(!nb[j][u])',' if(p+V[m^(1<<j)][u]<maxv-1e-8)continue;\n if(!nb[j][u])').replace(' for(auto &a:r)build',' }\n for(auto &a:r)build').replace('int opt=251','int opt=77')
open('all.cpp','w').write(s)
