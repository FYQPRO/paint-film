// Longitudes and latitudes for an illustrative, deliberately irregular world map.
struct Coast {int n;const float* points;};
static float asia[]={-11,36, -8,44, -4,49, 7,54, 12,59, 5,59, 23,71, 40,65, 43,69, 73,71, 105,78, 145,72, 172,67, 180,68, 179,60, 155,59, 160,53, 140,49, 138,42, 126,39, 131,34, 121,32, 120,23, 109,19, 107,8, 99,15, 102,4, 94,12, 92,20, 86,20, 77,7, 70,22, 58,25, 56,17, 44,12, 36,31, 28,36, 25,42, 22,36, 12,43, 15,37, 6,43};
static float africa[]={-17,14,-13,28, -5,36, 12,37, 24,32, 33,31, 44,11, 52,13, 44,-1, 41,-14, 35,-22, 28,-33, 19,-35, 13,-24, 12,-12, 8,4, 1,6, -8,4, -16,11};
static float northA[]={-168,66,-157,70,-132,69,-108,72,-97,68,-86,73,-78,69,-82,54,-70,61,-55,53,-60,44,-73,41,-82,31,-81,25,-87,30,-95,27,-96,20,-86,20,-82,11,-77,8,-81,6,-92,15,-106,22,-117,33,-124,42,-123,53,-138,60,-159,54,-158,61};
static float southA[]={-81,8,-72,12,-56,6,-49,0,-35,-6,-40,-20,-48,-28,-59,-38,-65,-49,-66,-56,-74,-51,-73,-28,-78,-11,-82,-3};
static float aussie[]={113,-23,114,-32,125,-35,133,-32,149,-39,154,-28,145,-17,141,-11,139,-17,130,-12,124,-18};
static float green[]={-73,77,-55,83,-20,81,-18,70,-46,59,-51,65,-57,73};
static float islands[]={96,5,108,0,116,8,119,0,135,-2,151,-5,150,-11,128,-6,107,-9};
static float madag[]={45,-26,43,-18,50,-12,50,-20};
static float uk[]={-7,58,-3,59,2,51,-6,50};
static float jp[]={130,31,135,36,145,45,142,37};
template<int N>Coast contour(float(&p)[N]){return {N/2,p};}
bool earthLand(float x,float y){
 if(y<-71+4*sinf(.16*x))return true;
 const Coast lands[]={contour(asia),contour(africa),contour(northA),contour(southA),contour(aussie),contour(green),contour(islands),contour(madag),contour(uk),contour(jp)};
 for(auto pol:lands){
  bool inside=false;
  const float* pts=pol.points;
  for(int i=0,j=pol.n-1;i<pol.n;j=i++){
   float x1=pts[2*i],x2=pts[2*j],y1=pts[2*i+1],y2=pts[2*j+1];
   if((y1>y)!=(y2>y)&&x<x1+(x2-x1)*(y-y1)/(y2-y1))inside=!inside;
  }
  if(inside)return true;
 }
 return false;
}
struct Node {V n;float u,v,land;};
void livingWorld(Mesh&m,Pose a,float growth,float turn,Frame&F){
 static vector<Node> table;
 int h=138,w=276;
 if(table.empty()){
  Rand r(70);
  for(int j=0;j<=h;j++){
   float v=float(j)/h,y=(v-.5f)*PI;
   for(int i=0;i<=w;i++){
    float u=float(i)/w,x=(u-.5f)*tau;
    V n={cosf(y)*sinf(x),sinf(y),-cosf(y)*cosf(x)};
    float land=earthLand(360*(u-.5)+r(-1.22,1.25),180*(v-.5)+r(-.84,.84));
    table.push_back({n,u,v,land});
   }
  }
 }
 auto seedpoint=norm(V{.74,.61,-.71});
 for(auto p:table){
  auto n=a.vec(p.n);
  float d=dot3(p.n,seedpoint);
  float f=ease(.0,.26,growth-.43f*(1-d));
  auto k=m.add(a.p+n,n,Pen(0xede8db,f,PLANET),p.u,p.v,p.land);
  if(p.u>0&&p.v>0)m.quad(k-w-2,k-w-1,k,k-1);
 }
 Rand r(164);
 for(int j=0;j<490;j++){
  V d=r.dir();float sz=.066f*r(.23,1.15);
  bool large=j<30;
  if(large)sz=r(.112,.185);
  float l=dot3(d,seedpoint);
  float g=ease(.065,.36,growth-.434f*(1-l)-r(0,.087));
  float color=r();
  if(g<.01)continue;
  V p=norm(a.vec(d));float s=sz*g*len(a.x);
  if(dot3(p,norm(F.eye-a.p))<-.27)continue;
  V right=norm(cross3(p,Y));
  V q=a.pt(d)+p*(s*.074f);
  float tilt=.56f*sinf(F.t*2+j);
  daisy(m,q,p,rot(right,p,tilt*.26f),s,Pen(flora[int(color*9)],1),j,g,large?17:10,large);
 }
}
void helios(Mesh&m,Frame&F,V p,float size,float time){
 float f=ease(64.04,66.61,time);
 if(f<.001)return;
 for(int layer=0;layer<2;layer++)for(int i=0;i<16;i++){
  float a=(i+layer*.5f)*tau/16+.116f*time;
  V v=F.rt*cosf(a)+F.up*sinf(a),w=cross3(F.fw,v);
  float r=size*(1.22f+.076f*cos(3*a)+.157f*layer)*f;
  V b=p+F.fw*(.35f+layer*.54f)*size;
  V end=b+v*r*1.33f-F.fw*.3f;
  V mid=b+v*r*.79f+F.fw*size*.12f;
  V start=b+v*size*.36f;
  int c=layer?0xff6119:0xfeb433;
  m.strip(18,[&](float t){
   float width=(.024f+.231f*powf(max(0.f,sinf(t*PI)),.76f))*r;
   return pair<V,V>{bezier(start,mid,end,t),w*width};
  },Pen(c,1,PAINT),i*.77);
  for(int j=0;j<24;j++){
   float u=(j-12)/12.f;
   int cp=layer?(j%4?0xff7331:0xffb41e):(j%3?0xffdf37:0xfff8b4);
   V bend=mid+w*(u*r*.38f)-F.fw*.068f;
   streak(m,start+w*u*.03f,bend,end+v*(.07f*sinf(3.8f*j+i)*r)-F.fw*.028f,F.fw,r*.012f,Pen(cp,1),j*.132);
  }
 }
}
void stars(Mesh&m,Frame&F,float t){
 Rand r(4325);
 for(int j=0;j<930;j++){
  float d=r(30,72);
  V q=r.dir();
  V p=q*d;
  float s=r(.011,.121)*(.51f+.49f*wave(3.57f*t+443*j));
  Pen c(j%2?0xffe396:0x8decff,1,GLOW);
  if(dot3(F.fw,p)<0)continue;
  m.disc(p,F.rt*s,F.up*s,c,6);
  if(j%6==0){
   m.plane(p,F.rt*s*3.1f,F.up*s*.26f,c);
   m.plane(p,F.rt*s*.29f,F.up*s*3.5f,c);
  }
 }
}
void orbit(Mesh&m,Frame&F){
 float t=F.t,a=t-60.52f;
 bool rise=F.u.trail.w>.5f;
 float in=rise?ease(.48,2.96,a):ease(.14,2.35,a),out=ease(3.06,6.24,a),rush=ease(7.25,9.78,a),home=ease(10.16,13.07,a);
 float z=10.45f-5.54f*in+3.86f*out-3.79f*rush+4.12f*home;
 if(rise)z=mix(3.38f,9.77f,ease(.0,1.48,a))-4.65f*ease(1.39,3.14,a)+3.65f*out-3.46f*rush+3.79f*home;
 float angle=1.36f*in+.82f*out+1.54f*rush+.72f*home;
 V aim=V{float(.71*sin(a*1.61)*in*(1-out)),float(.422*in*(1-out)+.942*(rush-home)),0};
 V lens=norm(V{float(sinf(angle)),float(.34*cos(a*1.33)*(1-home)-.046),-cosf(angle)});
 V eye=lens*z;
 aim+=cross3(lens,Y)*(.67f*bell((a-3.31f)/1.06f)-.927f*bell((a-9.22f)/1.49f));
 if(rise){
  aim*=ease(1.12,2.32,a);
  if(t<61.92f){
   F.u.fx.w=1.f-ease(.05,1.39,a);
   F.u.spot.x=1.827f*2.86f/sqrtf(z*z-2.86f*2.86f);
  }
 }
 F.camera(eye,aim,1.827f,.177f*sinf(a*1.84f)*(1-home)*ease(.06,1.14,a));
 F.u.params.x=rise?ease(60.39,61.41,t):ease(60.65,62.42,t);
 F.u.sun=q4(norm(F.fw+F.up*.12f),.0);
 F.u.atm=Q{200,0,float(.34f+.27f*sinf(a*1.56f)),1.f};
 F.u.ctl.z=4;
 float grow=ease(61.04,65.71,t)*1.39f;
 float turn=.89f-a*.436f;
 Pose world=Pose{}.turn(Z,-.36f).turn(Y,turn).scl(2.86f);
 livingWorld(m,world,grow,turn,F);
 helios(m,F,O,2.86f,t);
 stars(m,F,t);
 for(int i=0;i<7;i++){
  float age=a-.263f-i*.512f;
  V p=world.pt(norm(V{float(.4+.34*cos(i*4.42)),float(.38+.81*sinf(i*2.98)),float(-.64+.46*cosf(i))}));
  burst(m,F,p,age,.61f+.581f*min(i,2),843+i,i%3,104);
 }
 float open=ease(61.06,62.0,t);
 float turnUp=ease(66.71,68.35,t);
 float distance=min(1.61f,z-3.08f);
 float exit=ease(72.35,73.43,t);
 float blend=rise?ease(0,1.18,a):1;
 // Carry the outgoing crane's screen-space position and size through a reframed cut.
 float carry=(1.f-blend);
 float scale=1.f+carry*(F.u.trail.x-1.f);
 float drift=F.portrait*carry;
 V offset=F.screen(.49f*sinf(2.21f*a)*(.66f+.61f*turnUp)+carry*F.u.trail.y-.23f*scale*drift,
                   .385f*cosf(1.833f*a)*scale+carry*F.u.trail.z,distance);
 float sc=mix(.231f/1.827f,.261f*(1.21f-.45f*open+.23f*rush)/1.61f,blend)*(1-exit)*distance*scale*(1.f+.27f*drift);
 V flight=norm(F.fw+.41f*F.rt*sinf(a*2.24f)*blend+F.up*mix(.097f,.21f,blend));
 float phase=6.53f*t+.76f*a+1.86f*drift;
 if(sc>.0001)crane(m,F,offset,flight,sc,.39*sinf(a*2.94),phase);
 if(turnUp>0){
  // Spiral flock, with an inclined orbit around the world, then a pass across the camera.
  V axis=norm(F.up+.35f*F.rt-.51f*F.fw),right=norm(cross3(axis,F.fw)),ahead=cross3(axis,right);
  for(int i=0;i<87;i++){
   Rand r(i+511);
   float phi=(t-67.13f)*(1.36f-.0036f*i)+r(-.12,.12f)-i*.026f;
   float s=r(3.43,4.19);
   float y=.146f*sin(i*234.24+t*3.76)+.46f*r(-1.,1.);
   V dir=right*cosf(phi)+ahead*sinf(phi);
   V p=dir*s+axis*y;
   float depth=dot3(p-F.eye,F.fw);
   float w=r(.086,.213)*turnUp*ease(.57,2.74,depth)*(1-.44f*home);
   if(w<.001)continue;
   Pen c(i%3?0xfffcdd:flora[i%9],1,LIT);
   swiftBird(m,p,norm(cross3(axis,dir)),w,sinf(7.29f*t+i*4.f),c,axis);
  }
  for(int j=0;j<37;j++){
   Rand r(j+11);
   float u=(t-68.79f-r(-.68,.67)-j*.034f)/2.64f;
   if(u<=0||u>=1)continue;
   float depth=r(.54,1.04)*distance;
   float x=mix(-2.28f,2.51f,u);
   float y=.29f*sinf(5.3f*u+1.57f)+x*.21f+r(-.34,.37);
   V p=F.screen(x,y,depth);
   V travel=norm(F.rt+F.up*(.23f+.35f*cosf(5.3f*u+1.57f))+F.fw*.31f);
   V vup=norm(F.up-F.fw*.82f);
   float w=r(.032,.091)*depth*ease(73.64,73.11,t);if(w<.001)continue;
   swiftBird(m,p,travel,w,sinf(7.46f*t+4*j),Pen(j%4?0xfff5d9:flora[j%9],1,LIT),vup);
   if(j%4==0&&t<73.57)streak(m,p-F.rt*.68f+F.up*.131f,p-F.rt*.24f,p,F.fw,.0047f*ease(73.57,73.10,t),Pen(warm[j%7],1),j);
  }
 }
 for(int j=0;j<4;j++){
  float b=j*1.57f+.402f*t;
  V d=F.rt*cosf(b)+F.up*sinf(b);
  burst(m,F,d*3.26f+F.fw*.59f,t-70.36f-j*.511f,2.64,78+j,2,96);
 }
 petals(m,F,212,1.76,90,open*(1-home));
}
