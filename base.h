#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
const float PI=3.14159265359f,TW=2*PI;
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float fr(float x){return x-floorf(x);}
inline float sq(float x){return x*x;}
inline float sc(float k){return k*k*(3-2*k);}
inline float s(float a,float b,float x){return sc(sat((x-a)/(b-a)));}
inline float bell(float x){return expf(-x*x);}
inline float rad(float x,float y){return sqrtf(x*x+y*y);}
inline float hash1(unsigned i){i^=i>>16;i*=0x7feb352d;i^=i>>15;i*=0x846ca68b;i^=i>>16;return i*2.32830643654e-10f;}
inline float rn(int i,int n=0){return hash1(83492791u*i+7496437u*n+21321u);}
inline float sn(int i,int n=0){return rn(i,n)*2-1;}
struct V{float x=0,y=0;
V operator+(V b)const{return {x+b.x,y+b.y};} V operator-(V b)const{return {x-b.x,y-b.y};}
V operator*(float a)const{return {x*a,y*a};}V operator/(float a)const{return {x/a,y/a};}
float dot(V a)const{return x*a.x+y*a.y;}float len()const{return sqrtf(dot(*this));}V unit()const{return *this/max(.00001f,len());}
V perp()const{return {-y,x};} V rot(float a)const{return {x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a)};}};
const V center={960,540};
V dir(float a){return {cosf(a),sinf(a)};}
template<typename T>T mix(T a,T b,float k){return a+(b-a)*k;}
V bez(V a,V b,V c,V d,float k){float l=1-k;return a*(l*l*l)+b*(3*k*l*l)+c*(3*k*k*l)+d*(k*k*k);}
struct C{float r,g,b;
C operator+(C o) const{return {r+o.r,g+o.g,b+o.b};}C operator-(C o) const{return {r-o.r,g-o.g,b-o.b};}
C operator*(float a) const{return {r*a,g*a,b*a};}C operator*(C o)const{return {r*o.r,g*o.g,b*o.b};}
C operator+(float a)const{return {r+a,g+a,b+a};}};
const C paper={246,239,222},black={19,18,17},ink={32,30,26},ochre={171,105,35},gold={229,165,65},light={255,219,139},red={181,41,21},mist={251,247,236};
struct Texel{C c;float a;
 Texel operator+(Texel t)const{return {c+t.c,a+t.a};} Texel operator-(Texel t)const{return {c-t.c,a-t.a};} Texel operator*(float k)const{return {c*k,a*k};}
};
template<typename T>struct Map {
 int w=0,h=0; vector<T> arr;
 void size(int W,int H){w=W;h=H;arr.resize(w*h);}
 T &operator()(int x,int y){return arr[y*w+x];}
 T sample(float x,float y)const{
  x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);int i=int(y)*w+int(x);float dx=x-int(x);
  return mix(mix(arr[i],arr[i+1],dx),mix(arr[i+w],arr[i+w+1],dx),y-int(y));
 }
};
using byte1=unsigned char;
vector<byte1> load(string f,int n){
 vector<byte1>d(n); if(!ifstream(f,ios::binary).read((char*)d.data(),n)){cerr<<"Bad asset "<<f<<endl;abort();}return d;
}
struct Art{
 Map<Texel> mip[5];
 void read(string f,int w,int h,int type=0){
 auto d=load("art/"+f+".bin",w*h*3);mip[0].size(w,h);
 for(int y=0,k=0;y<h;y++) for(int x=0;x<w;x++,k+=3){
  float r=d[k],g=d[k+1],b=d[k+2],l=min(b,min(r,g)),a=1-s(216,253,l);
  C c={r,g,b};
  if(type==0){float edge=s(165,250,l)*(1-s(4,27,r-b));c=mix(c,C{74,62,46},edge*.83f);c=c*C{1,.98f,.91f};}
  if(type==1){a=1-s(182,254,l);c=C{float(8+.83*r),float(7+.83*g),float(6+.8*b)};}
  if(f=="front" && (sq((x-627)/371.f)+sq((y-598)/251.f)<1.02f || (abs(x-627)<222 && y>622 && y<933))) {
    a=1;c=C{r,.98f*g,.91f*b};
  }
  mip[0](x,y)={c*a,a};
 }
 for(int l=1;l<5;l++){
  auto& m=mip[l];auto &b=mip[l-1];m.size(b.w/2,b.h/2);
  for(int y=0;y<m.h;y++)for(int x=0;x<m.w;x++)m(x,y)=(b(x*2,y*2)+b(x*2+1,y*2)+b(x*2,y*2+1)+b(x*2+1,y*2+1))*.25;
 }
 }
}side,front,claw,title;
Map<float> mountain,ns,grain;
float noise(float x,float y){
 x=abs(x+4096);y=abs(y+4096);
 int i=(int(x)&2047)+(int(y)&2047)*2049;
 auto p=ns.arr.data()+i;float f=x-int(x);
 return mix(mix(*p,p[1],f),mix(p[2049],p[2050],f),y-int(y));
}
float val(float x,float y,int m,int seed){int a=floorf(x),b=floorf(y);float dx=sc(x-a),dy=sc(y-b);
 return mix(mix(sn((a&m)+seed,b&m),sn(((a+1)&m)+seed,b&m),dx),mix(sn((a&m)+seed,(b+1)&m),sn(((a+1)&m)+seed,(b+1)&m),dx),dy);
}
void initArt(){
 ns.size(2049,2049);
 #pragma omp parallel for num_threads(8) schedule(static)
 for(int y=0;y<=2048;y++)for(int x=0;x<=2048;x++){
  float a=0,b=.79f;
  for(int i=8;i<=2048;i*=2,b*=.582f)a+=b*val(x*(i/2048.f),y*(i/2048.f),i-1,i*133);
  ns(x,y)=a;
 }
 grain.size(3840,2160);
 #pragma omp parallel for num_threads(8)
 for(int y=0;y<2160;y++)for(int x=0;x<3840;x++){
  float k=3.15f*(sn(x,y)+sn(x+44442,y)+.55f*sn(x+34362,y))+
    2.2f*noise(x*.39f,y*.48f)+1.45f*noise(x*7,y*9)+1.9f*val(x*.30f,y*.66f,4095,6161)+1.45f*val(x*.22f,y*.054f,4095,98);
  grain(x,y)=k+4.5f-7*(sq(x/1920.f-1)*.67f+sq(y/1080.f-1)*.64f);
 }
 for(int i=0;i<230000;i++){
  float x=rn(i,1)*3840,y=rn(i,2)*2160,ang=rn(i,3)*TW,dx=cosf(ang),dy=sinf(ang);
  int n=4+int(sq(rn(i,4))*38);float amp=sn(i,5)*9-1.9;
  for(int j=0;j<n;j++){
   if(x>=0&&x<3839&&y>=0&&y<2159){float u=x-int(x),v=y-int(y),a=amp*sinf(j*PI/n);
   grain(x,y)+=a*(1-u)*(1-v);grain(x+1,y)+=a*u*(1-v);grain(x,y+1)+=a*(1-u)*v;grain(x+1,y+1)+=a*u*v;}
   x+=dx+sn(i,j+6)*.25;y+=dy+sn(i,j+77)*.25;
  }
 }
 auto d=load("art/mtn.bin",1672*941*3);mountain.size(1672,941);
 for(int j=0;j<1672*941;j++)mountain.arr[j]=sat((254-d[j*3+1])/235.f);
 side.read("side",1536,1024);front.read("front",1254,1254);claw.read("claw",1254,1254);title.read("title",1254,1254,1);
}
int W,H;float K,IK;
struct Frame:Map<C>{
 int fi; float t;
 Frame(int n):fi(n),t(n/60.f){size(W,H);}
 void dot(V p,float r,C c,float a=1,float aspect=1){
  if(a<.001||r<.025)return;
  float x=p.x*K-.5f,y=p.y*K-.5f,w=r*K,h=w*aspect;
  int l=max(0,int(x-w-1)),R=min(W-1,int(x+w+1)),T=max(0,int(y-h-1)),B=min(H-1,int(y+h+1));
  float b=min(w,h),iv=1/sq(max(w,.56f)),iw=1/sq(max(h,.56f));a*=min(1.f,b*1.45f);
  for(int j=T;j<=B;j++){float d=sq(j-y)*iw;for(int i=l;i<=R;i++){
   float cov=sat((1-(d+sq(i-x)*iv))*.5f*max(.96f,b)+.5f);
   auto &P=(*this)(i,j);P=mix(P,c,cov*a);
  }}
 }
 void glow(V p,float rx,float ry,C c,float a,bool add=true){
  if(a<=0||min(rx,ry)<.05)return;
  float x=p.x*K-.5f,y=p.y*K-.5f,w=rx*K,h=ry*K;
  for(int j=max(0,int(y-h));j<=min(H-1,int(y+h));j++){
   float m=1-sq((j-y)/h);
   for(int i=max(0,int(x-w));i<=min(W-1,int(x+w));i++){
    float f=max(0.f,m-sq((i-x)/w));auto &P=(*this)(i,j);
    P=add?P+c*(a*f*f*f):mix(P,c,a*f*f*f);
   }
  }
 }
 void line(V a,V b,float r,float q,C c,float al=1){
  if(al<=.001)return;
  a=a*K-V{.5f,.5f};b=b*K-V{.5f,.5f};r*=K;q*=K;
  V ab=b-a;float inv=1/max(1e-6f,ab.dot(ab));float m=max(r,q)+1;
  int l=max(0,int(min(a.x,b.x)-m)),h=min(W-1,int(max(a.x,b.x)+m));
  for(int j=max(0,int(min(a.y,b.y)-m));j<=min(H-1,int(max(a.y,b.y)+m));j++){
   for(int i=l;i<=h;i++){
    V d=V{float(i),float(j)}-a;float u=sat(d.dot(ab)*inv),R=mix(r,q,u);
    float v=(d-ab*u).len();float alpha=al*sat(.5f+R-v)*sat(R*2);
    if(alpha>0){C &p=(*this)(i,j);p=mix(p,c,alpha);}
   }
  }
 }
 template<class Fn>void stroke(Fn fn,int n,float r,float q,C c,float a=1){
  if(a<=.001)return;
  V prev=fn(0.f);float pr=r;
  if(fi>=497&&fi<828 && r>=1.2f && a<.996f){
   vector<pair<int,float>> hit;
   for(int k=1;k<=n;k++){
    float u=k/float(n),cr=mix(r,q,u); V p=fn(u);
    V x=prev*K-V{.5,.5},y=p*K-V{.5,.5},d=y-x;float inv=1/max(.00001f,d.dot(d)),z=K*max(pr,cr)+1;
    int l=max(0,int(min(x.x,y.x)-z)),R=min(W-1,int(max(x.x,y.x)+z));
    for(int j=max(0,int(min(x.y,y.y)-z));j<=min(H-1,int(max(x.y,y.y)+z));j++)for(int i=l;i<=R;i++){
     V e=V{float(i),float(j)}-x; float v=sat(e.dot(d)*inv);float rad=mix(pr,cr,v)*K;
     float val=sat(.5f+rad-(e-d*v).len())*sat(rad*2);
     if(val>0)hit.emplace_back(j*W+i,val);
    }
    prev=p;pr=cr;
   }
   sort(hit.begin(),hit.end());
   for(int k=0;k<int(hit.size());k++){
    if(k+1<hit.size()&&hit[k].first==hit[k+1].first)continue;
    auto &P=arr[hit[k].first];P=mix(P,c,a*hit[k].second);
   }
   return;
  }
  for(int k=1;k<=n;k++){float u=k/float(n);V p=fn(u);float cr=mix(r,q,u);line(prev,p,pr,cr,c,a);prev=p;pr=cr;}
 }
 template<class Fn> void triangle(V a,V b,V c,V ta,V tb,V tc,const Fn &fn){
  a=a*K-V{.5,.5}; b=b*K-V{.5,.5};c=c*K-V{.5,.5};
  V v=b-a,z=c-a;float d=v.x*z.y-v.y*z.x;
  if(abs(d)<1.e-6f)return;
  float invd=1/d;V g{z.y*invd,-z.x*invd},h{-v.y*invd,v.x*invd};
  V du=tb-ta,dv=tc-ta;
  int Y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),Y1=min(H-1,int(floorf(max({a.y,b.y,c.y}))));
  int X0=max(0,int(ceilf(min({a.x,b.x,c.x})))),X1=min(W-1,int(floorf(max({a.x,b.x,c.x}))));
  for(int y=Y0;y<=Y1;y++){
   float yg=(y-a.y)*g.y,yh=(y-a.y)*h.y;
   for(int x=X0;x<=X1;x++){
    float f=(x-a.x)*g.x+yg,u=(x-a.x)*h.x+yh;
    if(f>=-.00002f && u>=-.00002f && f+u<=1.00002f)fn((*this)(x,y),ta+du*f+dv*u);
   }
  }
 }
 template<class Func>void mesh(Art& im,Func f,int nx,int ny,float sca,float a=1,float shade=1,float sheen=0){
  if(a<=.001)return;
  int lev=clamp(int(log2f(1.f/max(.001f,sca*K))+.35f),0,4);auto &m=im.mip[lev];
  float iw=(im.mip[0].w-1.f)/nx,ih=(im.mip[0].h-1.f)/ny;
  vector<V> v((nx+1)*(ny+1));
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)v[j*(nx+1)+i]=f(V{iw*i,ih*j});
  float den=1.f/(1<<lev);
  auto shader=[&](C &dst,V uv){
   Texel t=m.sample(uv.x*den,uv.y*den); if(t.a<.001f)return;
   C col=t.c*shade;
   if(sheen>0){float k=sat(1-abs(uv.x*.74f+uv.y*.38f-sheen)*.0037f);col=col+C{1,.86,.57}*(k*k*.72f*max(0.f,t.c.r-t.c.b));}
   dst=dst*(1-t.a*a)+col*a;
  };
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   int id=j*(nx+1)+i; V *b=&v[id],*d=b+nx+1;
   V q{iw*i,ih*j},r{iw*(i+1),ih*j},z{iw*(i+1),ih*(j+1)},w{iw*i,ih*(j+1)};
   triangle(b[0],b[1],d[1],q,r,z,shader);triangle(b[0],d[1],d[0],q,z,w,shader);
  }
 }
 void finish(vector<byte1> &out){
  out.resize(W*H*3);for(int y=0;y<H;y++){
   const float *p=grain.arr.data()+int(y*(2160.f/H))*3840;
   for(int x=0,i=y*W;x<W;x++,i++){
    C c=arr[i];float gr=p[W==3840?x:int(x*(3840.f/W))];float v=gr*(.47f+.39f*sat(c.g*.004f));
    out[i*3]=clamp(c.r+v,0.f,255.f);out[i*3+1]=clamp(c.g+v,0.f,255.f);out[i*3+2]=clamp(c.b+v,0.f,255.f);
   }
  }
 }
};

