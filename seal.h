struct Pen{
 float t,w;V p;
};
Map<float> when;
void calligraphy(){
 vector<Pen> tips;
 auto st=[&](float start,float end,float w,vector<V> pts){
  float L=0;for(int i=1;i<pts.size();i++)L+=(pts[i]-pts[i-1]).len();float progress=0;
  for(int i=1;i<pts.size();i++){
   float d=(pts[i]-pts[i-1]).len();
   int N=ceilf(d/4.f);
   for(int j=0;j<=N;j++){
    float u=float(j)/N,v=(progress+u*d)/L;
    tips.push_back({mix(start,end,v),w,mix(pts[i-1],pts[i],u)});
   } progress+=d;
  }
 };
 st(0,.048,41,{{476,251},{503,303},{519,384}});
 st(.049,.125,35,{{519,304},{607,253},{671,246},{723,261},{741,286},{702,357}});
 st(.126,.16,28,{{567,301},{576,337}});
 st(.16,.18,26,{{660,298},{620,333}});
 st(.18,.223,18,{{552,375},{627,346},{681,351}});
 st(.223,.265,19,{{546,410},{624,381},{661,389}});
 st(.266,.299,22,{{617,277},{611,421}});
 st(.299,.343,22,{{505,450},{620,409},{688,400}});
 st(.343,.38,33,{{470,460},{422,504},{411,559}});
 st(.38,.409,22,{{517,488},{537,502}});
 st(.409,.444,31,{{570,467},{618,494}});
 st(.444,.519,35,{{640,453},{711,444},{759,447},{810,489}});
 st(.52,.556,24,{{530,565},{615,541},{681,512}});
 st(.556,.593,29,{{616,515},{591,594}});
 st(.593,.698,40,{{481,623},{581,596},{683,578},{736,581},{780,610}});
 st(.743,.821,43,{{424,828},{510,792},{592,771},{682,748},{741,736}});
 st(.821,.945,44,{{549,654},{598,691},{567,794},{508,924},{410,1008},{313,1048}});
 st(.945,1.122,41,{{593,805},{578,938},{601,996},{663,1010},{776,989},{796,969},{766,902},{775,810}});
 st(1.127,1.205,26,{{687,841},{635,902},{543,953},{397,1013}});
 st(1.21,1.26,29,{{649,679},{697,693},{725,726}});
 when.size(1254,1254);
 #pragma omp parallel for num_threads(8)
 for(int y=0;y<1254;y++)for(int x=0;x<1254;x++){
  V b{float(x),float(y)};
  if(x>836&&x<930&&y>881&&y<975){when(x,y)=8;continue;}
  float r=(b-V{626,627}).len();
  bool character=(r<444||(y>742&&y<1054&&x>339&&x<824&&r<465))&&y>207;
  if(!character){when(x,y)=-1;continue;}
  if(title.mip[0](x,y).a<.001){when(x,y)=0;continue;}
  float dist=1e9,t=0;
  for(auto &p:tips){
   V q=p.p-b;float d=q.dot(q)/sq(p.w);
   float key=d+.45f*p.t;
   if(key<dist){dist=key;t=p.t+min(.032f,.011f*d);}
  }
  when(x,y)=.974f*t+.007f*noise(x*6.7f,y*5.1f);
 }
}
void extra(){prepareScales();solveHair();calligraphy();}
float titleScale(float t){return .78f+.073f*(1-s(14.29,16.97,t))-.013f*s(16.83,18.35,t);}
void ring(Frame &f){
 float t=f.t;
 if(t<14.22)return;
 float z=titleScale(t);
 float angle=loopAngle(t)-1.77f*(1-s(15.45,16.82,t))+.43f*s(16.34,16.95,t);
 float reveal=angle-2.555f;
 float flo=s(14.34,14.81,t);
 int l=max(0,int((960-627*z)*K)),r=min(W,int((960+627*z)*K));
 for(int j=0;j<H;j++){
  float y=((j+.5)*IK-540)/z+626;
  if(y<0||y>1252)continue;
  for(int i=l;i<r;i++){
   float x=((i+.5)*IK-960)/z+626;
   if(x<0||x>1252)continue;
   int xx=int(x+.5f),yy=int(y+.5f);
   if(when(xx,yy)>=-.1f)continue;
   Texel tex=title.mip[0].sample(x,y); if(tex.a<.001f)continue;
   float a=1;
   if(t<16.92f){
    float ang=atan2f(y-626,x-626)-2.555f;
    if(ang<0)ang+=TW;
    float n=noise(x*2.8f,y*2.9f);
    float d=reveal-ang;
    a=s(-.06,.17,d+.10f*n)*flo;
   }
   C &p=f(i,j);p=p*(1-tex.a*a)+tex.c*a;
  }
 }
}
void finishTitle(Frame& f){
 float t=f.t;
 if(t<14.21)return;
 for(int i=0;i<2440;i++){
  float theta=rn(i,4)*TW+2.555f;
  float since=t-(14.56f+(theta-2.55f)*.344f);
  if(since<0)continue;
  float a=s(0,.10,since)*(1-s(.12,1.35f,since))*(1-s(16.8,18.47,t));
  if(a<=0)continue;
  float r=423+sn(i,9)*53+since*rn(i)*223;
  V p=center+dir(theta+since*rn(i,10)*.8f)*r+V{-66*since,since*since*73}*rn(i,6);
  f.dot(p,.4f+powf(rn(i,5),6)*3.21f,i%8==0&&t<16.32?ochre:black,a*(.3f+.59f*rn(i,8)));
 }
 if(t<16.91f)return;
 float z=titleScale(t),T=t-16.935f;
 float stamp=s(18.277,18.377,t);
 for(int j=0;j<H;j++){
  float y=((j+.5)*IK-540)/z+626;
  if(y<190||y>1100)continue;
  for(int i=int((960-510*z)*K);i<int((960+450*z)*K);i++){
   float x=((i+.5)*IK-960)/z+626;
   float tim=when(int(x+.5),int(y+.5));
   if(tim<-.01f||tim>3.f)continue;
   Texel tex=title.mip[0].sample(x,y);
   float a=s(tim-.005f,tim+.020f,T);
   C &p=f(i,j);
   p=p*(1-tex.a*a)+tex.c*(a*(1-.27f*bell((T-tim)*18)));
  }
 }
 if(stamp>0){
  float scale=z*(1+.41f*(1-stamp)+.057f*bell((18.391f-t)*40));
  V p0=center+V{257,303}*z;
  p0.y-=(1-stamp)*39;
  for(int j=max(0,int((p0.y-47)*K));j<min(H,int((p0.y+47)*K));j++)for(int i=int((p0.x-47)*K);i<int((p0.x+47)*K);i++){
   float x=((i+.5)*IK-p0.x)/scale+883,y=((j+.5)*IK-p0.y)/scale+929;
   if(x<837||x>930||y<881||y>977)continue;
   Texel tex=title.mip[0].sample(x,y);
   C &p=f(i,j);p=p*(1-stamp*tex.a)+tex.c*C{1.21f,1.06f,1.04f}*stamp;
  }
 }
}

