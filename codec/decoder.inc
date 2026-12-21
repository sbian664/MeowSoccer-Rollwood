struct WeightReader{
const char32_t*data;
unsigned long long state;
unsigned readCode(){
unsigned n=*data++;
if(n<65536)return n-11264-(n>=57344?2048:0);
n-=65536;
return 51456+n-2*(n>>16);
}
WeightReader(const char32_t*s):data(s){
state=readCode();
state=state*1100000+readCode();
}
void fillState(){
if(state<65536)state=state*1100000+readCode();
}
int rawBits(int k){
int y=state&((1u<<k)-1);
state>>=k;
fillState();
return y;
}
int readSymbol(const unsigned*row){
unsigned d=state&4095;
int k=0;
while(d>=row[k+1])++k;
state=(state>>12)*(row[k+1]-row[k])+d-row[k];
fillState();
return k;
}
};
struct WeightBook{
unsigned cuts[35][66]{};
WeightBook(){
WeightReader r(
TABLE
);
for(auto&c:cuts)for(int i=0;i<65;i++){
int n=0;
while(r.rawBits(1))n++;
c[i+1]=c[i]+(1u<<n)-1+r.rawBits(n);
}
}
};
static const WeightBook bankTable;
inline float readFloat(WeightReader&r,int group,int bits){
unsigned e=r.readSymbol(bankTable.cuts[group]);
if(e==64)e=r.rawBits(9);else{
e+=96;
if(group!=33)e+=r.rawBits(1)<<8;
}
unsigned n=r.rawBits(bits-7);
unsigned v=(e<<23)|((n*128+r.rawBits(7))<<(23-bits));
float f;std::memcpy(&f,&v,4);return f;
}
inline void readWeights(const char32_t*src,float*w,float*b,int rows,int cols){
WeightReader r(src);
std::vector<float> sc(cols);
for(int i=0;i<cols;i++)b[i]=readFloat(r,32,23);
for(auto&v:sc)v=readFloat(r,33,23);
std::vector<int> g(rows+cols),x(rows*cols);
for(int i=0;i<rows+cols;i++)g[i]=r.rawBits(i<rows?2:3);
for(int i=0;i<rows;i++)for(int j=0;j<cols;j++){
int n=2*r.readSymbol(bankTable.cuts[g[i]*8+g[rows+j]]);
n+=r.rawBits(1);
if(n&&r.rawBits(1))n=-n;
x[i*cols+j]=n;
}
for(int d=0;d<2;d++)if(r.rawBits(1)){
int a=d?cols:rows,h=d?rows:cols,k=0;
while((1<<k)<a)k++;
for(int i=0;i<a;i++)if(r.rawBits(1)){
int p=r.rawBits(k);
int t=r.rawBits(5)-16;
if(t>=0)t++;
for(int j=0;j<h;j++){
int&v=x[d?j*cols+i:i*cols+j];
int y=x[d?j*cols+p:p*cols+j];
v=((v+(y*t+2052)/8+128)&255)-128;
}
}
}
for(int i=0;i<rows*cols;i++)w[i]=x[i]*sc[i%cols];
}
