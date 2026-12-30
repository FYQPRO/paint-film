void strait(Mesh&m){
 m.plane(O,Z*362,X*458,Pen(0xd7e8ea,0,WATER));
 Rand r(681);
 for(int j=0;j<84;j++){
  float x=j%2?-1.f:1.f;
  V p=V{r(74,132)*x,-2,r(-44,167)};
  m.frustum(p,p+V{r(-8,8),r(4.4,31),0},r(7,32),.13,Pen(0xacbdee,0,ROCK),7);
 }
}
void ship(Mesh&m,Frame&F,V o,float scale,float yaw,float f,int seed){
 float t=F.t;
 Pose a=Pose{o+Y*(.26f*sinf(t*2+seed))}.turn(Y,yaw).turn(Z,.038*sinf(t*1.82+seed)).turn(X,.019f*sinf(t*1.49f+seed)).scl(scale);
 V x=a.x,y=a.y,z=a.z;
 V p=a.p;
 Pen ochre=0xeb9b36,cream=0xffde86,shadow=0x3c3763,rose=0xdf4357;
 for(int i:{-1,1}){
  for(int j=0;j<24;j++){
   auto top=[&](float s){return p+z*(s*19.1f-9.3f)+i*x*(2.13f*(1.f-powf(fabsf(s*2.f-1),3.25f)))+y*(1.88f+.51f*s*s);};
   V q=top(j/24.f),b=top((j+1)/24.f);
   auto low=[&](V v){return p+(v-p)*.87f-y*3.61f;};
   m.quad(q,b,low(b),low(q),ochre.shade(.83f+.16f*sin(j*.31)));
   m.quad(q,b,b-y*.22,q-y*.22,rose);
   m.quad(q,b,b-x*(i*2.11f*(1-powf(fabsf((j+1)/12.f-1),3.25f))),q-x*(i*2.11f*(1-powf(fabsf(j/12.f-1),3.25f))),cream);
   m.rod(q,b,.072f*scale,shadow,5);m.rod(q+y*.48f,b+y*.48f,.026f*scale,shadow,4);
   m.rod(q,q+y*.48,.022f*scale,shadow,4);
   V mid=mix(q,b,.5f)-y*.47f+x*i*.023f;
   m.disc(mid,z*.152,y*.16,shadow,8);
  }
  m.block(p+y*2.16f+z*i*5.65f,x*.814,y*.45,z*1.01f,ochre);
  V turret=p+y*2.52f+z*i*5.65f;
  for(int n:{-1,1}){
   V b=turret+x*n*.32f;
   V to=b+z*i*3.35f+y*(.42f+1.14f*f);
   m.frustum(b,to,.113f*scale,.089f*scale,shadow,8);
   if(f>0)daisy(m,to,norm(z*i+y*.61f),x,.86f*scale*f,Pen(i<0?0xffca27:0xff82a4,1),seed+n,f,14);
  }
 }
 m.block(p+y*2.7f,x*1.52f,y*.733f,z*3.08f,cream);
 m.block(p+y*3.87f+z*.92f,x*1.26f,y*.736f,z*1.17f,ochre);
 m.block(p+y*4.51f+z*.92f,x*1.36f,y*.126f,z*1.28f,rose);
 for(int i=-3;i<=3;i++)m.block(p+y*4.09f+z*.92f+x*(i*.348f),x*.123,y*.168,z*1.22,shadow);
 m.frustum(p+y*3.18f-z*1.36f,p+y*6.07f-z*1.67f,scale*.779f,scale*.621f,rose,18);
 m.frustum(p+y*5.62f-z*1.636f,p+y*6.07f-z*1.67f,scale*.674f,scale*.674f,shadow,18);
 V pole=p+z*.41f;
 m.rod(pole+y*3,pole+y*9.08f,.067*scale,shadow);
 for(float h:{5.61f,6.74f,7.71f})m.rod(pole+y*h-x*1.75f,pole+y*h+x*1.75f,.045*scale,shadow);
 for(int i:{-1,1})m.rod(pole+y*8.51f,p+y*2.f+z*i*7.11f,.018f*scale,shadow,4);
 m.strip(9,[&](float v){
  V q=pole+y*8.61f-x*1.9f*v+z*(.31f*sinf(7*v-4*t)*v);
  return pair<V,V>{q,y*.399f*(1-.43f*v)};
 },rose);
 if(f<1)fume(m,p+y*5.93f-z*1.67f,scale*2.29f,t,seed,1-f);
 Rand r(seed);
 for(int j=0;j<60;j++){
  float k=fract(r()-.07f*t);
  float s=j%2?-1:1;
  V q=p+z*(k*22-11)+x*s*r(1.94,3.48);
  q.y=.045+.031*sin(4*t+j);
  m.plane(q,z*r(.13,.91),x*r(.022,.14),Pen(0xc4e9fb,0,PAINT),j);
 }
}
// A humpback's spine advances on a ballistic arc. Body rings follow the tangent, not a rigid pivot.
void whale(Mesh&m,Frame&F,V origin,float size,float leap,int side,float strength){
 if(leap<-.11||leap>1.61)return;
 float t=leap;V travel=norm(X*(float)side+Z*.36f);
 V across=norm(cross3(travel,Y));
 auto spine=[&](float s){
  float f=t-s*.399f;
  V p=origin+size*(travel*((f-.5f)*2.44f)+Y*(.566f-4.04f*pow2(f-.5f)));
  return p+across*(size*.061f*sinf(s*3.f+t*5));
 };
 auto radius=[](float v){float f=ease(.104,1.04,v);return sqrtf(max(.00001f,1-pow2(1.f-min(1.f,v*4.41f))))*(.176f-.157f*f);};
 auto frame=[&](float v){
  V axis=norm(spine(v-.004)-spine(v+.004));
  V u=norm(cross3(across,axis));
  return Pose{spine(v),across*size,u*size,axis*size};
 };
 auto body=[&](float s,float a){
  Pose b=frame(s);float r=radius(s);
  return b.p+(b.x*cosf(a)+b.y*sinf(a)*.86f)*r;
 };
 for(int j=0;j<=77;j++){
  float v=j/77.f;
  Pose b=frame(v);
  for(int i=0;i<=56;i++){
   float a=i*tau/56,alt=sinf(a);
   V n=norm(b.x*cosf(a)+b.y*alt);
   V color=mix(col(0x103696),col(0x1fb5e3),.19f+.56f*wave(v*28+a*4));
   color=mix(color,col(0x070e47),ease(.15,.88,alt));
   color=mix(color,col(0xa0edff),ease(-.23,-.38,alt));
   color=mix(color,col(0xffecbc),ease(-.41,-.93,alt));
   auto k=m.add(body(v,a),n,Pen(color,strength),v,a);
   if(i&&j)m.quad(k-58,k-57,k,k-1);
  }
 }
 for(int j=0;j<12;j++){
  float a=PI+.41f+j*.211f;
  m.line(22,[&](float v){return body(.007f+v*.52f,a+.09f*sinf(v*3.14f));},size*.00149f,Pen(0x388abb,strength),5);
 }
 for(int i:{-1,1}){
  float a=i>0?-.272f:PI+.272f;
  m.line(25,[&](float v){return body(.015f+.235f*v,a-.091f*sinf(PI*v)*i);},.0023*size,Pen(0x080e2b,strength),5);
  auto h=frame(.267);
  V eye=body(.267,a);
  m.ball(eye,.0134*size,Pen(0xf8ca63,strength),8);m.ball(eye+h.x*i*.0061f,.011f*size,Pen(0x011135,strength),8);
  m.ball(eye+h.x*i*.015f+h.y*.004f,.003f*size,Pen(0xfcfdfe,strength,GLOW));
  auto flipper=[&](float v){
   V c=body(.364f,a)+h.x*i*(.285f*v-.079f*v*v)-h.z*(.256f*v*v+.043f*v)-h.y*(.249f*v+.094f*sinf(4*v+t*3)*v);
   V w=(h.z+h.x*.32f*i+h.y*.29f)*(.018f+.053f*sinf(PI*powf(v,.72f)))*ease(1.01,.91,v);
   return pair<V,V>{c,w};
  };
  // Translucent-looking strokes on the flexible fins, following each leading edge.
  auto fin=[&](auto shape,int seed,int count,bool fluke){
   Rand brush(seed);
   m.strip(32,shape,Pen(fluke?0x10398e:0x125cae,strength,LIT));
   int colors[]={0x44e5ed,0x8acfff,0x122181,0x346bcd,0x643fbe,0x85ffe5,0xffeba3};
   for(int j=0;j<count;j++){
    float a=brush(-.94,.94),b=brush(-.11,.11);
    float first=brush(.0,.54),last=brush(.56,.998),width=brush(.014,.088);
    int hue=colors[j%7==6&&j%3?0:j%7];
    m.strip(12,[&](float x){
     float v=mix(first,last,x);auto [q,w]=shape(v);
     float off=a+b*sinf(3*v+j)+.051f*sinf(10*v+j);
     return pair<V,V>{q+w*off-F.fw*(size*(.00056f+.00007f*j)),w*(width*sinf(x*PI))};
    },Pen(hue,strength,PAINT),seed+j);
   }
   m.line(30,[&](float v){auto [q,w]=shape(v);return q+w;},size*.0033f,Pen(0x9befe5,strength,LIT));
   m.line(30,[&](float v){auto [q,w]=shape(v);return q-w;},size*.0017f,Pen(0x542980,strength,LIT));
  };
  fin(flipper,902+i,22,false);
  Pose tail=frame(.978);float angle=.42f*cosf(t*5.81f);
  auto fluke=[&](float v){
   V p=tail.p+tail.x*i*.254f*v-tail.z*(.033f+.158f*v*v)+tail.y*(angle*v*.217f+.052f*sinf(4*v));
   V w=(tail.z+tail.y*(.125f+.13f*sinf(v*3+t*4)))*(.032f+.059f*sinf(PI*powf(v,.78f)))*sqrtf(1-v);
   return pair<V,V>{p,w};
  };
  fin(fluke,257+i,39,true);
  Rand r(98);
  for(int j=0;j<264;j++){
   float v=r(.12,.87),a=(i>0?0:PI)+r(-.19,1.27)*i;
   float len=r(.014,.091),w=r(.00044,.0037)*size;
   int palette[]={0x65ddff,0x204adb,0xffda7c,0x8fb8ff,0x7e7deb};
   Pen c(palette[r.pick(5)],strength,LIT);
   m.strip(6,[&](float f){
    auto z=frame(v+f*len);float ang=a+.065f*sinf(v*29+f*1.4);
    V p=body(v+f*len,ang)+z.x*.001f*i;
    return pair<V,V>{p,z.y*(w/size)*sinf(PI*f)};
   },c);
  }
 }
 auto a=frame(.703);V top=body(.699,PI/2);
 m.tri(top+a.z*.041f,top-a.z*.089f+a.y*.047f,top-a.z*.114f-a.y*.03f,Pen(0x1944ac,strength));
 Rand r(566);for(int j=0;j<234;j++){
  float s=r(.19,.88),angle=r(0,tau);
  V v=body(s,angle);float u=r(.0023,.0081)*size;
  auto b=frame(s);v+=b.x*(.001f*cosf(angle))+b.y*(.001f*sinf(angle));
  m.disc(v,F.rt*u,F.up*u,Pen(j%5?0xfce5a1:0xebfafa,strength,GLOW),6);
 }
}
void spray(Mesh&m,Frame&F,V p,float age,float s,int seed){
 if(age<0||age>2.72)return;
 Rand r(seed);
 for(int i=0;i<87;i++){
  float k=(age-r(.0,.46))/r(.67,2.09);
  float a=r(0,tau),d=r(.36,1.04);
  V to=p+radial(a)*(d*s);
  V mid=mix(p,to,r(.1,.63))+Y*s*r(.18,1.57);
  float w=s*r(.003,.027);
  if(k<=0||k>1.04)continue;
  Pen c(i%4?cool[i%7]:0xf6ffef,1);
  streak(m,p,mid,to,F.fw,w,c,a,ease(.01,1,k),ease(.0,.44,k),13);
  float l=.6f+.4f*cosf(k*2);
  V q=bezier(p,mid,to,k);
  m.disc(q,F.rt*w*.5f*l,F.up*w*l,Pen(0xd5faff,1,GLOW),6);
 }
 // Ribbons of foam break into ellipses and droplets around the splash.
 Rand foam(seed+871);
 for(int i=0;i<81;i++){
  float a=age-foam(.01,.66);
  float theta=foam(.0,tau),arc=foam(.13,1.31);
  float rate=foam(.54,1.17),thick=foam(.006,.036),d0=foam(.04,.24);
  float spin=foam(-.19,.21);
  if(a<0||a>1.98)continue;
  float d=(d0+rate*a)*s,amp=ease(.0,.13,a)*ease(1.98,.46,a);
  m.strip(28,[&](float f){
   float th=theta+f*arc+a*spin;
   V dir=radial(th);
   float h=.032f*sinf(th*8+a*3)+.015f*sinf(14*th+a*2.41f)+.01f*sinf(31*th-a*4);
   V pos=p+dir*d*(1.f+h)+Y*(.067f+.006f*i+.017f*sinf(th*21.f));
   return pair<V,V>{pos,dir*s*(thick*amp*sinf(f*PI)*(.65f+.35f*wave(th*35+2*a)))};
  },Pen(i%4?i%3?0xa7e7f5:0xfef2c5:0x55baff,1,PAINT),i*8.4f);
 }
 for(int i=0;i<419;i++){
  float dur=foam(.36,1.48),f=(age-foam(.048,.77))/dur;
  V dir=radial(foam(0,tau));
  float range=foam(.07,.96),side=foam(.0,.29),r=foam(.0019,.0152);
  if(f<=0||f>=1)continue;
  V vel=dir*range+Y*(2.21f*dur*dur*(1.f-2.f*f));
  V q=p+s*(dir*(side+range*f)+Y*(2.21f*dur*dur*f*(1-f)));
  V b=norm(cross3(vel,F.fw)),v=cross3(F.fw,b);
  float w=r*s*ease(.0,.1,f)*ease(1,.83,f);
  Pen c(i%3?0xfcffe6:0x86edff,1,GLOW);
  m.disc(q,b*w,v*w*(1.1f+.62f*len(vel)),c,6);
  if(i%23==0){
   m.plane(q,F.rt*w*2.2,F.up*w*.217,c);
   m.plane(q,F.up*w*3.3,F.rt*w*.18,c);
  }
 }
}
void ocean(Mesh&m,Frame&F){
 float t=F.t,a=t-50.32f;
 float v=ease(2.72,4.81,a),pull=ease(7.46,10.06,a);
 float y=2.74f+.84f*sinf(2.01f*a)+1.21f*v+19.11f*pull;
 float z=-75.f+13.8f*a-5.555f*(a-3.03f+sqrtf(pow2(a-3.03f)+.052f)) + 4.12f*pull;
 float x=-1.81f*sinf(a*1.72f);
 V eye=V{x,y,z};
 float pitch=.078f*sinf(a*2.07f)+.185f*v-.726f*pull-.417f*ease(8.46,10.43,a);
 float bank=.117f*sinf(a*1.63f)*(1.-v)+.041f*sinf(a*3.16f)*(1-pull);
 F.camera(eye,eye+Z+Y*pitch-X*x*.052f,1.82-.32*pull,bank);
 F.u.ctl.z=1;F.u.atm.x=355;
 float snap=ease(54.085,54.54,t)*ease(55.62,54.80,t);
 F.u.params.y=mix(z+10+9*a+218*ease(4.76,8.67,a),z-9,snap);
 F.u.params.x=ease(50.63,52.69,t)*(1-snap);
 F.u.atm.z=.92;F.u.sun=q4(norm(Z+Y*.268f+X*(.26f*sinf(.691*a))),1);
 for(int j=0;j<9;j++){
  float side=j%2?-1:1;
  float xx=side*(j<4?12.44f+2.55f*cosf(2.7f*j):23.3f+4.59f*cosf(2.9f*j));
  V p=V{xx,0,-56.f+j*12.13f};
  float f=ease(p.z-5,p.z+7,F.u.params.y);
  ship(m,F,p,1.21f+.12f*sinf(j*9.69f),-side*.22f+j*.066f,f,31+j);
  if(j<4&&t<54.397)burst(m,F,p+Y*3.6f,t-(51.3+.786*j),9.61,13+j,j%3,89);
 }
 for(int i=-1;i<=1;i+=2)arcs(m,F,V{5.f*i,0,-39.f+i*4.1f},t-52.34-.316*i,10.5,103+i,1,6);
 float f=(t-54.72f)/2.54f;
 whale(m,F,Z*(-1.56f),21.5,f,-1,1-snap);
 spray(m,F,V{14,0,-6},t-54.96,10.21,217);
 spray(m,F,V{-13,0,.68},t-56.85,12.,413);
 if(t>57.6){
  whale(m,F,V{9,0,15.9},11.54,(t-57.73)/1.58,1,1);
  spray(m,F,V{2,0,13.9},t-58.17,6.81,85);
  for(int i:{-1,1})burst(m,F,V{i*21.f,9,19.f},t-58.33f-i*.29,12.8,57+i,2,116);
 }
 float follow=ease(8.62,10.20,a);
 // On tall screens silhouette the crane against blue water, clear of the red reflection.
 float drift=F.portrait*follow;
 V q=F.screen(-.49f*sinf(1.61f*a)*(1-follow)-.23f*drift,mix(-.156f+.218f*sinf(a*2.34f)-.23f*v+.47f*pull,.385f,follow),6.3f);
 if(F.u.trail.w>=0.f){
  float size=(1.f-.14f*snap)*mix(1.07f,.9702f,follow)*(1.f+.27f*drift);
  crane(m,F,q,norm(F.fw+F.up*.097f-F.rt*.26f*cosf(a*1.61)*(1-follow)),size,.34f*cosf(a*1.67f)*(1-follow),t*6.53+1.86f*drift);
 }
 glints(m,F,V{0,3,z+19},V{18,5,17},423,671,.931f*(1-snap));
}
