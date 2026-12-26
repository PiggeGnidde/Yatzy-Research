float A1[52][96],A2[96][64],A3[64];
void loadnet(){ifstream f(getenv("WEIGHTS")?getenv("WEIGHTS"):"net.bin",ios::binary);for(auto p:{pair<void*,int>{A1,sizeof A1},{A2,sizeof A2},{A3,sizeof A3}})f.read((char*)p.first,p.second);assert(f);}
float predict(int m,int r,int u){
 int i=u<456?(u-420)/6:u-450,f=i<6?i+1:0,c=f?u%6:0,b=w[m&63],d=r-3*b,g=r-f*c,l=b-f;
 float X[52]={},h[96]={},z[64]={},y=0;
 for(int k=0;k<15;k++)X[k]=m>>k&1;X[15+i]=1;X[30+c]=1;
 float features[]={r/63.f,b/21.f,d/10.f,g/63.f,l/21.f,(g-3*l)/10.f,float(g<=0),float(g>5*l),float(r==0),float(r>5*b),__builtin_popcount(m)/15.f,clamp(g-3*l,-5,5)/5.f,clamp(d,-5,5)/5.f,clamp(g-5*l,-6,6)/6.f,clamp(r-5*b,-6,6)/6.f,1.f};
 copy(features,features+16,X+36);
 for(int k=0;k<52;k++)if(X[k])for(int j=0;j<96;j++)h[j]+=X[k]*A1[k][j];
 for(int k=0;k<96;k++)if(h[k]>0)for(int j=0;j<64;j++)z[j]+=h[k]*A2[k][j];
 for(int j=0;j<64;j++)y+=max(0.f,z[j])*A3[j];return 12*y;
}
