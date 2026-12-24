#include "gp.h"
int main(int argc,char**argv){
 beginGame();Program p;p.load(argv[1]);
 cout<<R"(module scorer(input [1375:0] x,input signed [31:0] prior,output signed [31:0] value);
function automatic signed [31:0] clip(input signed [31:0] t);
 clip=t>32767?32767:t< -32768?-32768:t;
endfunction
function automatic signed [31:0] mag(input signed [31:0] t);
 mag=t<0?-t:t;
endfunction
function automatic signed [31:0] mx(input signed [31:0] a,b);
 mx=a>b?a:b;
endfunction
function automatic signed [31:0] act(input signed [31:0] v);
 reg signed [31:0] x0,c;
 begin
 x0=mag(v);
 c=mx(0,118-((x0*3)>>>3));
 c=mx(c,96-((x0*3)>>>4));
 c=mx(c,67-((x0*5)>>>6));
 c=mx(c,42-((x0*7)>>>8));
 c=mx(c,23-(x0>>>7));
 c=mx(c,12-(x0>>>9));
 c=mx(c,6-(x0>>>11));
 c=mx(c,3-(x0>>>13));
 act=mx(v,v>>>4)+c;
 end
endfunction
)";
 string wire="wire signed [31:0] ";
 for(int i=0;i<86;i++){
 cout<<wire<<"f"<<i<<"=$signed(x["<<16*i<<" +: 16]);\n";
 cout<<wire<<"n"<<i<<"="<<(i<64?"(f"+to_string(i)+"+2)>>>2":"f"+to_string(i))<<";\n";}
 auto layer=[&](string dest,string src,int w,int h,auto weight,bool hidden){
 for(int i=0;i<h;i++){
 cout<<wire<<dest<<i<<"="<<(hidden?"act(":"(")<<"(32";
 for(int j=0;j<w;j++){int t=weight(j,i);if(t)cout<<(t>0?"+":"-")<<src<<j<<"*"<<abs(t);}
 cout<<")>>>6);\n";}};
 layer("h","f",64,p.pk.J,[&](int i,int j){return p.A[i][j];},true);
 layer("z","h",p.pk.J,p.pk.K,[&](int i,int j){return p.B[i][j];},true);
 layer("v","z",p.pk.K,1,[&](int i,int){return p.C[i];},false);
 cout<<wire<<"n86=0,n87=clip(v0>>>5);\n";
 string sum="prior+v0";int k=I;
 for(auto g:p.code){
 string a="n"+to_string(g.a),b="n"+to_string(g.b),n="n"+to_string(k++);
 string op[]={a+"+"+b,a+"-"+b,a+"<"+b+"?"+a+":"+b,"mx("+a+","+b+")","("+a+"*"+b+")>>>8","mag("+a+"-"+b+")","mx("+a+"-"+b+",0)",a+">0?"+b+":0",a+"==0?"+b+":0",a+">"+b+"?256:0",a+"&"+b,a+"|"+b,a+"^"+b,a+"+("+b+">>>1)",a+">256?"+b+":0","-mx(-mag("+a+"),-mag("+b+"))"};
 cout<<wire<<n<<"=clip("<<op[g.op&15]<<");\n";
 int t=g.op>>4;if(t)sum+="+(("+n+"*("+to_string((t<=8?4:-4))+")*"+to_string(1<<((t-1)%8))+"+32)>>>6)";
 }
 cout<<"assign value="<<sum<<";\nendmodule\n";
 ofstream vec("vectors.hex");mt19937 rng(245);
 for(int j=0;j<10000;j++){
 int m=1+rng()%32767,r=rng()%64;p.reset(m,r);
 int ix[48];float y[48];int l=actions(m,210+rng()%252,j%3,ix,y),u=rng()%l,i=ix[u];
 int f[86];int16_t d[256];p.start(i,d,f);
 for(int a=64;a<86;a++)f[a]=d[a];
 for(int a=85;a>=0;a--){assert(f[a]==(short)f[a]);vec<<hex<<setfill('0')<<setw(4)<<(uint16_t)f[a];}
 vec<<" "<<int(1024*(origin(i)+y[u]))<<" "<<p.value(i)+int(y[u])*1024<<"\n";
 }}
