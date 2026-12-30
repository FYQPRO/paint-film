// Share the motion curve with the shader. Use the same path for the subject and its paint wake.
struct InkTrail {
 float amp=.93f,frequency=.39f,phase=-1.1f,start=-16.f,center=0.f;
 float x(float z) const {return center+amp*sinf((z-start)*frequency+phase);}
 void paint(Frame& f,float head,float width,float spread,float delay=0) const {
  f.u.ctl.z=5;
  f.u.spot=Q{center,start+delay,head,width};
  f.u.trail=Q{amp,frequency,phase+frequency*delay,spread};
 }
};

void starFlight(Mesh& m, Frame& f, const Shot& shot){
 const float u=f.t/3.f;
 InkTrail path;
 float z=path.start+15.f*u;
 float h=.79f+.36f*(1-ease(0,.18,u))+.086f*sinf(4*PI*u)+.26f*ease(.8,1,u);
 V p={path.x(z),h,z};
 V eye={p.x*.27f,2.72f+.38f*u,z-4.1f};
 f.camera(eye,eye+Z-(.234f+.063f*u)*Y,2.24f,.025f*cosf(6*u));
 path.paint(f,z,.2f+4.f*ease(.55f,1,u),.62f,1.9f);
 float a=.31f*sinf(8*u-.85f);
 V x=rot(f.rt,f.fw,a),y=rot(f.up,f.fw,a);
 const int gold[10]={0xffe74b,0xff8a0e,0xffc716,0xfb5812,0xffab11,0xf3431b,0xff9411,0xff5c1a,0xffd818,0xff870e};
 auto tip=[&](int i){
  float q=PI*i/5;
  return p+(x*sinf(q)+y*cosf(q))*((i%2)?.33f:.76f)+f.fw*((i%2)?.05f:0.f);
 };
 for(int i=0;i<10;i++){
  m.tri(p-.22f*f.fw,tip(i),tip(i+1),Pen(gold[i],1,LIT));
  m.rod(tip(i),tip(i+1),.012f,Pen(0xffdb79,1,GLOW));
 }
 Rand seed(shot.seed);
 for(int i=0;i<60;i++){
  float d=fract(seed()+u*3.1f),zz=z-d*2.6f;
  float side=seed(-1,1),sz=seed(.009f,.043f)*(1-d);
  int c=warm[seed.pick(7)];
  if(zz<path.start+1.9f)continue;
  V q={path.x(zz)+side*(.16f+d*.99f),.05f+sin(PI*d)*(.14f+.25f*side*side),zz};
  m.ball(q,sz,Pen(c,1,GLOW),4);
 }
}
