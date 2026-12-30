// Village on two banks. All units are metres, +Y up, +Z along the canal.
void pine(Mesh&m,V p,float s,Rand& r,bool snow=false){
 V top=p+Y*s+X*s*r(-.065,.065);
 V a=top-p;
 m.tri(p-X*(s*.03f),top,p+X*(s*.03f),0x542c24);
 int shade[]={0x113b4a,0x154259,0x112444,0x006e62,0x387267};
 Pen c=shade[r.pick(5)];
 for(int j=0;j<3;j++){
  float u=.1+j*.23;
  float rad=s*(.18-.037*j);
  V t=mix(p,top,.55f+.225f*j),b=p+a*u;
  m.frustum(b,t,rad,0,c.shade(.84+.13*j),5,false);
  if(snow)m.frustum(mix(b,t,.47f)-Z*.02f,t+Y*.08f,rad*.58,0,0xe7edff,5,false);
 }
}
float terrain(float x,float z){
 float a=fabsf(x);
 return .55+max(0.f,a-34.f)*(.24+.065*cosf(z*.139)+.067*sinf(x*.31))+.9*sin(z*.128+x*.271)*ease(32,61,a);
}
void alps(Mesh &m,int seed,bool town){
 Rand r(seed);int count=town?2:3;
 for(int k=0;k<count;k++){
  int w=218,h=25;
  float rd=k==0?194:(k==1?131:98);
  vector<float> H(w+1);
  for(int i=0;i<=w;i++){
   float a=mix(-1.89f,1.89f,float(i)/w);
   float peaks=11+38*bell((a-.57)/.177)+45*bell((a+.54)/.194)+26*bell((a+1.09)/.21)+41*bell((a-1.56)/.23)+32*bell((a+1.68)/.18);
   H[i]=k==0?peaks+6.f*sin(a*23.)+4.f*sin(a*54.)+r(-3.,4.):k==1?11+4.*sin(11*a)+2.*cos(29*a)+r(-.8,.8):4+3.*sin(7*a)+r(-.6,.6);
   H[i]=max(6.f,H[i]);if(k==0)H[i]*=1.2;
  }
  for(int j=0;j<=h;j++)for(int i=0;i<=w;i++){
   float v=float(j)/h,a=mix(-1.89f,1.89f,float(i)/w);
   float r1=rd-(1-v)*(k==0?57.f:30.f)+8*sinf(a*18+.5*v)+r(-2.,2.);
   float y=mix(-1.f,H[i],v)+r(-.55,.55);
   V p=V{sinf(a)*r1,y,cosf(a)*r1+(town?30.f:0.f)};
   V n=norm(V{float(.63*sin(42*a+v*1.4)+.42*sin(a*13.)+r(-.22,.22)),.55f,-.53f});
   auto id=m.add(p,n,k?Pen(k==1?0x474f9a:0x284c71):Pen(0xffffff,0,ROCK),y/65.f+.08f*v+.085*sinf(a*36+v*2.));
   if(i&&j)m.quad(id-w-2,id-w-1,id,id-1);
  }
 }
 for(int i=0;i<780;i++){
  float a=r(-1.61,1.61),l=r(town?109:73,town?138:119);
  V p=V{sinf(a)*l,r(-.5,5.5),cosf(a)*l+(town?30.f:0.f)};
  pine(m,p,r(3,13),r,i%11==0);
 }
}
void villageHills(Mesh&m){
 Rand r(8);
 for(int side:{-1,1}){
  for(int j=0;j<=55;j++)for(int i=0;i<=27;i++){
   float x=side*(27+i*3),z=-128+5*j;
   auto id=m.add(V{x,terrain(x,z),z},Y,Pen(0x91a4c4,0,SOIL));
   if(i&&j)m.quad(id-29,id-28,id,id-1);
  }
  for(int i=0;i<1400;i++){
   float x=side*r(37,105),z=r(-126,118);pine(m,V{x,terrain(x,z),z},r(2,8),r,i%5==0);
  }
 }
}
void pane(Mesh&m,V o,V x,V y,int light,bool detail){
 V a=norm(cross3(x,y));if(a.z>0||fabs(a.x)>.55)a=-a;
 V d=norm(x)*.055,e=norm(y)*.044;
 m.plane(o,x+d,y+e,0x392539);
 m.plane(o+a*.012f,x,y,Pen(light,0,GLASS));
 if(detail){
  m.plane(o+a*.027f,d*.39f,y,0x643733);m.plane(o+y*.17f+a*.027f,x,e*.56f,0x753332);
  m.plane(o-y+a*.025f,x+d*2,e,0xffdf9d);
 }
}
void cottage(Mesh&m,V loc,float w,float h,float deep,int face,Rand&r,int lod){
 int wall[]={0xf3bb6f,0xffddb0,0xe37747,0xf9d4a1,0xcf6c67,0x64acca,0xe59577,0xffda84,0xbda1bf,0xe0a450};
 int tile[]={0x933746,0xa64843,0xbf3a25,0x246183,0x3d4566,0x347592,0xd65629,0xa45346};
 V x=Z*(float)face,z=X*(float)-face,y=Y;
 V a=loc+x*(-.5f*w),b=a+x*w;
 V top=loc+y*h,front=top+Y*(.394f*w);
 Pen c=wall[r.pick(10)],roof(tile[r.pick(8)],0,TILE);
 m.block(loc+Y*(h*.5)+z*(deep*.5),x*(w*.5),Y*(h*.5),z*(deep*.5),c);
 m.tri(a+Y*h,b+Y*h,front,c);m.tri(a+Y*h+z*deep,b+Y*h+z*deep,front+z*deep,c);
 for(int k:{-1,1}){
  V e=top+x*(k*(.5f*w+.21f))-y*.135f;
  m.quad(e-z*.24f,e+z*(deep+.24f),front+z*(deep+.24f),front-z*.24f,roof.shade(k>0?.96:1.25));
  m.rod(e-z*.2f,e+z*deep,.124,0x5d3546,4);
  m.rod(e-z*.255f,front-z*.255f,.097f,0xffd5a1,4);
 }
 m.block(top+z*deep*.67f+x*(.24f*w)+y*(.15f*w),x*.24f,y*(.26f*w),z*.27f,0x974432);
 if(lod==2)return;
 int floors=max(1,int(h/2.62f)),bays=max(2,int(w/1.85f));
 int window[]={0x173059,0x125d91,0xfdb233,0xffcb61,0x1b2850,0x553663};
 for(int i=0;i<floors;i++){
  float fy=(i+.56f)*h/floors;
  for(int j=0;j<bays;j++){
   V p=a+x*((j+.5f)*w/bays)+Y*fy-z*.055f;
   float width=(i==0?.346f:.244f)*w/bays;
   if(!i&&!j)m.plane(p-y*.41f,x*(width*.97f),y*1.19f,0x59273a);
   else pane(m,p,x*width,y*(i==0?.87f:.67f),window[r.pick(6)],!lod);
   if(!lod&&i&&r()<.49f){
    m.block(p-y*.63f-z*.13f,x*(width+.19f),y*.108f,z*.18f,0x462e44);
    for(int l=-2;l<=2;l++)m.plane(p-y*.43f-z*.27f+x*(l*.193f),x*.139f,y*r(.096,.19),flora[r.pick(4)]);
   }
  }
  if(!lod){
   m.block(a+x*w*.5f+y*((i+1)*h/floors)-z*.09f,x*w*.5f,y*.064f,z*.083f,0xffdaac);
   for(int j=0;j<3;j++){
    V p=a+Y*fy+z*((j+.5f)*deep/3)-x*.04f*float(face);
    pane(m,p,z*.39f,Y*.63f,window[r.pick(6)],false);
   }
  }
 }
 m.disc(top+y*.64f-z*.1f,x*.384f,Y*.384f,0x403155,10);
 if(!lod){
  for(int k : {-1,1}){
   V p=loc+x*(k*(w*.5f-.15f))-z*.11f;
   m.block(p+y*(h*.5f),x*.075f,y*(h*.5f),z*.082f,0x794447);
   m.rod(p+Y*h,front-z*.1f-Y*.67f,.054f,0x5a3a46,5);
   for(int j=0;j<4;j++)m.plane(p-X*.06f*float(face)+y*(.33f+.395f*j),x*.22f,y*.13f,0xffdea7);
  }
  m.rod(top-z*.063f,front-z*.063f,.109,0x824539,5);
  Pen aw=flora[r.pick(6)];
  for(int j=0;j<11;j++){
   V p=a+x*(w*(j+.5)/11)+y*2.57f-z*.549f;
   m.plane(p,x*(w/22),z*.51f+Y*.26f,j%2?aw:Pen(0xffedbe));
   m.plane(p-z*.51f-Y*.36f,x*(w/22),Y*.11f,j%2?aw:Pen(0xffedbe));
  }
 }
}
void arch(Mesh&m,V o,float w,float height,Pen p){
 float rad=w*.5;m.rect(o+Y*(height-rad)*.5f,V{w,height-rad,0},p);
 m.disc(o+Y*(height-rad),X*rad,Y*rad,p,18);
}
void basilica(Mesh&m,V o){
 Pen stone=0xffdb9d,dark=0x914024,trim=0xffebb3,roof(0x137286,0,TILE);
 m.box(o+Y*6+Z*4,V{15,12,8},stone);m.tri(o-X*7.5f+Y*12,o+Y*18,o+X*7.5f+Y*12,stone);
 for(int i:{-1,1}){
  V a=o+X*(i*7.f)-Z*1.3f;
  m.box(a+Y*8+Z*2,V{4.4,16,4.4},stone);
  for(float h:{.42f,4.7f,11.7f,15.7f})m.box(a+Y*h+Z*2,V{4.8f,.28f,4.8f},trim);
  for(int k:{-1,1}){
   V b=a+X*(k*1.88f);
   m.box(b+Y*7.65f-Z*.27f,V{.37,15.3,.43},trim);
   for(int j=0;j<4;j++)m.box(b+Y*(4.25f+j*2.88f)-Z*.3f,V{.55,.44,.53},stone);
   arch(m,a+X*(k*.6f)-Z*.29f+Y*12.4f,.79,2.66,0x382b4b);
   arch(m,a+X*(k*.55f)-Z*.24f+Y*6.44f,.61,3.15,0x30586d);
  }
  m.frustum(a+Y*16+Z*2,a+Y*24+Z*2,3.24,.01,roof,8);
  for(int j=0;j<8;j++)m.rod(a+Y*16+Z*2+radial(j*PI/4)*3.24f,a+Y*24+Z*2,.054,0xffbf4a,4);
  m.ball(a+Y*24+Z*2,.29,0xfdb445);
  m.rod(a+Y*24+Z*2,a+Y*25.5f+Z*2,.068,0xfdb445);
  m.rod(a+Y*25+Z*2-X*.41f,a+Y*25+Z*2+X*.41f,.062,0xfdb445);
  for(int k=0;k<11;k++){
   float h=5.2f+.55f*k;
   for(int sx:{1,-1}){
    V mark=a-Z*.24f+Y*h+X*(1.49f*sx);
    m.rect(mark,V{.395f,.465f,0},k%2?0xe8b079:0xffdfb0);
   }
  }
  for(int k:{-1,1}){
   for(int l=0;l<3;l++)m.rod(a+Y*6.61f+X*(k*.55f-.17f+l*.17f)-Z*.29f,a+Y*9.174f+X*(k*.55f-.17f+l*.17f)-Z*.29f,.018f,0xf9b849,4);
   m.rod(a+Y*13.f+X*k*.595f-Z*.312f,a+Y*14.61f+X*k*.595f-Z*.312f,.075f,0xffcc45,5);
   m.rod(a+Y*13.261f+X*(k*.595f-.21f)-Z*.33f,a+Y*13.261f+X*(k*.595f+.21f)-Z*.33f,.052f,0xffe8a4,5);
   arch(m,a+Y*.218f+X*(k*.86f)-Z*.241f,.61f,2.17f,0x743d49);
  }
  m.disc(a-Z*.31f+Y*4,X*.82f,Y*.82f,dark);m.disc(a-Z*.36f+Y*4,X*.69f,Y*.69f,trim);
  m.rod(a-Z*.4f+Y*4,a-Z*.4f+Y*4.51f,.046,dark);m.rod(a-Z*.4f+Y*4,a-Z*.4f+Y*4.1f+X*.44f,.048,dark);
  for(int k=0;k<12;k++){
   float t=k*PI/6;
   V d=Y*cosf(t)+X*sinf(t);
   m.rod(a+Y*4+d*.545f-Z*.39f,a+Y*4+d*.65f-Z*.39f,.021f,dark,4);
  }
  m.rod(o+Y*18.1f-Z*.1f,o+Y*11.8f+X*(8.f*i)-Z*.1f,.23,dark);
 }
 m.rod(o+Y*17.9,o+Y*19.52,.09,dark);
 for(int k=0;k<4;k++)arch(m,o+Y*.02f-Z*(.1f*k+.05f),5-k*.53,6-k*.42,k%2?Pen(0x592447):Pen(0xf4a342));
 for(int i:{-1,1})arch(m,o+Y*1.37f+X*(3.88f*i)-Z*.018f,1.04,4.58,0x006181);
 for(int j:{-1,1}){
  m.box(o+X*(2.67f*j)+Y*2.12f-Z*.338f,V{.22,4.29,.24},trim);
  m.box(o+X*(4.83f*j)+Y*6-Z*.316f,V{.25,12,.29},0xf5b780);
  for(int i=0;i<14;i++){
   m.rect(o+X*(1.46f*i/14*j)+Y*2.12f-Z*.388f,V{.026,3.97,0},0x79313c);
  }
  V pane=o+X*(3.87f*j)-Z*.111f;
  m.rod(pane+Y*1.36f,pane+Y*6.13f,.04f,0xffcd61,4);
  for(int k=0;k<4;k++)m.rod(pane+Y*(2.29f+k*.85f)-X*.54f,pane+Y*(2.29f+k*.85f)+X*.54f,.039,trim,4);
  m.ball(o+X*(j*.22f)+Y*1.94f-Z*.442f,.097f,0xfbb142);
 }
 m.rod(o+Y*.03f-Z*.401f,o+Y*4.77f-Z*.401f,.024f,dark,4);
 for(int j=0;j<19;j++){
  float h=j*PI/18;V d=X*cosf(h)+Y*sinf(h);
  m.disc(o+Y*3.48f+d*2.193f-Z*.418f,X*.072f,Y*.072f,0xffdf7f,8);
 }
 for(int k=0;k<7;k++){
  float y=13.68f+k*.46f;
  m.rod(o-X*(4.54f-.6f*k)+Y*y-Z*.025f,o+X*(4.54f-.6f*k)+Y*y-Z*.025f,.032,0xebb36e,5);
 }
 m.disc(o+Y*15.52f-Z*.167f,X*.86,Y*.86,dark);
 m.disc(o+Y*15.52f-Z*.187f,X*.662,Y*.662,0x234263);
 for(int i=0;i<7;i++){
  float a=tau*i/7;V d=X*cosf(a)+Y*sinf(a);
  m.tri(o+Y*15.52f-Z*.19f,o+Y*15.52f-Z*.19f+d*.67f,o+Y*15.52f-Z*.19f+rot(d,Z,.39f)*.37f,Pen(0xffc231,0,GLOW));
 }
 V q=o+Y*10.34f-Z*.24f;
 m.disc(q,X*3.5,Y*3.5,dark,44);m.disc(q-Z*.07f,X*3.21,Y*3.21,0x122445,44);
 m.ring(q-Z*.1f,X*3.33,Y*3.33,.09,0xffbd37,40);
 for(int i=0;i<16;i++){
  float t=tau*i/16;V d=X*cosf(t)+Y*sinf(t),e=cross3(d,Z);
  m.disc(q+d*2-Z*.14f,d*1.07f,e*.366f,Pen(flora[(i*2+1)%9],0,GLOW),12);
  m.disc(q-Z*.23f+d*3.36f,X*.088,Y*.088,0xfffb9f,8);
  m.rod(q-Z*.22f,q+d*3.22f-Z*.22f,.037,0xf8c366,4);
 }
 m.disc(q-Z*.26f,X*1,Y*1,0xff7822);m.disc(q-Z*.3f,X*.76,Y*.76,Pen(0xffec71,0,GLOW));
}
void lantern(Mesh&m,V q,float h){
 Pen p=0x1e223b;
 m.frustum(q,q+Y*h,.085,.048,p);m.frustum(q,q+Y*.54f,.18,.12,p);
 m.frustum(q+Y*h,q+Y*(h+.55f),.179,.241,Pen(0xffdd72,0,GLOW),5);
 m.frustum(q+Y*(h+.55f),q+Y*(h+.91f),.376,0,p,6);
 m.ball(q+Y*(h+.89f),.068,p,4);
}
void archedBridge(Mesh&m,float z,float base){
 for(int j=0;j<28;j++){
  float x=17.f*j/28-8.5,dx=17.f/28;
  auto top=[&](float x){return V{x,base+1.97f-.025f*x*x,z};};
  V a=top(x),b=top(x+dx);
  auto low=[&](V a){return a-Y*(.5f+1.55f*pow2(a.x/8.5f));};
  m.quad(a-Z,b-Z,low(b)-Z,low(a)-Z,j%2?0xc18b68:0xeab07e);
  m.quad(a-Z,b-Z,b+Z,a+Z,0xf9c391);
  for(int k:{-1,1}){
   m.rod(a+Z*k,b+Z*k,.081,0xffdb97,5);
   m.rod(a+Z*k,a+Z*k+Y*.75f,.043,0x392644,4);
   m.rod(a+Z*k+Y*.75f,b+Z*k+Y*.75f,.055,0x3c2c40,4);
  }
 }
}
void blossomTree(Mesh&m,V o,float s,int color,Rand&r){
 Pen wood=0x502840;
 V up=Y*s;
 m.frustum(o,o+up*.81f,s*.034,s*.014,wood,6);
 for(int i=0;i<9;i++){
  V v=radial(i*2.4f)*s*r(.09,.29);
  V a=o+up*r(.35,.6),b=o+up*r(.64,1)+v;
  m.frustum(a,b,.065,.03,wood,4);
  Pen leaf=Pen(color).shade(r(.84,1.22));
  for(int j=0;j<9;j++){
   V q=b+r.dir()*s*.12f;float size=s*r(.046,.119);
   m.ell(q,V{size,size*.714f,size},leaf.shade(r(.67,1.33)),3);
   Rand leaves(13+j*981+i*51);
   for(int k=0;k<10;k++){
    V offset=leaves.dir();
    V v=norm(cross3(offset,Y));
    V w=cross3(offset,v);
    V c=q+offset*V{size,size*.73f,size}*1.04f;
    m.plane(c,v*size*.204f,w*size*.094f,Pen(mix(leaf.rgb,col(0xffdc89),leaves(.03,.51)),0,PAINT),k*43+i);
   }
  }
 }
}
void city(Mesh&m){
 Rand rn(124);
 alps(m,177,true);villageHills(m);
 m.plane(Z*(-34.f),X*7.5,Z*140,Pen(0xfffeff,0,WATER));
 m.box(Y*(-1.f)+Z*119,V{203,3.6,100},0xdeb08e);
 for(int s:{-1,1}){
  m.box(X*(19.5f*s)+Z*(-20.f),V{26,2.6,230},0xe4aa88);
  m.box(X*(6.47f*s)+Y*1.28f-Z*20,V{.47,.23,217},0xffd3a2);
  for(int j=0;j<92;j++){
   V a=X*(6.56f*s)+Y*1.55f+Z*(j*2.1f-125.f);m.rod(a,a+Y*.53f,.04,0x47303b,4);m.rod(a+Y*.53f,a+Y*.53f+Z*2.1f,.032,0x64382e,4);
   if(j%4==1)lantern(m,a+X*.68f*s-Y*.26f,2.76f);
   if(j%4==2)blossomTree(m,a+X*2.23f*s-Y*.24f,rn(3.6,5.83),flora[rn.pick(8)],rn);
   if(j%3==0){
    V v=a+X*.16f*s+Y*.05f;m.box(v,V{.55,.33,1.9},0x9c3e29);
    for(int k=0;k<16;k++)m.tri(v+Z*rn(-.9,.9),v+Z*rn(-.9,.9)+X*rn(-.43,.42)+Y*rn(.32,.81),v+Z*rn(-.9,.9)+Y*.196f,flora[rn.pick(9)]);
   }
  }
  for(int lane=0;lane<=3;lane++){
   float z=-116;
   while(z<91){
    float w=rn(4.65,7.8);
    V p=X*(s*(12.f+lane*7.6f+rn(-.64,.32)))+Z*(z+w*.5f)+Y*(1.25f+max(0.f,lane*1.55f-.85f));
    cottage(m,p,w,rn(5.2,10.53),rn(5.2,7.5),-s,rn,lane==0&&z<75?0:lane==1?1:2);
    z+=w+rn(.06,.33)+(rn()<.094f?2.15f:0.f);
   }
  }
  for(int i=0;i<9;i++)cottage(m,V{s*(13.f+i*6),1.25f,82},6.2,rn(4.8,9.9),6,s,rn,1);
 }
 archedBridge(m,2,1.45);archedBridge(m,51,1.44);
 m.box(Z*74+Y*.24f,V{41,2.1,11},0xc78756);
 for(int i=0;i<6;i++)m.box(Z*(67.57f+i*.58f)+Y*(.12f+.228f*i),V{14,.27,.63},0xf9c986);
 basilica(m,Z*74+Y*1.3f);
}
