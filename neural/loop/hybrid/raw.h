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
 return raw;
}
struct Rule{int a,b,c;unsigned lut;int step;};
Rule rules[520];int nr=0,steps=4,feedback=1,hybrid=0;
void readGP(string file){
 ifstream f(file);nr=0;if(!f)abort();
 Rule a,b;
 while(f>>a.a>>a.b>>a.c>>b.a>>b.b>>b.c>>a.lut>>b.lut>>a.step>>b.step){
 for(auto r:{a,b}){assert(r.a<48+(nr&~1)&&r.b<48+(nr&~1)&&r.c<48+(nr&~1));rules[nr++]=r;}}
}
inline int wild(Bits x){
 uint8_t z[568];int v=0;
 for(int i=0;i<48;i++)z[i]=((x>>i)&1)*15;
 for(int i=0;i<nr;i+=2){
 auto &p=rules[i],&q=rules[i+1];
 unsigned a=z[p.a],b=z[p.b],c=z[p.c],d=z[q.a],e=z[q.b],f=z[q.c];
 unsigned u=0,w=0;
 for(int k=0;k<4;k++){
 unsigned s=(a>>k&1)|((b>>k&1)<<1)|((c>>k&1)<<2)|((feedback?w:0)>>k&1)*8;
 unsigned t=(d>>k&1)|((e>>k&1)<<1)|((f>>k&1)<<2)|((feedback?u:0)>>k&1)*8;
 u|=((p.lut>>s)&1)<<(k+1);w|=((q.lut>>t)&1)<<(k+1);
 }
 z[48+i]=u;z[49+i]=w;
 v+=((u>>steps)&1)*p.step+((w>>steps)&1)*q.step;
 }
 return v;
}
inline int circuit(Bits x){return wild(x);}
