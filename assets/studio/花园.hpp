// A brushstroke follows an individual petal from the receptacle to its tip.
void daisy(Mesh&m,V o,V axis,V right,float size,Pen c,int seed,float open=1,int np=13,bool layered=true){
 if(size<.0001)return;
 Rand r(seed);V up=norm(cross3(axis,right));right=norm(cross3(up,axis));
 int rings=layered?2:1;
 for(int k=0;k<rings;k++)for(int i=0;i<np;i++){
  float a=tau*(i+.5*k+r(-.09,.09))/np;
  V rad=right*cosf(a)+up*sinf(a),tang=cross3(axis,rad);
  float length=size*r(.8,1.13)*(1.-.24*k),w=length*(PI/np)*r(.67,1.24);
  V base=o+axis*(k*.063f*size),u=mix(axis,rad,open);
  V tip=base+length*(u+axis*(r(-.23,.12)+.18*k));
  V center=base+(tip-base)*.61f+axis*length*r(.10,.32);
  Pen petal=Pen(mix(c.rgb,col(0xffee99),k*.26f),c.dye,PAINT).shade(r(.81,1.2));
  m.strip(4,[&](float v){V p=bezier(base,center,tip,v);return pair<V,V>{p,tang*w*(.08+.92*powf(max(0.f,sinf(v*PI)),.54))};},petal,a*13);
  if(layered){
   V q=bezier(base,center,tip,.69)+axis*(.023*size);
   m.tri(base,q,q+tang*w*.21f,Pen(mix(c.rgb,W,.41f),c.dye,LIT));
  }
 }
 V disk=o+axis*size*.127f;
 m.orb(disk,right*size*.268f,up*size*.268f,axis*size*.181f,Pen(0x783524,c.dye),4);
 if(layered){
  for(int i=0;i<29;i++){
   float a=i*2.399964f,l=.244f*sqrtf(i/29.f);
   V p=disk+size*((right*cosf(a)+up*sinf(a))*l+axis*(.196f-1.29f*l*l));
   m.disc(p,right*size*.022f,up*size*.028f,Pen(i>11?0xffb71b:0xf48016,c.dye,LIT),6);
  }
 }
}
void swiftBird(Mesh&m,V p,V forward,float span,float flap,Pen c,V vup=Y){
 V x=norm(cross3(vup,forward)),y=norm(cross3(forward,x)),z=forward;
 V n=p+z*span*.43f+Y*.043f*span,k=p-z*span*.41f;
 m.tri(n,k+span*x*.096f,k-span*x*.096f,c.shade(.93));
 m.tri(n,k,p-y*.095f*span,c.shade(.68));
 for(int i:{-1,1}){
  V b=p+(i*x*.095f+z*.195f)*span,j=p+(i*x*.49f+y*(.136f+.26f*flap)+z*.18f)*span;
  V e=p+(i*x*.97f+y*(.71f*flap)+z*(-.32f+.081f*flap))*span;
  V f=p+(i*x*.113f-z*.14f)*span,h=j-z*.304f*span-y*.044f*span;
  m.tri(p,b,j,c.shade(1.12));m.tri(p,j,h,c.shade(.97));m.tri(p,h,f,c.shade(.73));
  m.tri(h,j,e,c);m.tri(k+span*i*x*.04f,p-z*span*.22f,k+(x*(i*.214f)-z*.29f+y*.086f)*span,c.shade(.89));
 }
}
void garland(Mesh&m,Frame&F){
 float t=F.t;
 Rand r(330);
 for(int j=0;j<2;j++)for(int i=0;i<48;i++){
  float z=r(-64,63),x=(j?1:-1)*r(5.8,6.56);
  float l=r(.28,.85)*ease(z-14,z+7,F.u.params.y);
  V v=V{x,.62f+r(-.37,.84),z};
  daisy(m,v,norm(-Z+Y*.38f-X*x*.12f),X,l,Pen(flora[r.pick(9)],1),190+i,1,11,false);
 }
 for(int i=0;i<340;i++){
  V v=V{r(-8,8),r(-1,14),r(-59,68)};
  float a=t*r(1.21,2.1)+r(0,30),size=r(.033,.137);
  v+=X*(.98f*sinf(a))+Y*(.61f*cosf(a)-.29f*(t-6.8))+Z*(cosf(a)*.81f);
  float d=dot3(v-F.eye,F.fw);size*=ease(1.3f,6,d)*ease(33,25,d);
  if(d<1.3||d>33||v.y<.02)continue;
  V b=norm(X*cosf(a)+Y*sinf(a)+Z*.35f);
  V n=norm(cross3(b,Z));
  m.disc(v,b*size,n*size*(.49+.29*sin(a*4)),Pen(i%4?flora[i%9]:0xffefb5,1,LIT),6);
 }
 for(int i=0;i<14;i++){
  float b=t-6.22f-i*.063f,a=b/1.97f;
  float k=r(-.32,.32),z=r(0.,7.);
  if(a<=0||a>=1)continue;
  float s=(i%2?1.f:-1.f);
  V v=V{float(s*(.5+15*a)),.8f+float((7.f+k*5.f)*sin(a*2.54f)+3.f*a),8.f+z-a*15};
  V dir=norm(V{s*.89f,cosf(a*2.54f),-1.f});
  float span=ease(.0,.15,a)*ease(1,.73,a)*2.13;
  swiftBird(m,v,dir,span,sinf(10.*b+z),Pen(i%2?0xff415b:0xff994a,1,LIT));
  streak(m,v-dir*4.f-Y*.31,v-dir*2.f,v,F.fw,.064f*span,Pen(0xff7398,1),40+i);
 }
 for(int i=0;i<38;i++){
  float s=i%2?1.f:-1.f;float a=t-r(7.8,8.56),z=r(8,27),h=r(1.,8.),x=r(3.38,7.55);
  float sz=r(.51,1.78)*ease(.0,.51,a);
  if(a<0||a>2.8)continue;
  V v=X*x*s+Z*z+Y*(h*ease(.0,.61,a));
  V b=V{x*s,.1f,z};
  m.frustum(b,v,.065,.025,Pen(0x017269,1),5);
  daisy(m,v,norm(-Z-X*.39*s+Y*.17),X,sz,Pen(i%5?0xffaa0b:0xff4b17,1),i,ease(.05,.67,a),17);
 }
 // Twin wakes peel away from the lens and climb into the air.
 for(int s:{-1,1})for(int j=0;j<57;j++){
  float e=1.23f*(t-r(9.31,9.83)),height=r(4.3,8.3),w=r(.018,.14);
  float phi=r(0,6),x=r(-.56,.56);
  if(e<0||e>2.8)continue;
  float start=ease(.58,2.8,e),end=ease(0,1.59,e);
  m.strip(23,[&](float f){
   float v=mix(start,end,f);
   float angle=3.1f*PI*v+phi*.154f;
   V p=V{float(s*(1.26+v*3.93+1.45*cos(angle)+x)),float(.36+height*v+1.6*sin(angle)),float(29+28*v+x)};
   return pair<V,V>{p,(X*cosf(angle)+Y*sinf(angle))*(w*sinf(PI*f))};
  },Pen(j%7?cool[j%7]:0xffe052,1,PAINT),j*1.76);
 }
}
