#include "山谷.hpp"
#include "笔触.hpp"
#include "花园.hpp"
#include "冬天.hpp"
#include "画画的孩子.hpp"
#include "春天.hpp"
#include "纸鹤.hpp"
#include "花田.hpp"
#include "海洋.hpp"
#include "星球.hpp"

void buildSet(Mesh& m,int s){if(s==0)city(m);else if(s==1)ruins(m);else if(s==4)strait(m);else if(s==5)return;else grassland(m,s==3);}
void descent(Mesh&m,Frame&F){
 float t=F.t;
 float v=t/3.57f;
 float dec=1.f-powf(v,1.57f);
 float y=6.f+dec*146.f;
 float z=-38.f-31.f*ease(.14,1.12,v);
 float angle=(.93f*PI*.5f)*(1.f-ease(.04,1.15,v))+.106f;
 // Meet the next lens at the river, including its roll and tracking speed.
 float land=ease(2.83,3.57,t),dt=t-3.57f;
 float y2=5.23f+10.2f*pow2(ease(3.7,-.89,dt));
 angle=mix(angle,atanf(.33f),land);
 V fw=Z*cosf(angle)-Y*sinf(angle);
 V eye=mix(V{3.2f*sinf(v*4.5f),y,z},V{1.3f*sinf(dt*1.423f),y2,-73.f+13.6f*dt},land);
 F.camera(eye,eye+fw,mix(1.94f-.41f*v,1.59f,land),mix(.55f*dec-.14f*sinf(v*5.8),-.333f*ease(2.42,-.16,dt),land));
 F.u.atm.x=266;
 V q=F.screen(mix(-1.26f,0.f,ease(-.12,1.13,t))+.11f*sinf(t*2.2),.32*cosf(t*2.4f)*ease(3.5,1.7,t)-.044f*ease(2.7,3.57,t),mix(3.32f,11.54f,ease(-.21,2.43,t))+2.5f*ease(2.46,3.57,t));
 Pose a={q};a=a.turn(Z,-.56*ease(1.65,-.51,t)+.079f*sinf(t*2.6)).turn(X,.87*ease(2.92,-.01,t)).turn(Y,t*2.32).scl(1.33);
 // The first brush of yellow comes out of the nose, exactly on the vanishing point.
 V tip=a.pt(-Y*1.36f)-eye;
 a.p-=ease(3.11f,3.483f,t)*(F.rt*dot3(tip,F.rt)+F.up*dot3(tip,F.up));
 drop(m,a,1.34,t);
 Rand r(91);
 for(int i=0;i<45;i++){
  float offset=r(-.14,.14);
  V b=a.pt(V{r(-.38,.38),1.25f,r(-.38,.38)}),c=b+norm(Y+F.up*(1.89f*ease(2.91,.62,t)))*r(4.5,16)-Z*r(.06,.6)+X*r(-.74,.74);
  V mid=mix(b,c,.6f)+X*(.31f*sinf(t*4+offset*3)+offset);
  streak(m,b,mid,c,F.fw,r(.009,.064),Pen(i%4?warm[i%7]:cool[i%7],1),offset*120);
 }
 for(int i=0;i<170;i++){
  float x=r(-138,148),z1=r(-142,70);
  V p=V{x,r(33,127),z1};if(fabs(x)<12&&z1<-17)continue;
  float rad=r(2.7,9.1);
  for(int j=0;j<5;j++){
   V d=p+r.dir()*rad;
   m.ell(d,V{rad,rad*.71f,rad*.98f},Pen(0xefebec,0,CLOUD),5);
  }
 }
 for(int i=0;i<73;i++){
  float a=r(.0,tau),r1=r(.58,2.15),d=fract(r()+t*r(.25,.69));
  V v1=F.screen(cosf(a)*r1,sinf(a)*r1,4.f+d*3.3f),v2=v1-Y*r(.68,4.6);
  m.plane((v1+v2)*.5f,norm(cross3(v2-v1,F.fw))*.0028f,(v2-v1)*.5f,Pen(0xbbb9b2,0,LIT));
 }
 F.u.fx.x=.216f*ease(3.46,3.57,t);
 if(t>3.471f){
  F.u.ctl.z=1;F.u.atm.x=310;F.u.sun=q4(norm(Y*.278f+Z),1);
  F.u.params.x=ease(-.06f,.91f,dt);
  F.u.params.y=eye.z+19+13.3f*dt-27.f*(1-ease(3.492f,3.57f,t));
  burst(m,F,F.screen(0,.0,6.2f),dt+.061f,13.2,717,0,507);
 }
}
void sail(Mesh&m,Frame&F){
 float t=F.t,a=t-3.57f;
 float z=-73.f+13.6f*a-1.632f*pow2(max(0.f,a-6.18f));
 float y=5.23f+10.2f*pow2(ease(3.7,-.89,a))+2.48f*bell((a-5.52f)/1.12f)+6.62f*ease(6.67,9.5,a);
 float x=1.3f*sinf(a*1.423f)*ease(9.,6.9,a);
 V pos=V{x,y,z};
 float pitch=-.33f*ease(3.25,.0,a)+.062f*ease(1.15,3.36,a)-.103f*ease(7.f,9.5f,a);
 F.camera(pos,pos+Z+Y*pitch-X*x*.04f,1.59f+.48*ease(5.71,9.5,a),-.333f*ease(2.42,-.16,a)+.052*sinf(2.2*a)*ease(9.7,6.4,a));
 F.u.params.x=ease(-.06,.91,a);
 F.u.ctl.z=1;
 F.u.params.y=z+19+13.3f*a;
 F.u.atm.x=310;F.u.sun=q4(norm(Y*.278f+Z),1);
 F.u.fx.x=.218f*bell(a/.127f);
 burst(m,F,F.screen(0,.0,6.2f),a+.061f,13.2,717,0,507);
 arcs(m,F,V{-.3,0,-24},t-5.12,9.4,4401,1,11);
 garland(m,F);
 arcs(m,F,V{.55,0,-7},t-6.26,4.1,51,0,5);
 arcs(m,F,V{-3.6,0,14},t-7.58,5.4,75,0,5);
 burst(m,F,V{0,10.8,66},t-11.37,27,30,0,234);
 glints(m,F,V{0,7,21},V{9,7,62},400,52,1.47*ease(.5,1.5,a));
}
void animate(Mesh& m,Frame& f,int s){
 if(s==0){if(f.t<3.57f)descent(m,f);else sail(m,f);}
 else if(s==1)winter(m,f,f.t>73.7f);
 else if(s==2)valley(m,f);
 else if(s==3)field(m,f);else if(s==4)ocean(m,f);else orbit(m,f);
}
