#include "scales.h"
// angular displacement in a chain of damped, driven segments
float wind[1201][4][64];
void solveHair(){
 for(int m=0;m<4;m++){
  float y[64]={},dy[64]={};
  for(int i=-240;i<=1200;i++){
   float t=i/60.f;
   for(int it=0;it<4;it++){
    for(int j=0;j<64;j++){
     float u=j/63.f;
     float target=j?y[j-1]:0;
     float drive=sin(t*7-5*u+2*m)+.35*sin(t*11+4*m-11*u)+.45*cos(t*3.7+m);
     float restoring=(18*y[j]+2.6f*dy[j]),f=7700*(target-y[j])-122*dy[j]+5*drive-restoring;
     dy[j]+=f/240.f;
    }
    for(int j=0;j<64;j++){y[j]+=dy[j]/240.f;if(i>=0)wind[i][m][j]=y[j];}
   }
  }
 }
}
void threadGold(Frame& f,const function<V(float)> &path,float r,float a){
 if(a<.001||r<.01f)return;
 f.stroke(path,91,r*1.50f,.2f,black,a*.81f);
 f.stroke(path,91,r*1.13f,.16f,C{195,126,42},a);
 f.stroke([&](float u){return path(u)-V{0,r*(1-u)*.31f};},91,r*.53f,.04f,C{255,222,142},a);
}
V flight(float t){
 static const V knots[]={{470,1940},{715,1580},{818,1270},{747,989},{574,711},{523,442},{740,323},{991,421},{1175,576},{1388,494},{1501,281},{1818,182},{2322,105},{2850,-45}};
 float u=(t-4.09f)/.323f;
 int j=clamp(int(u),1,11);float x=u-j;
 V a=knots[j-1],b=knots[j],c=knots[j+1],d=knots[j+2];
 return bez(b,b+(c-a)/6,c-(d-b)/6,c,x);
}
float loopAngle(float t){float q=sat((t-13.74f)/2.96f);return 1.895f+7.04f*(q+.045f*sinf(q*PI));}
float ringRadius(float t){return 415+140*(1-s(13.77,14.89,t))+17*(1-s(14.77,16.9,t))-28*bell((t-14.83f)/.38f);}
V position(float time,float lag,bool ring){
 float v=time-lag;
 if(!ring){
  V p=flight(v);
  p.x-=lag*220+67*lag*s(5.46,6.78,time);
  p.y+=lag*41*s(5.4,6.62,time)-35*sinf(lag*2.2f)*sinf(v*4.2f);
  return p;
 }
 float a=loopAngle(time)-lag*2.35f;
 float r=ringRadius(time);
 if(a<2.889f){
  float u=(a-1.24f)/1.649f;
  return bez({-290,1040},{485,900},center+dir(2.889f)*r-dir(2.889f).perp()*300,center+dir(2.889f)*r,u);
 }
 float d=sin((a-2.889f)*3.5f)*25*s(16.0,14.41,time);
 return center+dir(a)*(r+d)+V{0,46*bell((a-4.71f)/.84f)-20*bell((a-7.84f)/.65f)};
}
void sideHead(Frame &f,const Joint& j,float size,float a,bool ring){
 float t=f.t;
 V p=j.p;V d=j.D.rot(-.10f-.19f*bell((t-5.91f)/.27f)+.092f*sinf(t*7)),n=d.perp();
 float jaw=sin(t*6.12f)*.21f+.78f-.53f*bell((t-6.03f)/.32f);
 auto project=[&](V v){
  float x=v.x,y=v.y;
  float hair=s(891,91,x)*s(155,421,y),u=x*.008f+y*.002f;
  float roll=sin(6*t-2+x*.003f);
  V loc{(x-781),(y-510)};
  float depth=expf(-sq((x-1196)/373)-sq((y-535)/290));
  loc=loc*(1+depth*.062f*roll);
  loc.y+=hair*(50*sinf(10*t+u+y*.009f)+24*cosf(14*t+x*.017f)+180*wind[f.fi][1][int(s(910,0,x)*63)]);
  loc.x-=hair*29*sinf(7*t+y*.012f);
  float lower=s(572,694,y)*s(970,1340,x);
  loc.y-=lower*104*jaw;loc.x+=lower*52*jaw;
  float beard=s(700,989,y)*s(919,1350,x);
  loc.x+=beard*(43*sinf(9*t+y*.016f)-27*jaw);
  return p+(d*loc.x+n*loc.y)*size;
 };
 for(int i=0;i<27;i++){
  float h=sn(i,1),q=rn(i,2),b=rn(i,7);
  V root=p+n*((240*h-12)*size);
  f.stroke([&](float u){return root-d*(size*(60+u*(650+645*q)))+n*(size*(u*(h*383+103*sinf(q*6+7*u+6*t)+90*u*cosf(6*u+3*b+8*t))));},48,size*(4+12*rn(i,9)),.09f,i%9==0?ochre:ink,a*(.2+.72*b));
 }
 f.mesh(side,project,62,43,size,a,.99f,860+630*sinf(5*t));
 for(int k=0;k<2;k++){
  V origin=project({1390.f,483.f+12*k});
  float invert=k==1?-1.f:1.f;
  auto curve=[&](float v){
   float w=wind[f.fi][k][int(v*63)];
   V b=bez({0,0},{316,-45*invert},{350,840*invert},{-920,793*invert},v);
   if(k==1)b=bez({0,0},{405,-320},{-330,-625},{-1295,-510},v);
   b.y+=v*(155*sinf(7*t-v*9+k)+740*w+80*sinf(v*12+5*t));
   return origin+(d*b.x+n*b.y)*size;
  };
  threadGold(f,curve,(k==1?5.2f:8.8f)*size,a*(k==1?.76:1.0));
 }
 V eye=project({1143,417});
 f.glow(eye,173*size,128*size,C{255,127,25},a*(.32+.13*sin(8*t)));
 f.glow(eye,65*size,43*size,light,a*.71f);
}
void trail(Frame& f,Spine &pts,float time,float a,int mode){
 int count=pts.size()-1;
 if(a<=0)return;
 for(int i=0;i<101;i++){
  float m=rn(i,2),d=sn(i,4),w=rn(i,8);
  int last=0;V prev;
  int st=int(rn(i,11)*count*.56f),end=min(count,st+int(count*(.15+.38*rn(i,41))));
  for(int k=st;k<=end;k+=2){
   auto &j=pts[k];float u=float(k-st)/(end-st),y=k/float(count),r=j.r;
   float wave=.5f*sinf(y*18+time*7+5*w)+.32f*sinf(y*37+time*11+7*w);
   V p=j.p+j.N*(r*(d*1.13f+wave*.53f)*(1+1.1f*u));
   p=p+V{-47*m,55*d}*u;
   if(k!=st)f.line(prev,p,(1-u)*m*r*.061f+.12,(1-u)*m*r*.061f+.06,i%15==3?ochre:black,a*(.24f+.27f*w)*j.a);
   prev=p;
  }
 }
 for(int i=0;i<3920;i++){
  float q=fr(rn(i)*.999f+time*(.29f+.1f*rn(i,12))),h=sn(i,6),m=rn(i,1);
  float x=q*(count-.001f);int k=int(x);auto& j=pts[k];
  float u=s(0,.17f,q)*(1-s(.65f,1.f,q));
  float amp=rn(i,20);
  V p=mix(j.p,pts[k+1].p,x-k)+j.N*(h*(j.r*(.48f+amp*1.34f)+sq(m)*130*q));
  p=p+V{sn(i,4)*95,sn(i,5)*111}*q;
  float rad=(.42f+powf(rn(i,9),9)*4.2f)*(.56f+q)*(.26f+j.r/78.f);
  f.dot(p,rad,i%7==2?gold:black,j.a*a*(.25f+.74f*m)*u);
 }
}
void erupt(Frame &f,float t){
 if(t<4.68||t>6.88)return;
 float u=s(4.67,5.45,t);
 auto tex=inkframe(int(clamp(roundf((t-4.71f)*58),0.f,133.f)));
 float al=s(4.65,5.07,t)*(1-s(5.43,6.69,t));
 for(int j=int(330*K);j<H;j++)for(int i=0;i<int(1470*K);i++){
  float x=i*IK-726,y=j*IK-933;
  float a=tex.sample(831+y*1.18f,510-x*1.04f+.36f*y);
  float d=tex.sample(832-y*1.31f,515+x*.73f-.16f*y);
  float m=sat(a*.89f+d*.42f)*s(606,500,abs(y))*s(674,510,abs(x));
  f(i,j)=mix(f(i,j),black,m*al);
 }
 for(int i=0;i<1050;i++){
  float v=t-4.72f-rn(i,3)*.45f;
  if(v<0)continue;
  V p={716+v*(sn(i,1)*698-115),865-v*(rn(i,4)*1050+113)+480*v*v};
  f.dot(p,.48f+5*powf(rn(i,2),7),i%19==0?gold:ink,al*(1-s(.44,1.19,v)));
 }
}
void lateral(Frame& f,bool ring){
 float t=f.t;
 float a=ring?s(13.65,13.92,t)*(1-s(16.22,16.72,t)):s(4.84,5.16,t)*(1-s(7.79,8.24,t));
 if(a<=0)return;
 float R=ring?27.f+18*(1-s(13.84,14.75,t)):37+29*s(4.91,7.52,t);
 float pitch=R*.34f;
 float fadeout=s(15.18,16.61,t);
 int N=244;
 Spine pts;
 for(int i=0;i<=N;i++){
  float q=i/float(N),lag=q*(ring?1.65f:2.21f);
  V p=position(t,lag,ring);
  float fade=ring?(1-s(.04f,1.f,q*1.4f+fadeout*1.5f-.67f))*(1-s(.82f,1.f,q)):s(4.30f,5.05f,t-lag)*(1-s(.84f,1.f,q));
  float radius=R*(1-.24f*q+.12f*sinf(q*13-t*3.4f))*(1-s(.62f,1.1f,q));
  float z=102*sinf(lag*4.9f-t*2.1f);
  p.y+=q*29*cosf(10*lag-4*t);
  pts.push_back({p,{},{},radius,z,fade,0,.56f*sinf(7*lag-4*t)});
 }
 orient(pts,pitch);
 trail(f,pts,t,a,ring);
 tube(f,pts,pitch,s(4.93,5.81,t)*(1-fadeout*.89f),a,t,ring?2:0);
 sideHead(f,pts[0],R/165.f,a,ring);
}


