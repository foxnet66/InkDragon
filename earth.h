Map<float> inkframe(int idx){
 Map<float> a;int x=1664,y=936;a.size(x,y);
 char name[80];sprintf(name,"frames/ink%03d.raw",clamp(idx,0,133));
 auto buf=load(name,x*y);for(int i=0;i<x*y;i++)a.arr[i]=buf[i]*(1.f/255);return a;
}
Map<float> vapor(float time,float drift,float zoom,float scatter=0){
 Map<float> f;f.size(641,361);
 for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
  float x=(i*3-960)/zoom,y=(j*3-540)/zoom;
  float tr=1,dens=0,dx=noise(x*.7f+time*44,y*1.3f)*60,dy=noise(x*.8f+66,y*1.34f+time*51)*35;
  float q=1-180*scatter/sqrtf(10000+x*x+y*y);
  x*=q;y*=q;
  for(int k=0;k<6;k++){
   float z=.62+.125*k;
   float u=x*z+drift*z*z+dx,v=y*z*1.92f+dy;
   float n=noise(u*.85+43*k+time*11,v+372+time*14+127*k)+.4f*noise(u*2.12f+55*k,v*2.3f+time*73);
   float a=sat((n+.09f)*.67f);
   dens+=a*tr*(1-.049f*k);tr*=1-a;
  }
  f(i,j)=dens;
 }
 return f;
}
void terrain(Frame& F){
 float t=min(F.t,18.45f);
 if(t<.945f){fill(F.arr.begin(),F.arr.end(),paper);return;}
 float a=s(1.83,3.32,t),b=s(4.56,7.82,t),d=s(8,9,t),e=s(9,12.5,t),l=s(13.50,14.65,t),z=s(2.7,5.48,t),fin=s(15.47,18.40,t);
 float fade=(1-.83f*fin), clouds=s(7.38,8.46,t)*(1-s(8.53,10.62,t));
 float scale=1.01+.38f*(1-s(1.62,3.30,t))+.14f*z+.55f*b-.52f*d+.23f*e-.28f*l-.1f*fin;
 float pan=212*b-264*d+50*e-30*l;
 float tilt=28*z+183*b-147*d+76*e-102*l;
 if(t>=12.12f&&t<13.82)pan+=360*s(12.14,13.07,t)-360*s(13.36,13.82,t);
 float sunX=1480-198*b+97*d-60*e+155*l,sunY=226+56*b-36*d+36*e-50*l,rs=105+9*z+23*b-23*d+15*e-27*l;
 float sung=s(3.015,3.89,t)*(1-.94f*clouds)*(1-s(15.38,17.08,t));
 float sky=s(2.22,3.45,t)*(1-.84*fin);
 float settle=s(1.62,3.20,t);
 Map<float> fog=vapor(t,-46*t-425*b-240*e,1+.12*z+.3*b-.21*d,.5*s(11.24,12,t));
 bool fluid=F.fi>=57&&F.fi<191;
 Map<float> im;if(fluid)im=inkframe(F.fi-57);
 float imfade=s(.95,1.26,t)*(1-s(1.88,3.16,t));
 for(int j=0;j<H;j++){
  float y=(j+.5f)*IK,yy=y-540;
  for(int i=0;i<W;i++){
   float x=(i+.5f)*IK,xx=x-960;
   float fogv=fog.sample(x/3,y/3);
   C c=paper+(.74f-fogv)*(7*sky);
   if(sung>.0001f&&abs(x-sunX)<rs+30&&abs(y-sunY)<rs+30){
    float X=x-sunX,Y=y-sunY;
    float m=noise(X*6,Y*6)+.4f*noise(X*38,Y*34);
    float r=rad(X,Y)+1.4f*m+.55f*sn(int(X*2),int(Y*2));
    float w=s(rs+2,rs-2,r)*.87f+s(rs+9,rs-6,r)*.13f;
    float k=.83+.2*(r/rs)+.12f*Y/rs-.072f*m;
    C pigment=mix(C{226,75,42},C{161,26,13},sat((k-.69f)*1.7f));
    c=mix(c,pigment,w*sung*s(-.15f,.21f,sung*1.3f-.5f-.39f*Y/rs+.15f*m));
   }
   if(a>0){
    float region=sat(.76f*sq(xx/960.f)+.37f*s(0,520,yy));
    float depth=.25f+.75f*region+(.15f*s(200,480,yy));
    float M=.87f/(1+(scale-1)*min(1.f,.31f+depth*.7f));
    float U=(xx+pan*depth)*M+835.5f,V=(yy-tilt*(.37f+.63f*depth))*M+470;
    float h=mountain.sample(U,V);
    float f=fogv*(.48f+.11f*abs(xx/960))*(.85f+.15f*s(280,670,y));
    float m=sat((h*1.19f+.066f*s(.004f,.12f,h))*(1-.52f*f));
    m*=fade*(1-.8f*clouds);
    float emerge=s(.025f,.44f,a);
    if(a<.999f)emerge=s(-.26f,.21f,a-.55f+.16f*noise(x,y*1.3f)+.31f*(yy/540)-.1f*abs(xx/960.f));
    c=mix(c,C{17,17,16},m*emerge);
    c=mix(c,C{254,250,239},fogv*(.13f+.15f*clouds)*sky);
   }
   if(fluid){
    float q=.50f+.38f*s(1.29,1.87,t)-.13f*s(1.87,2.86,t);
    float fx=xx*q+832,fy=(y-596)*q*1.12f+516;
    float k=im.sample(fx,fy);
    float k2=im.sample(fx*.68f+293,fy*.8f+89);
    float k3=im.sample(1620-fx*.95f,890-fy*.77f);
    float stain=sat(k*.87f+k2*.38f*s(1.23f,2.31f,t)+k3*.16f*s(1.44f,2.07f,t));
    float al=imfade;
    if(t>1.88f)al=s(1.18f,.12f,settle*1.24f+.29f*noise(x*.86f,y*.95f)-.24f*yy/540);
    c=mix(c,C{12,11,10},sat(stain*al));
   }
   F(i,j)=c;
  }
 }
}
void droplet(Frame& f,V p,float rx,float ry,float warp,float al){
 if(rx<.01||ry<.01)return;
 for(int j=max(0,int((p.y-ry)*K));j<=min(H-1,int((p.y+ry)*K));j++){
  float y=((j+.5f)*IK-p.y)/ry;
  float w=rx*max(.01f,(1+warp*y)*sqrtf(sat(1-y*y)));
  for(int i=max(0,int((p.x-w-1)*K));i<=min(W-1,int((p.x+w+1)*K));i++){
   float x=((i+.5)*IK-p.x)/w;
   float u=x*sqrtf(sat(1-y*y)),z=sqrtf(sat(1-u*u-y*y));
   float rho=sq(u)+sq(y);
   C c=C{10,9,8}+C{27,25,23}*(.21f+.76f*bell((u+.36f)*2)*bell((y+.5f)*2));
   c=c+C{224,194,143}*(.78f*bell((rho-.86f)*16)*s(.51,.93,u-.28f*y));
   c=c+C{253,242,219}*(.75f*bell((rho-.62f)*12)*bell((u+.43f)*3)*s(-.32,-.61,y)+.99f*bell((u+.53f)*15)*bell((y+.41f)*30));
   c=c+C{159,128,81}*(.6f*bell((z-.29f)*14)*s(.2,.92,y));
   C &P=f(i,j);P=mix(P,c,al*sat((1-abs(x))*w*K+.5f));
  }
 }
}
void macro(Frame& f){
 float t=f.t,impact=.72,now=t-impact;
 if(t>1.84)return;
 V c{960,596};
 if(t<.756f){
  float y=-93+626*sq(t/.72f);float rad=52+5*s(.24,.72,t);
  float bounce=s(.70,.755,t);float ry=65+17*t-bounce*45;
  float a=s(0,.12,t)*(1-s(.716,.756,t));
  f.glow(c,242-80*t,32-14*t,black,.26f*s(.20,.74,t),false);
  f.glow({960,596+(596-y)*.19f},rad*1.7,48,black,s(.15,.74,t)*.55,false);
  droplet(f,{960,y},rad+52*bounce,ry,.15+.15f*s(.2,.7,t),a);
  droplet(f,{960,y-ry-32-85*t},8.0f*s(.19,.4,t),15,.2f,a);
 }
 if(now<-.04)return;
 float q=max(0.f,now),a=1-s(.52,1.12,q);
 float R=1110*(1-expf(-2.0f*q)),D=.207f;
 for(int j=max(0,int((c.y-252)*K));j<min(H,int((c.y+252)*K));j++)for(int i=0;i<W;i++){
  float x=(i+.5f)*IK-960,y=((j+.5f)*IK-c.y)/D,r=rad(x,y);
  if(r>R+180)continue;
  float rt=r-R+noise(x*1.7f,y*1.63f)*3.2f;
  float m=bell((rt-2)/3.7)+.48f*bell((rt+12)/8)+.38f*bell((rt-64)/6)+.26f*bell((rt-102)/4);
  float h=bell((rt+78)/139)*(.13+.17f*cosf(.112f*rt-.00009f*rt*rt));
  C &p=f(i,j);p=mix(p,black,sat((m*.68f+h+.09f*bell(rt/160))*a)*s(-.035,.035,now));p=p+26*a*bell((rt-13)/8);
 }
 if(now<=0)return;
 float u=sat(q/.51f),radius=44+272*(1-expf(-q*5.3)),height=183*powf(sinf(PI*u),.83f)*(1-u*.37f);
 float opacity=1-s(.291,.56,q);
 if(opacity>.001){
 for(int layer=0;layer<2;layer++){
  if(layer==1){
   f.glow(c,radius*1.37f,radius*.321f,C{12,11,10},opacity,false);
   f.dot(c,radius*.91f,C{12,11,10},opacity,.23f);
   float jh=s(.1,.31,q)*(1-s(.29,.5,q));
   f.stroke([&](float v){return c+V{12*sinf(v*3),-110*v*jh};},22,46,6,black,opacity*jh);
   droplet(f,c+V{0,-144*jh},13,24,.05,opacity*jh);
  }
  V prevT,prevB;
  for(int i=0;i<=520;i++){
   float th=PI*i/520+PI*(layer==0);
   float ripple=.52f+.21f*sinf(9*th+1)+.19f*sinf(15*th+.3)+.08f*sinf(27*th+.04)+.05f*sinf(51*th);
   float h=height*(.43f+sq(ripple)*.78f+.045f*sinf(th*14+q*13));
   V d{cosf(th),.236f*sinf(th)};
   V T=c+d*(radius*.876f+h*.54f)-V{0,h},B=c+d*(radius*.89f);
   if(i>0){
    auto fill=[&](C& p,V tex){float k=tex.y,w=bell((k-.84f)*19);float strand=.55f+.38f*sinf(th*21+5*k+2*sinf(th*42))+.065f*sinf(th*53+25*k);
      float a=opacity*(1-.43f*strand*s(.0f,.85f,k));
      C col=C{10,9,8}+sq(strand)*18+79*w*strand;
      col=col+C{69,55,28}*(bell((k-.955f)*41)*sq(.47f+.52f*cosf(th*23)));
      p=mix(p,col,a);};
    f.triangle(B,T,prevT,{0,0},{0,1},{0,1},fill);f.triangle(B,prevT,prevB,{0,0},{0,1},{0,0},fill);
    f.line(prevT,T,2.26f,2.26f,ink,opacity);
    if((i%6)==0&&ripple>.76f) f.dot(T,3.04f,C{14,13,9},opacity,1.18f);
    if(ripple>.69)f.line(prevT+V{0,2},T+V{0,2},.68,.68,light,opacity*.63);
   }
   prevT=T;prevB=B;
  }
 }
 }
 for(int i=0;i<188;i++){
  float u=q-.105f*rn(i,4),theta=TW*rn(i,9),h=223+rn(i,3)*1050,v=175+rn(i,1)*1130;
  if(u<0)continue;
  float y=u*(h-1430*u);if(y<0)continue;
  V p=c+V{cosf(theta),.246f*sinf(theta)}*(61+v*u)-V{0,y};
  float rad=.65f+powf(rn(i,5),4)*8;
  droplet(f,p,rad,rad*(1+abs(h-2860*u)/2910),.10,s(0,.076,u)*(1-s(.28,.74,u)));
 }
}
void spray(Frame& f){
 float t=f.t;if(t<1.21f||t>3.52f)return;
 for(int i=0;i<6200;i++){
  float x=rn(i,2)*1920,y=rn(i,3)*1080;float m=mountain.sample(x*.87f,y*.87f);
  float v=s(1.23f,3.08f,t-.26f*rn(i,4));
  float a=s(1.3f,1.84f,t)*(1-s(2.39f,3.45f,t))*(.31f+.69f*m);
  V d={x-960,y-596};
  V p=V{960,596}+d.rot(.85f*(1-v)+.29f*sn(i,9)*sinf(PI*v))*(.07f+.93f*v);
  p=p+V{sn(i,10)*140,sn(i,11)*173}*sinf(PI*v);
  float R=(.46+sq(sq(rn(i,1)))*3.6f)*(.46+.90*m);
  f.dot(p,R,i%73==0?ochre:black,a);
 }
}

