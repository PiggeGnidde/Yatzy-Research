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
struct Gate{int a,b,op;};
struct Group{vector<Gate> g;int shift;uint64_t table;};
vector<Group> groups;
inline int wild(Bits x){
 int val=0;
 for(auto &t:groups){
 Bits d=x;int j=48;
 for(auto h:t.g){int a=d>>h.a&1,b=d>>h.b&1;
 int o=(h.op>>((a<<1)|b))&1;d|=Bits(o)<<j++;}
 val+=((t.table>>(d>>(j-6)))&1)?t.shift:0;
 }
 return val;
}
void readGP(const char*path){
 ifstream f(path);int n;groups.clear();
 while(f>>n){Group t;f>>t.shift>>t.table;t.g.resize(n);for(auto &h:t.g)f>>h.a>>h.b>>h.op;groups.push_back(t);}
}

