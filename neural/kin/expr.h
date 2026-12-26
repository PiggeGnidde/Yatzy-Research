struct Expr {int a,b,c,t,u,v,op,y,n;
 int bin(const int*x)const{return (((x[a]>t)<<(2))|((x[b]>u)<<1)|(x[c]>v));}
 int eval(const int*x)const{return (op>>bin(x)&1)?y:n;}
};
void args(int m,int r,int id,int*x){
 int i=id<36?id/6:id-30,f=i<6?i+1:0,c=f?id%6:0,b=w[m&63],d=r-3*b,g=r-f*c,l=b-f;
 for(int k=0;k<15;k++)x[k]=m>>k&1;
 int a[]={i,f,c,b,d,g,l,g-3*l,g-5*l,r-5*b,r,__builtin_popcount(m),__builtin_popcount(m&63),f*c,abs(d),abs(g-3*l)};
 copy(a,a+15,x+15);
}
