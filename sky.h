void crane(Frame &f,V center,float z,float a,float phase,float slope){
 V dir1{1,slope};
 auto pos=[&](float x,float y){return center+(dir1*x+dir1.perp()*y)*z;};
 auto seg=[&](V p,V q,float w,float e,C c){f.line(pos(p.x,p.y),pos(q.x,q.y),w*z,e*z,c,a);};
 C white={252,249,237};
 auto wing=[&](int h){
  float phi=phase+.16*h,m=sinf(phi),n=sinf(phi-.72f);
  V r={-3,1},el={-11.f+h*10,-19.f*m-h*3},wr={1.f+h*12,-34.f*m-h*3},tip={22.f+h*15,-33.f*m-30*n-h*5};
  V aft={12,0};
  for(int i=0;i<24;i++){
   float u=i/23.f;
   V v=bez(r,el,wr,tip,u),q=bez(aft,V{21.f+h*10,-20*m},V{32.f+h*14,tip.y*.8f},V{40.f+h*17,tip.y*.83f},u);
   if(i>13)q=q+V{3,-2.5f*n}*sinf(i*2.64f);
   seg(v,q,2.7f-u*1.6f,2.7f-u*1.78f,ink);
   if(i<21)seg(v+V{.7f,0},mix(v,q,.93f-s(.23f,.99f,u)*.65f),2.03f-u*1.1f,1.85f-u*1.1f,h>0?C{211,203,188}:white);
  }
 };
 wing(1);
 seg({7,0},{46,4},1.2,.73,ink);seg({8,1},{42,7},1.18,.5,ink);
 seg({-8,-.7},{24,3},6.2,1.4,ink);
 seg({-9,-1.1},{16,1},5.2,2.5,white);
 seg({-8,-1},{-29,-6},3,1.75,ink);seg({-29,-6},{-42,-9},1.84,2.6,ink);
 seg({-42,-9},{-61,-10},1.6,.1,ink);
 f.dot(pos(-42,-10),3.4*z,black,a,.93f);
 f.dot(pos(-42,-12.1f),2.26*z,red,a,.66f);
 wing(-1);
}
void cranes(Frame& f){
 float t=f.t;
 for(int i=6;i>=0;i--){
  float v=(t-3.035f-.093f*i)/1.61;
  if(v<-.06||v>1.12)continue;
  float x=2015-2120*v-363*(sq(v)-v);
  float y=248+sn(i,2)*98+148*sinf(v*3.6f+i*.23f)-80*v+14*sinf(11*t+i*3.2f);
  float a0=i==0?1.0:(.36f+.24f*rn(i,7));
  crane(f,{x,y},(.7f+2.35f*v*v)*a0,(1-s(4.78,5.21,t))*(i==0?.97f:.76f),9.1*t-i*2.19f,-.148f*cosf(v*3.5f)+.028f);
 }
}
