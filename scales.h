const int SR=12;
Map<C> tile[6];
void prepareScales(){
 auto &a=tile[0];a.size(12*192+1,12*192+1);
 #pragma omp parallel for num_threads(7)
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  float u=(x%2304)/192.f,v=(y%2304)/192.f;
  float g=noise(x*.77f,y*.8f),gr=noise(x*4.3f,y*3.8f);
  u+=.025f*g+.0028f*gr;v+=.023f*noise(x*.9f+200,y*.94f);
  int row=0,col=0;float p=0,f=0,h=0,dist=0;
  for(int i=int(floorf(u))-1;i<int(floorf(u))+4;i++){
   row=i;float k=v-.5f*(i&1);col=int(floorf(k+.5f));p=k-col;
   float shape=sqrtf(1.f-3.64f*p*p);
   f=u-i;h=shape*1.56f-1.24f;dist=(h-f)*shape;
   if(dist>=0)break;
  }
  int idx=(row+120)%12+12*((col+120)%12);
  float wear=rn(idx,4),cr=noise(x*.33f,y*.33f);
  float rnd1=sn(x,y);
  float lobe=sat(1-abs(p)*1.94f);
  float light=sat((.35f+.65f*lobe+.40f*cr+.25f*g)*s(1.1,.05,dist));
  float line=sin((26+3*g)*atan2f(2*p,1.46+f)+.39f*cr+gr*1.2f);
  float fil=sin(103*dist+8*p+gr*5+3*g);
  float lum=7+sq(light)*45+light*(13*g+12*gr+10*line+9*fil+10*rnd1+14*wear)+4*rnd1;
  C col0=C{1,.95,.855}*lum;
  float depth=sat((1.04f+g*.52f+gr*.39f+rnd1*.27f+.74f*wear));
  float glint=.32f+.47f*wear+.28f*cr+.14f*gr+.34f*light+.13*rnd1;
  C au=mix(ochre,C{255,206,109},sat(glint*1.51f-1.04f));
  float edge=.034f+.017f*g+.012f*gr+.009f*rnd1+.020f*(1-lobe);
  float rim=s(edge+.008f,edge-.004f,dist);
  float hair=.7f*bell((dist-.087f-.019f*g)*76)*s(.32,.77,lobe)*s(.45f,1.f,glint);
  float scuff=sat((1-dist*5)*(.24f+.76f*fil))*s(.60f,.91f,cr+gr*.5f+rnd1*.4f);
  float nick=.7f*s(.05f,.0f,abs(p))*s(.28f,.13f,dist)*s(.7f,.98f,wear);
  a(x,y)=mix(col0,au*max(.35f,glint),sat((rim+hair+scuff+nick)*depth));
 }
 for(int i=1;i<6;i++){
  auto &b=tile[i-1],&a=tile[i];a.size((b.w-1)/2+1,(b.h-1)/2+1);
  for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
   int u=2*(x%(a.w-1)),v=2*(y%(a.h-1));a(x,y)=(b(u,v)+b(u+1,v)+b(u,v+1)+b(u+1,v+1))*.25f;
  }
 }
}
C scaleInk(float u,float v,int mip,float illumination,float sheen,float gilt){
 const auto &m=tile[mip];float w=(m.w-1)*(1/12.f);
 C c=m.sample((u-floorf(u/12)*12)*w,(v-floorf(v/12)*12)*w);float rim=max(0.f,c.r-c.b);
 float wash=sat(rim*.009f);
 c=mix(c,mix(black,c*.18f+8,.65f),wash*(1-gilt));
 c=c*illumination+C{1,.83,.48}*(sheen*(.97f*rim+5)*gilt);
 return c;
}
struct Joint{
 V p,D,N;float r=0,z=0,a=1,u=0,roll=0;
};
using Spine=vector<Joint>;
void orient(Spine& pts,float pitch){
 float u=0;
 for(int i=0;i<pts.size();i++){
  Joint& j=pts[i];auto& prev=pts[max(0,i-1)],&next=pts[min(int(pts.size()-1),i+1)];
  V d=(prev.p-next.p).unit();j.D=d;j.N=d.perp();
  float dl=rad((j.p-prev.p).len(),(prev.z-j.z)*.72f);u+=dl/(max(1.f,pitch));j.u=u;
 }
}
void mountClaw(Frame &f,const Joint &b,bool rear,bool far,float alpha){
 if(alpha<=.001||b.r<1)return;
 float phase=f.t*5+(rear?2.f:0)+(far?1.5f:0);
 float a=(rear?.97f:.19f)+.21f*sinf(phase)+(far?.17f:0);
 V center=b.p+b.N*(b.r*(far?.42f:.15f));
 float sca=b.r*(far?.00319f:.00398f);
 auto rig=[&](V v){
  V hand=v-V{233,165};
  float elbow=s(360,620,v.y+v.x*.25f);
  V d=V{185,204};hand=d+(hand-d).rot(elbow*(.16f*cosf(phase)+.075f*sinf(phase*2)));
  if(far)hand.x-=hand.y*.18;
  hand=hand.rot(a)*sca;
  return center+b.D*hand.x+b.N*hand.y;
 };
 f.mesh(claw,rig,20,20,sca,alpha,far?.67f:.97f,700+540*sinf(f.t*6));
}
void tube(Frame& f,Spine& pts,float pitch,float gilt,float opacity,float time,int mode){
 if(opacity<=.001||pts.size()<2)return;
 int n=pts.size()-1;
 float tt=f.t;
 auto atU=[&](float u){
  int idx=1;while(idx<n&&pts[idx].u<u)idx++;
  auto &p=pts[idx-1],&q=pts[idx];
  float k=sat((u-p.u)/max(.001f,q.u-p.u));
  Joint j=p; j.p=mix(p.p,q.p,k);j.r=mix(p.r,q.r,k);j.D=mix(p.D,q.D,k).unit();j.N=j.D.perp();j.a=mix(p.a,q.a,k);j.u=u;return j;
 };
 auto leg=[&](float u,bool rear,bool far){
  if((mode==1)||u>=pts[n].u)return;
  Joint j=atU(u);
  mountClaw(f,j,rear,far,j.a*opacity*s(.035,.68,gilt));
 };
 leg(49,true,true);leg(17.9f,false,true);
 for(int i=int(min(pts[n].u/1.19f,180.f));i>=0;i--){
  auto j=atU(i*1.19f);if(j.a<.01)continue;
  float w=j.r,h=(.56+.54f*rn(i,5))*(.89+.14f*sinf(time*7+j.u));
  float alpha=opacity*j.a;
  V root=j.p-j.N*(w*.78f);
  for(int k=0;k<5;k++){
   float u1=rn(i,k+10),l=(.74f+.9f*u1)*w;
   V tip=root-j.N*(h*w*(.5f+.5f*u1))-j.D*l;
   f.stroke([&](float v){return bez(root-j.D*((k-2)*.058f*w),root-j.N*(w*.6f),tip+j.D*(.5f*w)+j.N*(.21f*w),tip,v);},7,(k==0?.18f:.084f)*w,.14f,k==3?mix(ink,ochre,gilt):black,alpha*(k==3?.86f:.95f));
  }
 }
 const int rings=24;V lastRow[rings+1],lastUV[rings+1];
 for(int i=n;i>=0;i--){
  Joint &j=pts[i];
  float str=j.a*opacity,brightness=.79f+.17f*sinf(j.u*.29f+time*3)+.07f*cosf(j.u*.8f-time*7);
  float g=gilt*s(-.3f,1.0f,(time-4.68f)*3.1f-j.u*.061f);
  float highlight=bell((remainderf(j.u-time*14.f,35.f))/3.38f)+.41f*bell((j.u-18+8*sinf(time*3.2f))/3.2f);
  float lod=clamp(log2f(192/max(.01f,.38f*j.r*K)),0.f,5.f);int mi=int(lod);
  V row[rings+1],uv[rings+1];float ztheta=0;
  if(i<n&&i>0){ztheta=(pts[i-1].z-pts[i+1].z)/max(.001f,(pts[i+1].p-pts[i-1].p).len());ztheta=clamp(ztheta,-.58f,.58f);}
  for(int k=0;k<=rings;k++){
   float q=float(k)/rings,phi=(q-.5f)*PI,si=sinf(phi),co=cosf(phi);
   row[k]=j.p+j.N*(j.r*si)-j.D*(co*j.r*ztheta);
   uv[k]={j.u,q};
   if(k>0&&i<n&&str>.0001f){
    auto shader=[&](C& dst,V v){
     float f1=v.y,lum=1.28f-.91f*f1+.29f*bell((f1-.32f)*5);
     float shine=highlight*bell((f1-.42f)*5);
     float ay=f1*8.4f+j.roll;
     C col=scaleInk(v.x,ay,mi,lum*brightness,shine,g);
     if(mi<5&&lod-mi>.025f)col=mix(col,scaleInk(v.x,ay,mi+1,lum*brightness,shine,g),lod-mi);
     if(f1>.76f){
      float grove=fr(v.x*.85f+.34f*cosf(f1*5));
      C plate=mix(C{22,18,14},C{176,119,55},g*(.29f*grove+.53f*bell((grove-.90f)*21)));
      col=mix(col,plate,s(.76,.81,f1)*.89f);
     }
     dst=mix(dst,col,str);
    };
    f.triangle(row[k-1],row[k],lastRow[k],uv[k-1],uv[k],lastUV[k],shader);
    f.triangle(row[k-1],lastRow[k],lastRow[k-1],uv[k-1],lastUV[k],lastUV[k-1],shader);
   }
  }
  copy(row,row+rings+1,lastRow);copy(uv,uv+rings+1,lastUV);
 }
 leg(55,true,false);leg(12.0f,false,false);
}

