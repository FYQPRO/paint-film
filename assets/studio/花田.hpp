void grassland(Mesh&m,bool high){
 Rand r(63);alps(m,300,false);
 m.plane(O,X*208,Z*209,Pen(0xfffaf7,0,SOIL));
 for(int s:{-1,1}){
  for(int j=0;j<56;j++)for(int i=0;i<=22;i++){
   float x=s*(6.f+i*3.5f),z=-121+4.64f*j;
   float y=sin(.17f*x+.011f*z)*1.4f+2.85f*sinf(z*.12f+x*.025f)+r(-.58,.42);
   auto id=m.add(V{x,-.14f+ease(8,58,abs(x))*(3.27f+y+(high?.0f:.6f)),z},Y,Pen(0xdaf2c4,0,SOIL));
   if(j&&i)m.quad(id-24,id-23,id,id-1);
  }
  for(int j=0;j<360;j++){
   float x=r(22,76),z=r(-77,98),y=ease(8,58,x)*(1.48f+sinf(z*.12f+x*s*.025f)*2.75f);
   pine(m,V{x*s,y,z},r(2.55,10.88),r,j%11==0);
  }
 }
}
void wildField(Mesh&m,Frame&F,int seed,bool sunflowers){
 Rand r(seed);
 float t=F.t;
 // Far petals are batched two-triangle brush imprints. Near blooms have sculpted centres and petals.
 for(int i=0;i<9000;i++){
  float x=r(-17,17),z=r(-78,83),sz=r(.09,.44),l=r(.39,1.56);
  V o={x,0,z};
  float d=dot3(o-F.eye,F.fw);
  int c=sunflowers?(i%5?0xffbf05:0xfa771a):flora[i%9];
  if(d>47||d<-.36||abs(dot3(o-F.eye,F.rt))>d*1.39+4)continue;
  float open=1;
  if(sunflowers)open=ease(46.12,47.05,t)*ease(z-.84f,z+1.3f,F.u.params.y-3-abs(x)*.67f);
  if(open<=.005)continue;
  float tall=sunflowers?(2.39f+sin(z*.19f+x*.41f)*.58f):.71f;
  sz*=open*(sunflowers?1.49f:.94f);
  V head=o+Y*(l*tall*open)+X*open*(.13f*sinf(2.17f*t+z*.73f+x*.22f));
  V ax=norm(V{.53f*sinf(i*43.5f),.81f+.39f*cosf(i*.412f),-1.f});
  V right=norm(cross3(ax,Y)),up=cross3(right,ax);
  if(d<24||i%4==0){
   m.tri(o-X*.027f,head,o+X*.027f,0x207044);
   m.tri(mix(o,head,.4f),head-Y*sz*.97f,head+(i%3?X:-X)*sz*1.11f,0x488e36);
  }
  if(d>18||(i%3!=0&&d>7)){
   m.plane(head,right*sz,up*sz,Pen(c,0,19),float(i));
  }else{
   daisy(m,head,ax,right,sz,Pen(c),i,open,sunflowers?16:10,d<11&&i%3==0);
  }
 }
}
void tank(Mesh&m,V o,float yaw,float s,int seed,float t,float into){
 Pose p=Pose{o}.turn(Y,yaw).scl(s);
 V x=p.x,y=p.y,z=p.z;
 int body=0xf4b53b;
 Pen tire=0x443448,hub=0x934531;
 for(int j:{-1,1}){
  V a=p.pt(V{1.386f*j,.619f,0});
  m.block(a,x*.39,y*.56,z*2.53f,tire);
  for(int i=-3;i<=3;i++){
   V q=a+z*i*.781f+x*j*.37f;
   m.frustum(q,q+x*.17f*j,.46*s,.46*s,hub,14);
   m.disc(q+x*.182f*j,z*.29f,y*.29f,body,14);
   m.disc(q+x*.191f*j,z*.114f,y*.114f,tire,8);
  }
  for(int i=-8;i<=8;i++){
   m.block(a+z*i*.293f-Y*s*.34f,x*.432f,y*.14f,z*.038f,0x74443a);
  }
  for(int i:{-1,1})m.frustum(a+z*2.52f*i-x*.41f,a+z*2.52f*i+x*.42f,.548*s,.54*s,tire,14);
 }
 m.block(o+y*1.08f,x*1.83f,y*.315f,z*2.97f,body);
 m.block(o+y*1.4f,x*1.91f,y*.086f,z*3.03f,0xffdc76);
 for(int j:{-1,1})for(int i:{-1,1})m.ball(p.pt(V{j*1.45f,1.21f,i*2.98f}),.158f*s,0xf1f2cd);
 m.frustum(o+y*1.49f,o+y*2.34f,1.58*s,1.094*s,0xe9972a,9);
 m.frustum(o+y*2.26f,o+y*2.52f,.61*s,.59*s,0x925345,10);
 V dir=norm(-z*.86+x*((o.x<0)?1.f:-1.f)*.72f+y*(.197f+.54*into));
 V a=o+y*1.98f+dir*1.13f*s,b=a+dir*s*3.64f;
 m.frustum(a,b,.169*s,.126*s,0xcc722a,10);
 m.frustum(b-dir*.42*s,b,.22*s,.22*s,0xa84b1c,12);
 m.disc(b+dir*.006f,x*.132f,y*.132f,0x2d1832,12);
 m.rod(o+y*2.18f+x*.68f,o+y*4.33f+x*.68f-z*.411f,.019*s,0x313144);
 m.disc(o+Y*.018f,z*3.6f,x*2.32f,0x918063,23);
 if(into>0){
  daisy(m,b+dir*.071f,dir,X,s*1.16f*into,Pen(0xffb100,1),seed,into,24);
  for(int i=0;i<7;i++){
   V pos=o+radial(i*2.694f)*1.38f*s;
   V top=pos+Y*(2.37f+.52f*sinf(i*41.45f))*s*into;
   m.frustum(pos,top,.04*s,.02*s,Pen(0x247431,1));
   daisy(m,top,norm(-Z+X*sinf(i*3.43f)+Y*.46),X,s*.58f*into,Pen(flora[i],1),seed+i,into);
  }
 }
}
void valley(Mesh&m,Frame&F){
 float t=F.t,a=t-34.87f;
 float climb=ease(.0,1.98,a);
 V cam=V{float(3.84*sinf(1.13f*a)*climb),float(3.26+4.88*bell((a-1.23)/.764)+2.45*ease(4.3,6.5,a)),float(-63+13.15*a)};
 float tilt=.31f*ease(.95,.0,a)-.283f*bell((a-1.76)/.921)-.076f*climb+.053f*sinf(a*2.85);
 F.camera(cam,cam+Z+Y*tilt+X*.173f*cosf(1.13f*a),1.689f,.138f*sinf(a*2.127f)*ease(0,1.5,a));
 F.u.sun=q4(norm(Z+Y*.299f-X*.167f),1);
 F.u.atm=Q{236,0,ease(.4,5.7,a)*.94f,0};
 F.u.ctl.z=1;F.u.params.x=ease(-.1,.543,a);
 F.u.params.y=cam.z+2+151*ease(-.2,4.58,a);
 F.u.fx.x=.569f*bell(a/.158f);
 burst(m,F,F.screen(0,.27,8.72),a+.064f,21.6,51,0,573);
 wildField(m,F,93,false);
 Rand r(2093);
 for(int i=0;i<240;i++){
  V p=V{r(-12,12),r(-.64,8.5),-53+r(-1,1)};
  float speed=r(4,13),w=r(.19,.56);
  if(a>1.24)break;
  V q=p+norm(p-V{0,3,-53})*(speed*a)+Y*(speed*a-6.f*a*a);
  Pose h=Pose{q}.turn(Y,a*r(1,6)).turn(X,a*r(-4,4));
  float v=w*ease(1.24,.68,a);
  m.block(q,h.x*v,h.y*v*.59f,h.z*v*.53f,Pen(i%4?warm[i%7]:cool[i%7]));
 }
 r=Rand(619);
 for(int j=0;j<11;j++){
  float z=-31+j*5.95;
  float x=3.84f*sinf(1.13f*(z+63)/13.15f)+(j%2?1:-1)*r(4.62,7.58);
  V p=V{x,0,z};
  float age=t-35.56f-j*.399f;
  float f=ease(.0,.41,age);
  if(f<=0)continue;
  V h=p+Y*(f*(3.+1.94*sin(j*7.6)))+X*.29f*sinf(t*2.3f+j);
  m.frustum(p,h,.116,.067,Pen(0x3c973d,1));
  daisy(m,h,norm(-Z+Y*.3f-X*x*.061f),X,2.84f*f,Pen(flora[j%9],1),j,f,18);
  burst(m,F,h,age,4.66f,j+14,2,89);
 }
 arcs(m,F,V{-4.5,0,-23},t-36.21,6.1,5,0);
 arcs(m,F,V{3.91,0,1.9},t-38.11,5.91,9,1,8);
 float k=ease(.16,1.98,a);
 if(k>0)crane(m,F,F.screen(.29f*cosf(a*2),.246f*sinf(a*1.9)+.018f,mix(9.2f,4.61f,k)),norm(F.fw+Y*.16f+.28f*X*sinf(a*1.79f)),1.236*k,-.28*cos(a*2.1),t*7.1f);
 petals(m,F,156,2.44,83);
 glints(m,F,V{0,3,cam.z+21},V{12,5,20},247,12);
}
void field(Mesh&m,Frame&F){
 float t=F.t,a=t-41.42;
 float climb=ease(3.1,5.61,a),v=ease(6.91,8.9,a);
 float y=3.34+5.78f*climb-2.07f*v+1.05f*sinf(a*1.84f);
 float z=-65.77+11.86f*a;
 V cam=V{float(2.04*sinf(2.01*a)),y,z};
 float elev=.033f-.314f*climb+.54f*v;
 F.camera(cam,cam+Z+X*.159f*cosf(a*2.01f)+Y*elev,1.78,.104f*sinf(a*2.013));
 F.u.ctl.z=1;
 F.u.params.y=z+5.6f+7.43f*ease(.11,3.11,a)+159.f*ease(5.61,8.42,a);
 F.u.params.x=ease(2.97,5.13,a);
 F.u.atm.x=216;F.u.atm.z=.195f;
 F.u.sun=q4(norm(Z+Y*.207+X*.198),1);
 for(int j=0;j<11;j++){
  float x=(j%2?1:-1)*(7.26f+1.54f*sinf(7.54f*j)),zz=-50+8.78*j;
  float f=ease(zz-3,zz+5,F.u.params.y);
  V p=V{x,0,zz};
  tank(m,p,.36f*sinf(j*4.3f),1.24f,27+j,t,f);
  fume(m,p+X*x*.48f,1.87,t,j+1,1-f);
  burst(m,F,p+Y*3.16f,t-(41.86+j*.677),6.62f,39+j,j%3,117);
  if(j<6)barricade(m,p+V{float(j%2?2.74:-2.74),0,4},1.85,.31);
 }
 wildField(m,F,37,true);
 for(int j=0;j<39;j++){
  V q=V{float(3.75*cos(j*3.9)),0,float(-54+j*2.32)};
  float f=ease(q.z-1,q.z+4,F.u.params.y);
  if(f>0)arcs(m,F,q,t-(41.68+j*.194f),1.31,52+j,j%2,2);
 }
 V p=F.screen(.24f*sinf(a*2.01f),-.073f+.247f*sinf(a*2.35f),5.13f+.8*sinf(a*1.4));
 crane(m,F,p,norm(F.fw+Y*.136f+X*.24f*cosf(a*1.91f)),1.149f,-.395f*cosf(a*1.97f),7.07f*t);
 burst(m,F,V{0,5.4f,42.8f},t-49.44,19.22,67,0,311);
 petals(m,F,170,2.61,64,ease(.3,5.26,a));
 glints(m,F,V{0,5,z+16},V{13,6,15},300,8,1.19f);
}

