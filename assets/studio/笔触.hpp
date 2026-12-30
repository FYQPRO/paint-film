// Animate a painted, rounded shell. The same local coordinates are used for the stranded one.
void drop(Mesh&m,Pose a,float fill,float t,int res=48,V contact=O,float wet=0){
 auto hueAt=[&](float v,float u){
  const int palette[]={0xffdf51,0xff8712,0xec3020,0xf31d60,0x9d36b2,0x3f39bf,0x0852d1,0x2dd9fa};
  float l=clamp(6.99f*(v+.043f*sinf(u*3.f+v*14)+.011f*cosf(25*u+v*12)),0.f,6.9999f);int k=int(l);
  return mix(col(palette[k]),col(palette[k+1]),l-k);
 };
 auto dye=[&](float y){return ease(y-.13f,y+.05f,fill);};
 auto color=[&](float y,V rgb){float d=dye(y);return Pen(mix(col(0x9c9b9f),rgb,d),d,SILK);};
 auto rad=[](float v){return .54f*sqrtf(max(0.f,1.f-pow2(max(0.f,(.41f-v)/.41f))))*(1.f-.58f*ease(.57,.91,v));};
 int h=36;
 for(int j=0;j<=h;j++){
  float v=float(j)/h,y=v*2.61f-1.36f;
  for(int i=0;i<=res;i++){
   float u=float(i)/res,x=u*tau;
   V e=a.vec(radial(x)),dir=norm(e-a.y*((rad(v+.005)-rad(v-.005))/.0261f));
   V point=a.p+e*rad(v)+a.y*y;
   Pen paint=color(v+.017f*sinf(8*x),hueAt(v,x));
   if(wet>0&&paint.dye<1.f){
    // Wet colour takes hold at the brush tip before flowing around the shell.
    float dist=len(point-contact);
    float width=wet*(.61f+.074f*sinf(17*x+v*34)+.038f*sinf(48*x-21*v));
    float front=ease(width+.051f,width-.066f,dist)*ease(0,.087,wet);
    paint.rgb=mix(paint.rgb,hueAt(v,x),front);
    paint.dye=mix(paint.dye,1.f,front);
   }
   unsigned id=m.add(point,dir,paint,u,v);
   if(i&&j)m.quad(id-res-2,id-res-1,id,id-1);
  }
 }
 for(float v:{.18f,.212f,.635f,.88f,.912f}){
  float y=v*2.61f-1.36f;
  m.ring(a.p+a.y*y,a.x*rad(v),a.z*rad(v),len(a.x)*.0185f,color(v,col(v<.4?0xffe796:0x6fddff)),res);
 }
 for(int i=0;i<26;i++){
  float u=tau*i/26;
  m.ball(a.pt(radial(u)*.544f-Y*.50f),.017f*len(a.x),color(.32,col(0xfeebbd)),3);
 }
 for(int j=0;j<4;j++){
  Pose b=a.turn(Y,j*PI/2);
  Pen c=color(.82,col(j%2?0x065cbe:0x3427b9));
  for(int k:{-1,1}){
   float z=k*.034;
   m.quad(b.pt(V{.22,.36,z}),b.pt(V{.69,1.02,z}),b.pt(V{.69,1.49,z}),b.pt(V{.2,1.26,z}),c);
   m.rod(b.pt(V{.67,1.46,z}),b.pt(V{.22,1.25,z}),.025*len(a.x),color(.97,col(0x73ebf7)));
  }
  m.rod(b.pt(V{.69,1.02,0}),b.pt(V{.69,1.49,0}),.038*len(a.x),c);
 }
 m.frustum(a.p+a.y*1.17f,a.p+a.y*1.38f,.245*len(a.x),.19*len(a.x),color(1.,col(0x16205d)),18);
 // gilded bloom on the casing
 for(int i=0;i<3;i++){
  Pose b=a.turn(Y,tau*i/3);
  for(int k=0;k<8;k++){
   float x=k*PI/4;V v=b.x*cosf(x)+b.y*sinf(x),w=b.y*cosf(x)-b.x*sinf(x);
   m.orb(b.p-b.z*.519f+v*.16f-b.y*.075f,v*.114f,w*.048f,b.z*.043f,color(.48,col(0xffdf5d)),4);
  }
  m.ball(b.p-b.z*.554f-b.y*.075f,len(b.x)*.064,color(.48,col(0xffedb8)));
 }
}
void streak(Mesh&m,V a,V mid,V b,V facing,float width,Pen c,float seed,float start=0,float end=1,int steps=9){
 if(start>=end)return;
 m.strip(steps,[&](float v){
  float s=mix(start,end,v);
  V p=bezier(a,mid,b,s);
  V d=norm(cross3(mix(mid-a,b-mid,s),facing));
  float k=(.06f+.94f*powf(max(.0f,sinf(v*PI)),.61f))*(.94f+.16f*sinf(s*16+seed));
  return pair<V,V>{p,d*width*k};
 },c.mat(PAINT),seed);
}
void burst(Mesh&m,Frame&F,V o,float time,float size,int seed,int mode=0,int n=225){
 if(time<-.03||time>1.68)return;
 Rand r(seed);
 float t=time;
 for(int i=0;i<n;i++){
  float a=r(0,tau),distance=r(.29,1.32)*size;
  float k=r(-.65,.8),w=r(.005,.032)*size;
  float f=(t-r(-.024,.15f))/r(.46,1.11);
  V dir=F.rt*cosf(a)+F.up*sinf(a);
  V b=o+distance*(dir+k*F.fw);
  V mid=mix(o,b,.43f)+distance*(Y*r(.06,.51)+F.rt*r(-.12,.12));
  int colr=mode==0?warm[r.pick(7)]:mode==1?cool[r.pick(7)]:flora[r.pick(9)];
  float seed2=r()*80;
  if(f<=0||f>=1.27)continue;
  float front=1-powf(max(.0f,1-min(f,1.f)),2.38f);
  float back=ease(.07,1.27,f);
  if(i%4==0){
   V p=bezier(o,mid,b,front)-Y*(size*.37f*f*f);
   V tangent=norm((b-mid)+F.up*sin(a+f*6.7f)*distance*.71f);
   m.disc(p,tangent*w*1.56f,cross3(tangent,F.fw)*w*.33f,Pen(colr,1,GLOW),6);
  }else streak(m,o,mid-Y*size*f*f*.16f,b-Y*(size*.62f*f*f),F.fw,w*(1-.59*f),Pen(colr,1),seed2,back,front);
 }
}
void arcs(Mesh&m,Frame&F,V o,float age,float scale,int seed,int mode=0,int many=12){
 if(age<0||age>2.3)return;Rand r(seed);
 for(int j=0;j<many;j++){
  float a=tau*(j+r(-.22,.22))/many;
  V d=radial(a)*scale,h=Y*scale;
  V b=o+d*r(.55,1.32),c=mix(o,b,r(.21,.64))+h*r(.75,2.34);
  int base=mode?cool[r.pick(6)]:flora[r.pick(9)];
  for(int i=0;i<15;i++){
   float s=(age-r(.0,.21))/r(1.24,1.94);
   float w=r(.002,.019)*scale;
   V delta=r.dir()*scale*r(.01,.12);
   V tail=r.dir()*scale*.06f;
   Pen colr(i<2?0xffefb9:base,1);
   if(i%4==0)colr=colr.shade(1.39);
   streak(m,o+tail,c+delta,b+delta,F.fw,w,colr,13+i,ease(.0,1.,s),ease(.0,.58,s),14);
  }
 }
}
void glints(Mesh&m,Frame&F,V origin,V extent,int n,int seed,float factor=1){
 Rand r(seed);for(int i=0;i<n;i++){
  float a=r(0,tau),t=F.t;
  V q=origin+V{r(-1,1),r(-1,1),r(-1,1)}*extent;
  q+=V{.79f*sinf(a+t),1.58f*sinf(.71f*t+a*3),.56f*cosf(a*6+t)};
  float s=r(.012,.054)*factor*(.25f+powf(wave(t*r(1.4,6)+a),3));
  s*=ease(1.7,6,dot3(q-F.eye,F.fw));Pen c(i%4?0xffda6d:0xf1ffff,1,GLOW);
  m.disc(q,F.rt*s,F.up*s,c,6);
  if(i%8==0){m.plane(q,F.rt*s*.48,F.up*s*4,c);m.plane(q,F.rt*s*3,F.up*s*.47,c);}
 }
}
