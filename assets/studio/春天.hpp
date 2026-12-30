const V base={.641f,1.275f,2.84f};
Pose shell(){return Pose{base}.turn(Z,-.167f).turn(Y,-.195f).scl(1.144f);}
V fuse(float s){
 return V{float(.41f+.451f*sinf(tau*1.51f*s-.25f)*sinf(PI*s)),.046f,mix(-1.05f,2.58f,s)};
}
// The gold point follows the same cubic as the camera and the growing stems.
float bloomProgress(float t){
 float x=sat((t-26.11f)/5.48f);
 return mix(x,ease(.0,1.,x),.52f);
}
V surfaceBrush(float t){
 float f=ease(18.44f,21.54f,t);
 float alt=-.273f+.493f*f+.060f*sinf(4.4f*t);
 float angle=3.686f+.103f*sinf(3.74f*t)+.063f*sinf(6.61f*t);
 float q=(alt+1.36f)/2.61f;
 float radius=.54f*(1-.58f*ease(.57f,.91f,q));
 return shell().pt(radial(angle)*(radius+.013f)+Y*alt);
}
void bloomPath(Mesh&m,Frame&F,float t){
 const float p=bloomProgress(t);
 Rand r(323);
 for(int i=1;i<=152;i++){
  float s=i/152.f;
  V a=fuse((i-1.f)/152),b=fuse(s);
  float lit=bell((s-p)*41)*ease(26.05f,26.16f,t);
  Pen silk(mix(col(0xe12228),col(0xffde6a),lit),ease(21.4,23.96,t+s*2.29),SILK);
  m.rod(a,b,.024f,silk,9);
  if(s<=p)m.rod(a+Y*.020f,b+Y*.020f,.011f,Pen(0xffc549,1,GLOW),5);
 }
 if(t<26.065f)return;
 // Green pigment pools along the cord and bleeds out across the rough paper.
 for(int i=0;i<211;i++){
  float s=i/211.f;
  V v=fuse(s),front=norm(fuse(s+.012)-fuse(s-.012)),right=cross3(Y,front);
  float u=r(-.28,.28),w=r(.096,.34),h=r(.022,.098),slant=r(-.85,.85);
  float f=ease(s-.008f,s+.109f,p+.011f)*ease(26.06,26.28,t);
  if(f<=.0001f)continue;
  V center=v+right*u*f;center.y=.013f+.004f*s;
  m.plane(center,(right+front*slant)*w*f,front*h,Pen(i%5?i%3?0x28ad8c:0x1a8c6e:0x106991,1,PAINT),i);
 }
 for(int i=0;i<64;i++){
  float s=(i+r(0,.814f))/69.f;
  float side=i%2?1.f:-1.f;
  V center=fuse(s),front=norm(fuse(s+.015)-fuse(s-.015)),out=side*cross3(Y,front);
  float grow=ease(s-.001f,s+.068f,p)*ease(26.09,26.45,t);
  float w=r(.067,.178),l=r(.102,.277),d=r(.136,.344);
  V v=center+out*d;v.y=.025;
  V dir=norm(V{r(-.58,.58),r(.36,.97),-1.f});
  int hue=flora[r.pick(9)];
  if(grow<.01)continue;
  V a=v+Y*l*grow+out*.054f*grow+X*(.013f*sinf(4.23f*t+i));
  V mid=mix(v,a,.47f)-out*.027f*grow;
  m.line(4,[&](float x){return bezier(v,mid,a,x);},.0053f,Pen(0x096856,1),5);
  V leaf=mid+(.079f*out+.033f*Y)*grow;
  for(int k:{-1,1})m.tri(mid-F.rt*.022f*grow,mid+F.rt*.028f*grow,mid+(leaf-mid)*k,Pen(0x69bf46,1));
  daisy(m,a,dir,X,w*grow,Pen(hue,1),i,grow,12);
 }
 if(t<32.36f){
  float power=ease(26.05,26.155,t)*ease(32.36,31.54,t);
  V q=fuse(p)+Y*.046f;
  m.ball(q,.027f*power,Pen(0xfffdcf,1,GLOW),8);
  for(int j=0;j<4;j++){
   V v=F.rt*cosf(j*.785f+t*.69f)+F.up*sinf(j*.785f+t*.69f);
   V tangent=norm(cross3(F.fw,v));
   float glow=(.104f+.066f*wave(t*12.2f+j*5.3f))*power*(j%2?.51f:1.);
   m.disc(q,v*glow,tangent*.0053f,Pen(0xffeb71,1,GLOW),6);
  }
  burst(m,F,q,t-26.106,1.036,41,0,91);
  if(t>28.65f)burst(m,F,q,t-28.674,.39f,530,2,46);
  glints(m,F,q,V{.477,.35,.49},85,423,.397f*power);
  for(int j=0;j<37;j++){
   float h=fract(t*1.41f+j*.14335f),a=j*2.4;
   V orig=fuse(max(0.f,p-.069f*h));
   V end=orig+radial(a)*(.31f*h)+Y*(h*(1-h)*1.05f);
   float rad=.009f*(1-h)*power;
   m.disc(end,F.rt*rad,F.up*rad*1.56f,Pen(j%4?0xffdd61:0xfff5c4,1,GLOW),5);
  }
 }
}
void paintShell(Mesh&m,Frame&F,float time,V tip){
 float fill=mix(-.2f,1.29f,ease(18.45,22.14,time));
 Pose a=shell();
 drop(m,a,fill,time,72,tip,ease(18.37,19.92,time)*ease(21.48,20.59,time));
 m.disc(V{.47f,.012f,2.84f},X*1.01,Z*.79,0x797381,37);
 if(time<18.37)return;
 if(time<21.92f){
  float glow=ease(18.375f,18.51f,time)*ease(21.8f,21.46f,time);
  float sz=(.015f+.009f*wave(time*12))*glow;
  m.ball(tip,sz,Pen(0xffde51,1,GLOW),7);
  for(int j=0;j<14;j++){
   float k=fract(j*.197f+time*1.71f);
   V dir=F.rt*cosf(j*2.4f)+F.up*sinf(j*2.4f);
   V q=tip+dir*(k*.167f)+Y*(.064f*k);
   float w=sz*.28f*(1-k);
   m.disc(q,F.rt*w,F.up*w,Pen(0xffdf45,1,GLOW),6);
  }
 }
 Rand r(4);
 for(int j=0;j<52;j++){
  float t=(time-r(18.36,18.79))/r(3.2,4.26);
  float offset=r(-1,1);
  float u=r(.56,.86);
  float freq=r(1.162,1.602);
  float w=r(.005,.046);
  Pen c=Pen(j%4==0?0xffd14a:flora[j%9],1,PAINT);
  if(t<0||t>1.08)continue;
  m.strip(26,[&](float s){
   float k=mix(ease(.245,1.09,t),ease(.0,.786,t),s);
   float a1=PI*1.311f+k*freq*tau-.33f*offset;
   V q=base+V{0,-1.03f+2.97f*k+offset*.226f,0}+radial(a1)*(u+(.4f+.4f*offset)*sinf(PI*k));
   q=mix(tip,q,ease(.0,.192,k));
   return pair<V,V>{q,(Y+.4f*radial(a1))*w*sinf(s*PI)};
  },c,j*5.43f);
 }
 for(int i=0;i<12;i++){
  float s=ease(19.1+i*.17,19.67+i*.17,time)*ease(26.56,25.59,time);
  if(s<.003)continue;V p=base+radial(2.34f*i)*1.15f;p.y=.028;
  V q=p+Y*(.2f+.23f*wave(i*.31f))*s;
  m.frustum(p,q,.018,.009,Pen(0x138654,1),4);
  daisy(m,q,norm(-Z+Y*.46f),X,.273f*s,Pen(flora[i%9],1),233+i,s,11);
 }
}
Action acting(float t){
 Action a;
 float walk=ease(16.13,18.55,t),back=ease(21.62,24.86,t);
 a.pos=V{float(-.414f*walk+.173f*back),0,1.806f*walk-3.15f*back};
 a.raise=ease(17.65,15.91,t);
 a.walk=ease(16.1,16.64,t)*ease(18.62,18.21,t)+ease(21.62,22.12,t)*ease(24.96,24.42,t);
 a.phase=(walk*5.4f-back*8.1f)*PI;
 a.bend=ease(24.2,25.99,t)*ease(28.81,26.83,t);
 a.yaw=.32f*walk-.283f*back+.099f*a.bend;
 a.focus=ease(17.78,18.39,t)*ease(22.47,21.52,t)+ease(24.31,25.24,t)*ease(28.19,26.85,t);
 a.head=.22f*walk+.17f*sinf(t*2)*a.focus-.18f*a.bend;
 a.carry=ease(25.78,24.43,t);
 a.lean=.06f*sin(4.61*t)*a.walk-.16f*a.bend;
 float w=ease(18.41,21.33,t);

 a.shaft=norm(V{.46f,.18f*sinf(t*5.51f)+w*.44f,.83f});
 a.finger=surfaceBrush(t)-a.shaft*.419f;
 if(t>23.14){
  V tip=fuse(0)+Y*(.022f+.117f*ease(26.18,26.77,t)+.14f*ease(26.08,25.30,t));
  a.shaft=norm(V{.253f,-.332f,.078f});
  a.finger=tip-.419f*a.shaft;
 }
 return a;
}
void winter(Mesh&m,Frame&F,bool end){
 float t=F.t;
 Action act=acting(t);
 float start=13.30f;
 float reveal=ease(start,16.13,t);
 V eye=V{0,1.829f,-.446475f},aim=V{0,1.829f,.204f};
 float zoom=1.96;
 eye.z-=5.73f*reveal;
 eye.y+=.482f*reveal;
 aim.y-=.443f*reveal;
 if(t>=16.13){
  float f=ease(16.13,19.32,t),d=ease(19.32,21.83,t);
  eye=mix(eye,V{1.61,1.63,-.751},f);
  eye=mix(eye,V{.391,1.62,-2.174},d);
  aim=mix(aim,V{.255,1.39,2.619},f);
  aim=mix(aim,V{.292,1.55,2.51},d);
  zoom=1.96+.61f*f-.24f*d;
 }
 if(t>=21.83){
  float b=ease(21.83,24.61,t);
  eye=mix(eye,V{1.625,1.44,-3.06},b);
  aim=mix(aim,V{.012,.724,-.47},b);
  zoom-=.156f*b;
 }
 if(t>=24.61){
  float f=ease(24.61,26.13,t);
  float m0=bloomProgress(t);
  V v=fuse(m0);v.x=.41f+.60f*(v.x-.41f);
  float d=ease(26.17,31.34,t);
  float e=ease(30.15,33.03,t);
  V eye2=v+V{1.048f-.798f*d,1.03f+.49f*sinf(d*PI),-1.502f};
  V tar=v+V{-.07f,.114f,.138f};
  eye2=mix(eye2,V{2.073,1.681,-5.106},e);
  tar=mix(tar,V{.226f,1.12f,1.18f},e);
  eye=mix(eye,eye2,f);aim=mix(aim,tar,f);
  zoom=mix(zoom,2.53f-.51f*e,f);
 }
 float gather=ease(33.04,34.86,t);
 eye=mix(eye,V{0,.476,-5.936},gather);
 aim=mix(aim,V{.41,2.42,1.9},gather);
 if(end){
  act=Action();act.final=1;
  reveal=ease(73.77,76.271,t);
  eye=V{0,1.829f+1.859f*reveal,-.446475f-10.17f*reveal};
  aim=V{0,1.829f-.552f*reveal,.204f};zoom=1.96f;
  // A single arc follows the raised drawing into a top-down view.
  float arc=ease(75.08f,76.45f,t);
  float v=ramp(76.23f,79.315f,t);
  float h=2.63f+30.f*powf(1.f-v,1.52f);
  V from=eye-aim;
  V top=V{.057f,h-1.713f,-.221f-.41f*(1-v)};
  float theta=mix(atan2f(from.y,-from.z),atan2f(top.y,-top.z),arc);
  float radius=mix(len(from),len(top),ease(75.32f,76.38f,t));
  aim=mix(aim,V{0,1.713f,.201f},arc);
  eye=aim+V{top.x*arc,radius*sinf(theta),-radius*cosf(theta)};
  zoom=mix(1.96f,2.1f,arc);
  F.u.fx.y=(1.21f+4.29f*ease(.12,.99,v))/h*ease(76.18,76.54,t);
  F.u.spot.x=.055f*(1.f-v);
  F.u.tone.w=.165f*ease(76.24,79.14,t);
  F.u.params.z=ease(79.355,79.205,t);
 }
 F.camera(eye,aim,zoom,end?-.247f*ease(76.23f,79.25f,t):0.f);
 F.u.atm.x=end?mix(52.f,91.f,ease(75.08f,76.45f,t)):52.f;F.u.ctl.z=0;
 if(t>=79.355)return;
 if(end&&t>76.045f){
  float v=ramp(76.23f,79.35f,t);
  float entry=ease(76.045,76.69,t);
  V local=F.screen(-1.74f+.34f*v-1.44f*(1-entry),.93f-.26f*v+.53f*(1-entry),.9f);
  Pose nose={local,F.rt,F.up,F.fw};
  drop(m,nose.turn(Z,.961f).turn(Y,v*1.7f).scl(.29f+.122f*v),-.5,t,36);
 }
 Hands h=kid(m,F,act);
 haze(m,F);
 paintShell(m,F,end?30:t,h.brush);
 if(!end)bloomPath(m,F,t);
 if(!end&&t>33.8){
  float age=t-34.87f;
  burst(m,F,base+Y*1.8,age+.38,3.48,646,2,198);
  for(int i=0;i<128;i++){
   Rand r(i+46);float f=ease(34.11f+r()*.27f,34.93f,t);
   float a=r(0,tau);
   V top=base+Y*(f*7.2f-1.24f)+radial(a)*.54f*f;
   streak(m,base-Y*1.24f+radial(a)*.44f,base+Y*1.96*f+radial(a)*r(.1,1.27),top,F.fw,r(.019,.141),Pen(flora[i%9],1),a);
  }
  F.u.fx.x=.529f*bell(age/.071f);
  if(age>-.094f)burst(m,F,F.screen(0,.27,8.72),age+.064f,21.6,51,0,573);
 }
}