void fogWave(Frame& f){
 float t=f.t;if(t<7.19||t>10.36)return;
 float rise=s(7.19f,8.6f,t),down=s(8.37f,10.38f,t);
 float cloud=rise-down;
 auto v=vapor(t,980*rise-125*t+750*down,1.12f+.65f*down);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  float x=i*IK,y=j*IK,n=v.sample(x/3,y/3),a=cloud*(1.05f+.47f*n);
  float wave=sat((rise-.27f)*.8f)*(1-down);
  float d=1.0f-s(.1f,1.f,rise);
  a*=s(-.16f,.36f,x/1920-d+.23f*n);
  a=max(a,1.01f*s(7.88,8.25,t)*(1-s(8.54,9.51,t)));
  C col=C{225,220,206}+n*31;
  f(i,j)=mix(f(i,j),col,sat(a));
 }
}
void valleyMist(Frame&f){
 float t=f.t;float m=s(4.8,5.23,t)*(1-s(5.64,7.34,t));if(m<.001f)return;
 auto v=vapor(t,t*135,1);
 for(int j=int(H*.42);j<H;j++)for(int i=0;i<W;i++){
  float x=i*IK,y=j*IK,k=v.sample(x/3,y/3);
  float a=s(620,962,y+210*k)*(.47f+.61f*k)*m*s(933,503,abs(x-742));
  f(i,j)=mix(f(i,j),paper,sat(a));
 }
}
#include "face.h"
void dragon(Frame& f){
 float t=f.t;
 if(t<8.29){erupt(f,t);lateral(f,false);valleyMist(f);}
 if(t>=8.28&&t<13.68)charge(f);
 fogWave(f);if(t>=8.46f&&t<9.86f)eyes(f,View(t),true);
 if(t>=13.64)lateral(f,true);
 if(t>=12.19&&t<14.20)passage(f);
}
