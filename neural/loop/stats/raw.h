using Bits=uint64_t;
inline Bits bits(int m,int r,int ix){
 // Only the six occurrence counts, open-row mask, shortfall, action, roll stage.
 Bits raw=m|(r<<15);
 if(ix<420){
 for(int i=0;i<6;i++)raw|=Bits(a[ix%210][i])<<(21+3*i);
 raw|=Bits(ix>=210)<<39;
 }else{
 int row=ix<456?(ix-420)/6:ix-450;
 raw|=Bits(row)<<40;raw|=Bits(1)<<44;
 if(row<6)raw|=Bits((ix-420)%6)<<45;
 }
 int wsum=w[m&63],y=0,f=0,k=0,l=0,n=0;
 if(ix<420){
 auto u=a[ix%210];
 for(int i=1;i<=6;i++){int v=u[i-1];n+=v;if(!v)continue;
 if(v>=k)l=k,k=v,f=i;else if(v>l)l=v;}
 }else if(ix<456){f=(ix-420)/6+1;k=(ix-420)%6;n=k;}
 y=k*f;
 int high=f | ((k>=2)<<3) | ((k>=3)<<4) | ((k>=4)<<5) | ((l>=2)<<6)
 | ((f>0&&(m>>(f-1)&1))<<7) | ((n==k)<<8) | ((k<=1)<<9) | ((n>=3)<<10)
 | ((k+l==n)<<11) | ((r>0&&r<=5*wsum)<<12) | ((r>0&&r<=y)<<13)
 | ((3*wsum>=r)<<14) | ((ix>=420&&ix<456)<<15);
 return raw|(Bits(high)<<48);
}
struct Rule{int a,b,c;unsigned lut;int step;};
Rule rules[520];int nr=0,steps=4,feedback=1,hybrid=0;
void readGP(string file){
 ifstream f(file);nr=0;if(!f)abort();
 Rule a,b;
 while(f>>a.a>>a.b>>a.c>>b.a>>b.b>>b.c>>a.lut>>b.lut>>a.step>>b.step){
 for(auto r:{a,b}){assert(r.a<64+(nr&~1)&&r.b<64+(nr&~1)&&r.c<64+(nr&~1));rules[nr++]=r;}}
}
inline int wild(Bits x){
 uint8_t z[568];int v=0;
 for(int i=0;i<64;i++)z[i]=((x>>i)&1)*15;
 for(int i=0;i<nr;i+=2){
 auto &p=rules[i],&q=rules[i+1];
 unsigned a=z[p.a],b=z[p.b],c=z[p.c],d=z[q.a],e=z[q.b],f=z[q.c];
 unsigned u=0,w=0;
 for(int k=0;k<4;k++){
 unsigned s=(a>>k&1)|((b>>k&1)<<1)|((c>>k&1)<<2)|((feedback?w:0)>>k&1)*8;
 unsigned t=(d>>k&1)|((e>>k&1)<<1)|((f>>k&1)<<2)|((feedback?u:0)>>k&1)*8;
 u|=((p.lut>>s)&1)<<(k+1);w|=((q.lut>>t)&1)<<(k+1);
 }
 z[64+i]=u;z[65+i]=w;
 v+=((u>>steps)&1)*p.step+((w>>steps)&1)*q.step;
 }
 return v;
}
inline int circuit(Bits x){return wild(x);}

inline int priorQ(int m,int r,int ix){
 if(ix<420)return 0;
 int v=1024*origin(ix);
 if(ix>=456)return v;
 auto bonus=[](int t,int need){return need<=0?50:need>5*t?0:clamp(25+3*(3*t-need),0,50);};
 int f=(ix-420)/6+1,t=w[m&63],y=f*((ix-420)%6);
 return v+1024*(bonus(t-f,r-y)-bonus(t,r));
}