// Standalone opening, starting with undyed paper instead of a burst from the previous shot.
void flowerSweep(Mesh& m,Frame& f,int seed){
 // 纸鹤先俯冲，尾带扫到花尖后，色彩才扩散。
 float t=f.t,z=-42.f+8.4f*t;
 float x=.59f*cosf(2.55f*t+.3f);
 float dip=bell((t-.43f)/.24f);
 V p={x,1.97f-.61f*dip+.26f*sinf(4.6f*t),z};
 V eye={x*.26f,3.14f+.44f*ease(.9,1.96,t),z-5.18f};
 f.camera(eye,eye+Z-Y*(.146f+.072f*ease(.4f,1.8f,t)),1.98,.041f*sinf(t*2.88f));
 f.u.sun=q4(norm(Z+Y*.365f-X*.105f),1);
 f.u.atm=Q{234,0,ease(.7,1.85,t)*.79f,0};
 f.u.ctl.z=2;
 f.u.spot=q4(p-Z*.83f,0);
 f.u.params.y=-3.8f+15.9f*ease(.25f,.99f,t)+134.f*ease(.89f,1.87f,t);
 f.u.params.x=ease(1.04,1.78,t);
 wildField(m,f,seed,false);
 for(int j=0;j<8;j++){
   float s=j%2?1.f:-1.f;
   V foot={s*(1.93f+.17f*cosf(j)),0,-42.4f+j*2.76f};
   V tip=foot+Y*(1.12f+.38f*sinf(j*1.5f))+X*(.16f*cosf(j+t*2.34f));
   m.frustum(foot,tip,.025,.018,Pen(0x3a7c44));
   daisy(m,tip,norm(-Z+Y*.43f-X*s*.34f),X,.57f,Pen(flora[j]),j,1,14);
 }
 float color=ease(.13f,.38f,t);
 auto first=m.vs.size();
 crane(m,f,p,norm(Z-X*.17f*sinf(2.55f*t+.3f)+Y*.064f),.93f,-.205f*sinf(2.55f*t+.3f),t*7.58f+.34f);
 for(auto k=first;k<m.vs.size();k++)m.vs[k].c.w=color;
 if(t>.44f)burst(m,f,V{-.14f,.68f,-39.1f},t-.44f,1.49f,seed,0,44);
}
