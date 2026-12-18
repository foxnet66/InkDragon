#include <bits/stdc++.h>
using namespace std;
const int W=416,H=234,n=W*H,S=4,X=W*S,Y=H*S,N=X*Y;
float u[n],v[n],p[n],P[n],d[n],curl[n],U[n],V[n],a[N],b[N],back[N],px[340000],py[340000],dots[N];
mt19937 rnd(187);
float r(){return rnd()*(1.f/4294967296.f);}
float g(){return r()+r()+r()-1.5f;}
template<int w,int h> float sample(float *f,float x,float y){
 x=clamp(x,0.0f,w-1.002f);y=clamp(y,0.0f,h-1.002f);int i=int(x)+int(y)*w;x-=int(x);y-=int(y);
 return (1-y)*((1-x)*f[i]+x*f[i+1])+y*((1-x)*f[i+w]+x*f[i+w+1]);
}
#define grid for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++)
#define at int k=i+W*j
void step(int t){
 grid{
  at;float x=i-u[k],y=j-v[k];U[k]=sample<W,H>(u,x,y)*.991f;V[k]=sample<W,H>(v,x,y)*.991f;
 }
 for(int m=0;m<24;m++){
  float angle=6.283185f*m/24+.13f*sinf(m*373+t*.19f);
  float speed=(8.7+6.6f*sinf(m*1337))*min(1.f,.23f+.055f*t)*expf(-.032f*max(0,t-25));
  float dx=cosf(angle),dy=sinf(angle)*.58f+.18*cosf(30*m);
  float RAD=3.3f+3.f*abs(sinf(m*96.3f))+.07f*t;
  float cx=W/2+dx*min(30.f,7.f+t*.47f),cy=H*.552+dy*min(28.f,8.f+t*.3f)-.24f*t;
  for(int j=max(0,int(cy-RAD*2));j<=min(H-1,int(cy+RAD*2));j++)for(int i=int(cx-RAD*2);i<=cx+RAD*2;i++){
   at;float dx1=i-cx,dy1=j-cy,q=max(0.f,1-(dx1*dx1+dy1*dy1)/(RAD*RAD*4)),w=.23f*q*q;
   U[k]+=w*(dx*speed-U[k])+w*g()*.23;V[k]+=w*(dy*speed-V[k])+w*g()*.23;
  }
 }
 grid{at;curl[k]=.5f*(V[k+1]-V[k-1]-U[k+W]+U[k-W]);}
 grid{at;
  float dx=abs(curl[k+1])-abs(curl[k-1]),dy=abs(curl[k+W])-abs(curl[k-W]),q=.41f*curl[k]/sqrtf(dx*dx+dy*dy+.00001f);
  U[k]+=q*dy; V[k]-=q*dx;
 }
 grid{at;d[k]=-.5f*(U[k+1]-U[k-1]+V[k+W]-V[k-W]);p[k]*=.75;}
 for(int it=0;it<22;it++){
 grid{at;P[k]=.25f*(p[k+1]+p[k-1]+p[k+W]+p[k-W]+d[k]);}
 grid{at;p[k]=.25f*(P[k+1]+P[k-1]+P[k+W]+P[k-W]+d[k]);}
 }
 grid{at;u[k]=clamp(U[k]-.5f*(p[k+1]-p[k-1]),-14.f,14.f);v[k]=clamp(V[k]-.5f*(p[k+W]-p[k-W]),-10.f,10.f);}
 for(int j=0;j<Y;j++)for(int i=0;i<X;i++){
  int k=i+j*X;float x=i*.25,y=j*.25,dx=S*sample<W,H>(u,x,y),dy=S*sample<W,H>(v,x,y);
  b[k]=sample<X,Y>(a,i-dx,j-dy);
 }
 for(int j=0;j<Y;j++)for(int i=0;i<X;i++){
  int k=i+j*X;float x=i*.25,y=j*.25,dx=S*sample<W,H>(u,x,y),dy=S*sample<W,H>(v,x,y);
  float err=a[k]-sample<X,Y>(b,i+dx,j+dy);
  int l=int(clamp(i-dx,0.f,float(X-2)))+int(clamp(j-dy,0.f,float(Y-2)))*X;
  back[k]=clamp(b[k]+.45f*err,min(min(a[l],a[l+1]),min(a[l+X],a[l+X+1])),max(max(a[l],a[l+1]),max(a[l+X],a[l+X+1])))*.989f;
 }
 memcpy(a,back,sizeof(a));
 for(int m=0;m<13;m++){
  float th=m*2.4f+t*.09f,cx=X*.5f+(35+22*r())*cosf(th),cy=Y*.552f+(13+17*r())*sinf(th)-t*.55;
  float rad=10+26*r();
  for(int j=cy-rad;j<cy+rad;j++)for(int i=cx-rad;i<cx+rad;i++){
   float f=1-((j-cy)*(j-cy)+(i-cx)*(i-cx))/(rad*rad);
   if(f>0)a[i+j*X]=min(1.15f,a[i+j*X]+f*(.065f+.19f*r())*min(1.f,max(0.f,(90-t)*.023f)));
  }
 }
 memset(dots,0,sizeof(dots));
 for(int i=0;i<340000;i++){
  if(i%25==t||!t){float th=r()*6.283185f,rad=14+42*r();px[i]=X*.5+rad*cosf(th);py[i]=Y*.552+.53*rad*sinf(th);}
  float x=px[i]/S,y=py[i]/S,drag=1.1+.1*sinf(i);
  px[i]+=drag*S*sample<W,H>(u,x,y)+g()*.65f;py[i]+=drag*S*sample<W,H>(v,x,y)+g()*.6f;
  int ix=px[i],iy=py[i]; if(ix>=0&&ix<X-1&&iy>=0&&iy<Y-1){int k=ix+iy*X;float a=px[i]-ix,b=py[i]-iy;dots[k]+=(1-a)*(1-b);dots[k+1]+=a*(1-b);dots[k+X]+=(1-a)*b;dots[k+X+1]+=a*b;}
 }
 unsigned char res[N];
 for(int k=0;k<N;k++)res[k]=clamp(int(255*(1-expf(-a[k]*2.3f-dots[k]*.09f))),0,255);
 char name[200];sprintf(name,"frames/ink%03d.raw",t);ofstream(name,ios::binary).write((char*)res,N);
}
int main(){for(int s=0;s<1300;s++){float x=r()*W,y=r()*H,w=1+11*r(),amp=g()*6.0f; grid{at;float dx=(x-i)/w,dy=(y-j)/w,m=max(0.f,1-dx*dx-dy*dy)*amp;u[k]+=dy*m;v[k]-=dx*m;}}for(int t=0;t<134;t++){step(t);if(t%10==0)cerr<<t<<endl;}}

