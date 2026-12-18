struct View{
 float t,k,zoom,angle,roar,yaw,nod,evade,hair;
 V center;
 View(float time){
  t=time;
  float q=max(0.f,t-8.42f);
  roar=s(10.37f,11.56f,t)-.13f*s(11.68,12.19,t);
  evade=s(12.03,12.73,t);
  zoom=.124f+.059f*q+.042f*q*q+.534f*s(10.50,11.92,t)+.336f*s(11.95,12.34,t)+2.42f*evade;
  k=s(8.52,11.5,t);
  nod=.045f*sinf(5*q)-.21f*roar+.13f*s(11.53,12.16,t);
  yaw=.18f*sinf(3*q)*(1-.84f*k)-.23f*evade;
  angle=.13f*sinf(3.6f*q+.51f)*(1-.7f*k)-.19f*evade;
  hair=s(8.8,11.5,t)+.14f*sin(t*12.5);
  float tx=-350*s(12.03,12.4,t)-2560*s(12.41,12.82,t),ty=205*s(12.03,12.43,t)+1094*s(12.32,12.64,t);
  center={960+88*(1-.84f*k)*sinf(q*2.83f)+tx,533+39*sinf(4*q)*(1-.58f*k)+ty-31*s(10.52,11.53,t)+47*s(11.52,12.17,t)};
 }
 V project(V v)const{
  float x=v.x-626,y=v.y-594,u=abs(x),sign=x>0?1.f:-1.f;
  float muzzle=bell(u/182)*bell((y-59)/162);
  float head=bell(u/334)*bell((y+52)/355);
  float beard=s(888,1170,v.y);
  float mane=s(289,607,u)*s(280,459,v.y)+s(207,45,v.y)*s(240,120,u);
  float lower=s(760,908,v.y)*s(280,138,u);
  float antler=s(421,287,v.y)*s(105,282,u);
  float lift=1-roar;
  y-=lower*(114*lift-13*roar);
  x+=sign*lower*(9*roar);
  float z=116.f*head+131.f*muzzle-75.f*antler-111*mane+37*lower;
  float n=(v.y*.015f+abs(v.x-630)*.007f);
  int f=clamp(int(t*60+.4f),0,1199);
  float fall=wind[f][sign>0?1:3][int(sat(mane+beard)*63)];
  x+=mane*sign*(17*sinf(t*10+n)+27*hair+11*cosf(t*13+.016f*y)+fall*153);
  y+=mane*(23*sinf(10*t+.017f*x+n)+10*hair*cosf(t*17+.026f*y));
  x+=beard*30*sinf(.017f*y-9*t);
  y+=beard*(8*cosf(.021f*x-12*t)-60*lift);
  float persp=1200.f/(1200.f-z*(.27f+.21f*k));
  return center+V{x+yaw*z,y+nod*z}.rot(angle)*(persp*zoom);
 }
};
void coil(Frame& f,const View& v){
 if(f.t>12.52f)return;
 Spine spine;float a=s(8.42,9.38,f.t)*(1-s(12.14,12.5,f.t));
 float z0=430/max(.118f,v.zoom);
 float pitch=clamp(55*v.zoom,13.f,65.f);
 for(int i=0;i<=296;i++){
  float q=i/296.f;
  float theta=(f.t-9)*-2.31f+q*12.25f+1.1f;
  float z=q*1973;
  float rr=1530*(.85f+.095f*sinf(2.14f*theta+.26f*f.t))*(1-expf(-q*14));
  float x=rr*(cosf(theta)+.066f*sinf(2*theta)),y=rr*(.69f*sinf(theta)-.203f*cosf(2.11f*theta+.55f));
  float dep=610.f/(z0+z);
  V p=v.center+V{x,y}.rot(.29f*sinf(f.t*2.2f))*dep;
  float r=dep*142*(.88f+.19f*sinf(q*12-4*f.t))*(1-s(.57,1.03,q));
  spine.push_back({p,{},{},r,-.20f*z,(1-s(.18,.72,q))*(.90f-.32f*q),0,.47f*sinf(q*15-f.t*4)});
 }
 orient(spine,pitch);
 trail(f,spine,f.t,a*.46,1);
 tube(f,spine,pitch,.93f,a,f.t,1);
}
void blast(Frame &f,const View& v){
 float t=f.t;
 float rise=s(9.14,10.73,t),thrust=s(11.15,11.79,t);
 for(int i=0;i<1910;i++){
  float r=fr(rn(i,2)+t*(.18f+.24f*rn(i,4))+.42*thrust);
  float a=TW*rn(i,3)+.16f*sin(t*2.4f+i);
  float aa=rise*s(0,.4,r)*(1-s(.87f,1,r));
  V d=dir(a);
  float z=109+sq(r)*1510;
  V p=v.center+d*z;
  float R=(.55f+sq(sq(rn(i,10)))*7.8f)*sq(r);
  f.line(p,p-d*(R*(1.1f+7*bell((t-11.51f)/.26f))),R,.1f,i%4==1?gold:black,aa*(.29f+.64f*rn(i,9)));
 }
}
void eyes(Frame& f,const View &v,bool soft){
 for(int sign:{-1,1}){
  V eye=v.project({626+sign*153.f,529});
  float b=(soft?.95f:.52f+.75f*v.roar+.055f*sinf(v.t*16)),q=v.zoom;
  if(soft){
   b*=s(8.47f,8.92f,v.t)*(1-s(9.06,9.81,v.t));
   f.glow(eye,132*q+6,62*q+2,C{221,124,18},b*.85f,false);
   f.glow(eye,44*q+3,22*q+3,C{255,226,94},b,false);
  }else{
   f.glow(eye,175*q,110*q,C{237,105,6},b*.23f);
   f.glow(eye,61*q,32*q,C{255,136,9},b*.45f);
   f.glow(eye+V{sign*11*q,-.8f*q},21*q,14*q,C{255,228,114},b*.70);
  }
 }
}
void charge(Frame& f){
 float t=f.t;if(t>=12.79)return;
 View v(t);coil(f,v);blast(f,v);
 float z=v.zoom;
 for(int sign:{-1,1}){
  for(int i=0;i<27;i++){
   float start=.67f+rn(i,2)*2.4f,phase=sn(i,3)*TW,len=145+rn(i,4)*423;
   V root=v.project({626+sign*303*sinf(start),583+339*cosf(start)});
   f.stroke([&](float q){
     float aa=phase+q*6+t*(5.5f+.3f*rn(i));
     V d=V{sign*sinf(start),cosf(start)};
     float wave=(.07f+.12f*q)*sin(aa);
     return root+(d.rot(wave)*(len*q)+V{0.f,59*sinf(3.4f*q+phase+5*t)*q})*z;
   },60,(2.1f+5.2f*rn(i,5))*z,.06f,i%9==0?ochre:C{31,29,24},.26f+.53f*rn(i,9));
  }
 }
 f.mesh(front,[&](V a){return v.project(a);},88,96,z,1,1,778+701*sin(t*4.1f));
 for(int sign:{-1,1}){
  V root=v.project({626+sign*139.f,672});
  auto whisker=[&](float u){
   V a=bez({0,0},{398,-155},{696,500},{1082,-33},u);
   float b=wind[f.fi][sign==1?0:3][int(63*u)];
   float wave=u*(110*sin(t*6.2f-9*u+.7f*sign)+121*sin(t*4.3f-6*u+.2f*sign)+940*b);
   a.y+=wave-245*v.roar*u;a.x+=sin(6*t-u*8)*u*69;
   return root+V{a.x*sign,a.y}.rot(v.angle)*z;
  };
  threadGold(f,whisker,5.1f*z,1);
  V second=v.project({626+sign*187.f,700});
  threadGold(f,[&](float u){
   V a=bez({0,0},{299,249},{603,-70},{880,378},u);
   a.y+=u*(84*sinf(6*t-u*8+sign)+360*wind[f.fi][sign==1?1:2][int(63*u)]);
   return second+V{a.x*sign,a.y}.rot(v.angle)*z;
  },3.3f*z,.92f);
 }
 eyes(f,v,false);
}
void streak(Frame &f,V movement){
 if(movement.len()<1)return;
 Map<C> copy;copy.w=W;copy.h=H;copy.arr=f.arr;
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  C sum=f(i,j);
  for(int k=-3;k<=3;k++)if(k)sum=sum+copy.sample(i+movement.x*K*k*.167f,j+movement.y*K*k*.167f);
  f(i,j)=sum*(1.f/7);
 }
}
void passage(Frame& f){
 float t=f.t,u=t-12.55f,q=s(12.52,12.92,t),end=s(13.41,13.81,t);
 if(t<12.90)streak(f,V{36,-14}*(s(12.19,12.59,t)*(1-s(12.66,12.9,t))));
 if(t<12.525f)return;
 float flow=11*u+3.3f*u*u;
 float x0=960+185*sinf(5*u),y0=540+190*cosf(5*u);
 float angle=-.40f+.32f*sinf(4*u);
 float co=cosf(angle),si=sinf(angle);
 float z=995-308*s(12.85,13.66,t)+113*cosf(6*u);
 float open=1-s(13.76,14.18,t);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  float x=(i+.5f)*IK,y=(j+.5f)*IK;
  float dx=x-x0,dy=y-y0,along=dx*co+dy*si,L=-dx*si+dy*co;
  float h=(L+103*sinf(.00192f*along+u*5))/z;
  float nn=noise(along*.3f+210*u,L*1.54f)+.28f*noise(along*.68f,L*6.81f);
  float wipe=s(-.12f,.18f,1.47f*q-1.22f+.96f*x/1920+.18f*nn+.12f*dy/1080);
  C &P=f(i,j);
  if(t<13.86f&&wipe>.001f&&abs(h)<1.05f){
   float hd=clamp(h,-.9999f,.9999f);
   float curve=sqrtf(1-hd*hd);
   float pitch=1.f/(z*.28f);
   float U=along*pitch+flow+.63f*curve+.116f*sinf(4*h-6*u);
   float V=asinf(hd)*1.91f+.85f*u+.13f*sinf(3.18f*u+along*.004f);
   float key=bell((h+.32f+.18f*sin(6*u))*3.8f);
   float S=1.78f*bell((U-flow-5.3f*sinf(u*8)+.89f*V)*.79f)*(.11f+.89f*key);
   float spec=.54f+.77f*curve+.42f*key-.13f*hd+.18f*nn;
   float delta=.0135f+.005f*u;
   C col=scaleInk(U,V,0,spec,S,1);
   col=col+scaleInk(U+delta,V,0,spec,S,1)+scaleInk(U-delta,V,0,spec,S,1);
   col=col+scaleInk(U+delta*2,V,0,spec,S,1)+scaleInk(U-delta*2,V,0,spec,S,1);
   col=col*.2f+C{30,21,9}*(S*key);
   float al=wipe*s(1.014,.985,abs(h)+.015*nn);
   P=mix(P,col,al);
  }
  float lead=1.78*end-1.39f+.98f*x/1920+.19f*nn+.00025f*dy;
  float trail=1.93f*open-1.41f+.94f*(1-x/1920)+.17f*nn+.00029f*dy;
  float mask=s(-.12,.03,lead)*s(-.11,.05,trail);
  if(mask>0)P=mix(P,black+(noise(x+u*320,y*7)*6+nn*6-5),mask);
 }
 if(u>0&&t<13.79){
  for(int i=0;i<120;i++){
   float x=fr(rn(i,1)-u*(1.2f+rn(i,3)*2.9f))*2420-350,y=rn(i,2)*1500-210;
   V a{x,y+sinf(u*4)*232-x*.18f};
   float r=.5f+sq(rn(i,4))*2.6f;
   f.line(a,a+V{co,si}*(r*33),r,.1f,i%3==1?black:light,rn(i,5)*q*(1-end)*.51f);
  }
 }
}

