// Lantern flight over a canal. The same geometry is projected for every aspect ratio.
void festivalLantern(Mesh &m,Pose p,float dye, int red=0xed362b){
 Pen silk(red,dye,SILK),gold(0xffbd44,dye,LIT),ink(0x572439,dye);
 float s=len(p.x);
 auto rim=[&](float a,float h){
  float r=.515f*sqrtf(max(.1f,1.f-.794f*h*h));
  return p.pt(radial(a)*r+Y*(h*.478f));
 };
 for(int j=0;j<14;j++){
  float a=j*tau/14,b=(j+1)*tau/14;
  for(int k=0;k<10;k++){
   float h=k*.2f-1;
   V x=rim(a,h),z=rim(a,h+.2f);
   m.quad(x,rim(b,h),rim(b,h+.2f),z,Pen(mix(silk.rgb,col(0xffb32e),.51f*bell((h+.19f)*1.8f)),dye,LIT));
   m.rod(x,z,s*.008f,j%2?gold:ink,4);
  }
 }
 for(int i:{-1,1}){
  V q=p.p+p.y*(i*.49f);
  m.frustum(q-p.y*.053f,q+p.y*.053f,s*.257f,s*.257f,ink,14);
  m.ring(q,p.x*.26f,p.z*.26f,.015f*s,gold,14);
 }
 m.ball(p.p-p.y*.566f,s*.066f,gold,5);
 m.frustum(p.p-p.y*.627f,p.p-p.y*1.03f,s*.034f,s*.084f,silk,7);
}
void pavilion(Mesh&m,Pose p,int floors){
 Pen wood=0x973e2c,brass=0xf7b257,roof=0x15425e,wall=0xffedbf;
 float sc=len(p.x);
 for(int k=0;k<floors;k++){
  float a=1.f-.102f*k,y=k*1.65f;
  V o=p.p+p.y*y,x=p.x*a,z=p.z*a;
  m.block(o+p.y*.72f,x*1.39f,p.y*.72f,z*1.39f,wall);
  m.block(o+p.y*.19f,x*1.52f,p.y*.16f,z*1.52f,wood);
  for(int i:{-1,1}){
   for(int j=-2;j<=2;j++){
    V loc=o+x*(j*.61f)+z*1.412f*i;
    m.block(loc+p.y*.831f,x*.224f,p.y*.331f,z*.024f,Pen(0xffb439,0,GLOW));
    m.block(loc+p.y*.831f,x*.017f,p.y*.332f,z*.034f,wood);
    m.block(loc+p.y*.831f,x*.234f,p.y*.03f,z*.033f,wood);
    m.block(o+z*(j*.61f)+x*(1.407f*i)+p.y*.831f,x*.024f,p.y*.331f,z*.226f,Pen(0xffac34,0,GLOW));
   }
   for(int j:{-1,1}){
    V q=o+x*1.41f*i+z*1.41f*j;
    m.rod(q,q+p.y*1.47f,sc*a*.092f,wood,7);
   }
  }
  for(int i=0;i<4;i++){
   Pose b=p.turn(Y,i*PI*.5f);
   V c=o+p.y*1.26f;
   auto edge=[&](float v,float lift){
    return c+(b.z+b.x*v)*a*(2.09f-1.12f*lift)+p.y*(.383f*pow2(v*v)*(1-lift)+.68f*lift);
   };
   for(int j=0;j<20;j++){
    float u=-1+j*.1f;
    V l=edge(u,0),r=edge(u+.1f,0);
    m.quad(l,r,edge(u+.1f,1),edge(u,1),roof.shade(j%2?.91f:1.13f));
    m.rod(l,r,sc*.037f,brass,4);
   }
   if(k==floors-1)m.tri(edge(-1,1),edge(1,1),c+p.y*1.59f,roof);
  }
 }
 V t=p.p+p.y*(1.65f*floors+1.14f);
 m.rod(t,t+p.y*1.2f,.036f*sc,wood);m.ball(t+p.y*.62f,.18f*sc,brass,6);
}
void festivalSet(Mesh&m,int seed){
 Rand r(seed);alps(m,seed,true);
 m.plane(Z*16,X*45,Z*128,Pen(0xffffff,0,WATER));
 for(int s:{-1,1}){
  m.box(X*(s*15.7f)+Z*21,V{17.5f,1.83f,133.f},0xb5836a);
  for(int j=0;j<19;j++){
   float z=j*5.39f-30;
   V q=X*(s*7.f)+Z*z+Y*.89f;
   m.box(q+Y*.15f,V{.45,.44,5.4},0xc3a98d);
   m.rod(q,q+Y*1.51f,.092,0x533b4a);
   m.rod(q+Y*1.29f,q+Y*1.29f+Z*5.4f,.055,0x6a3b36);
   m.ball(q+Y*1.54f,.113,0xfba833);
   if(j%2==0)blossomTree(m,q+X*(s*1.78f),r(4,6.5),j%4?0xea5475:0xffa576,r);
   if(j%2)pavilion(m,Pose{q+X*s*6.4f}.scl(r(1.87,2.31)),1+r.pick(2));
  }
 }
 m.box(Z*55,V{52,2,15},0x987975);
 pavilion(m,Pose{V{0,1,55}}.turn(Y,.17f).scl(2.32f),5);
 archedBridge(m,6,1.f);archedBridge(m,38,1.f);
}
void riverFlight(Mesh&m,Frame&F,int seed,float u){
 float t=F.t, lift=ease(.27f,.83f,u),travel=u+.033f*sinf(tau*(u-.11f));
 V camera=V{1.03f*sinf(6.1f*u),1.64f+7.3f*lift+.17f*sinf(t*1.4f),-27.f+54.f*travel};
 F.camera(camera,camera+Z+Y*(.081f+.244f*bell((u-.53f)/.184f))-.037f*camera.x*X,
          1.83f+.15f*ease(.64f,1,u),.059f*sinf(u*tau));
 F.u.sun=q4(norm(Z+Y*.469f+.14f*X),1);
 F.u.atm=Q{219,0,.113f+.54f*lift,0};
 F.u.params.x=ease(.18f,.61f,u);
 F.u.ctl.z=1;
 F.u.params.y=camera.z-15.f+148*ease(.087f,.843f,u);
 // Place the red lantern at a fixed world depth and let the breeze move it over the water.
 V hero=F.screen(.188f*sinf(u*9.66f)-.055f+.69f*ease(.62f,.99f,u),-.133f+.22f*sinf(u*4.76f)+.84f*ease(.735f,.995f,u),4.65f+2.07f*lift);
 Pose pose=Pose{hero}.turn(Z,.132f*sinf(t*1.49f)).turn(Y,t*.46f).scl(1.32f);
 festivalLantern(m,pose,1);
 Rand r(seed+102);
 for(int j=0;j<99;j++){
  float x=r(2.68f,24.f)*(j%2?1:-1);
  float phase=r(0,6.28),y=r(2.52,26.23),z=r(-10,74);
  float w=r(.37,1.55);
  V p=V{x+.81f*sinf(t*.89f+phase),y+5.16f*u+.34f*sinf(t*1.4f+phase),z+.47f*t};
  w*=ease(1.45,4.04,dot3(F.fw,p-camera));
  if(w>.01)festivalLantern(m,Pose{p}.turn(Z,.19f*sinf(t+phase)).scl(w),0,j%3?0xfb4d20:0xffb227);
 }
 for(int j=0;j<19;j++){
  float x=r(-5.82,5.82),z=r(-10,43);
  V p=V{x,.11f+.043f*sinf(t*2.51f+j),z};
  for(int k=0;k<7;k++){
   float a=k*tau/7;
   V d=radial(a),h=radial(a+PI*.5);
   m.tri(p-h*.113f,p+h*.113f,p+d*.51f+Y*.183f,Pen(0xff82a1));
  }
  m.ball(p+Y*.14f,.136f,Pen(0xffda47,0,GLOW));
 }
 burst(m,F,hero,.94f*(u-.204f)*7.5f,2.11f,seed,0,139);
 glints(m,F,hero+Z*9,V{11,7,14},362,seed,.92f*ease(.12,.45,u));
 petals(m,F,117,1.6,seed+25,ease(.46,.79,u));
}
