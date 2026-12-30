void barricade(Mesh&m,V p,float size,float angle){
 Pose a=Pose{p}.turn(Y,angle).scl(size);
 Pen steel=0x565164;
 V c=p+Y*size*.61f;
 for(V v:{norm(a.x+a.y),norm(a.x-a.y),norm(a.z)}){
  V f=norm(cross3(v,a.y)),k=cross3(v,f);
  m.block(c,v*size*.96f,f*size*.074f,k*size*.054f,steel);
  for(float s:{-1.f,1.f})m.block(c+k*s*.068f*size,v*size*.975f,f*size*.11f,k*size*.014f,0x999899);
 }
 for(int i:{-1,1}){
  V n=c+a.z*.175f*i;
  m.block(n,a.x*.195f,a.y*.198f,a.z*.033f,0x74777b);
  for(int j:{-1,1})for(int k:{-1,1})m.ball(n+a.x*j*.132f+a.y*k*.133f+a.z*.047f*i,size*.031,0x343236,3);
 }
 m.disc(p+Y*.008f,a.x*1.1f,a.z*.61f,0x979398);
}
void deadwood(Mesh&m,V p,V d,Rand&r,int n,float width){
 V b=p+d;
 m.frustum(p,b,width,width*.61f,Pen(0x342e38,0,BARK),6);
 if(n<1)return;
 for(int j:{-1,1}){
  V axis=norm(V{r(-.48,.49),r(-.31,.36),1});
  V di=rot(d,axis,j*r(.24,.93))*r(.52,.89)+Y*r(.0,.19);
  deadwood(m,p+d*r(.78,1),di,r,n-1,width*.61f);
 }
}
void fume(Mesh&m,V root,float s,float t,unsigned seed,float fade=1){
 if(fade<.001)return;
 Rand r(seed);
 for(int j=0;j<42;j++){
  float k=fract(j/42.f+t*.070f),a=k*18+j*56.2;
  V v=V{float(2.7*k*k+sin(a)*k*.79),k*7,float(cos(a)*.85*k)};
  float size=(.16f+.88*k)*r(.73,1.4)*ease(1,.86,k)*fade;
  V p=root+v*s;Pen c=Pen(0x544f53,0,SMOKE).shade(r(.59,1.26)+.21*sin(a));
  m.ell(p,V{1,.94,1.15}*(size*s),c,6);
 }
}
void ruins(Mesh&m){
 Rand r(741);
 m.plane(O,X*94,Z*96,Pen(0xf1efea,0,SOIL));
 for(int s:{-1,1}){
  for(int i=0;i<19;i++){
   float x=s*(1.15f+i*.86f);
   float high=1.5f+2.8f*wave(i*.643+s*.86)+.73f*sin(i*13.f+1.8f*s)+r(-.61,.8);
   for(int j=0;j<high*2.77;j++){
    if((i==4||i==5||i==11)&&j>3&&j<9)continue;
    V o=V{x+s*(j%2)*.43f,.18f+.36f*j,7.f+s*.67f+.046f*i};
    Pen c=Pen(0xbebbc4).shade(r(.7,1.31));
    m.box(o,V{r(.813,.86),r(.331,.356),r(.52,.68)},c);
   }
   for(int j=0;j<7;j++){
    V v=V{x,r(-.04,.34),r(4.33,6.9)};
    Pose a=Pose{v}.turn(Y,r(0,tau)).turn(Z,r(-1,1));
    m.block(v,a.x*r(.16,.46),a.y*r(.15,.25),a.z*r(.12,.38),Pen(0xaeacb2).shade(r(.5,1.3)));
   }
  }
  for(int i=0;i<14;i++){
   float h=r(1.,8.),x=(i+1.11f)*2.66f*s,z=r(14,29);
   V v=V{x,0,z};m.box(v+Y*h*.5f,V{3,h,3},Pen(0x9a979f).shade(r(.72,1.3)));
   for(int j=0;j<int(h/2);j++)for(int k:{-1,1}){
    V a=v-Z*1.52f+Y*(1.28f+1.99f*j)+X*k*.61f;
    m.rect(a,V{.69,.94,0},0x222337);
    m.rect(a-Z*.02f,V{.042f,1,0},0xbabebd);
   }
   m.frustum(v+Y*h,v+Y*(h+2.68f),2.31f,.02f,0x3c3942,4);
  }
  for(int j=0;j<4;j++)barricade(m,V{s*(2.65f+1.23f*j),.01f,3.9f-j*2.07f+r(-1,1)},r(.73,1.51),r(-.39,.45));
  for(int j=0;j<7;j++){
   V p=V{s*r(4.8,14),.0f,r(-2,11)};
   deadwood(m,p,Y*r(1.01,3.37)+X*r(-.56,.44),r,4,.156);
  }
  for(int j=0;j<56;j++){
   V p=V{s*r(2.35,12),0,r(-4.1,5.13)};float size=r(.03,.25);
   m.ell(p,V{1,.6,.95}*size,Pen(0xb9b7aa).shade(r(.5,1.36)),3);
  }
  for(int j=0;j<4;j++){
   V p=V{float(s*(4.58+j*4.71)),0,r(9,15.3)};
   m.rod(p,p+Y*7+X*s*.86f,.13,0x31303b);
   m.rod(p+Y*6.54f-X*.23f,p+Y*6.54f+X*(1.5f*s),.081,0x2f3145);
  }
 }
 for(int i=0;i<220;i++){
  V p=V{r(-9,9),.004f,r(-6,7)};
  if(fabs(p.x)<1.85&&r()<.63)continue;
  m.plane(p,X*r(.02,.22),Z*r(.004,.03),Pen(0x93918b).shade(r(.55,1.31)));
 }
 for(int i=0;i<12;i++){
  float side=i%2?-1:1;
  V p=V{-.17f-i*.114f+side*.1f,.007f,-.31f*i-.24f};V f=norm(Z+.38f*X);
  m.disc(p,cross3(Y,f)*.064f,f*.118f,0x868084,8);
  for(int j=-2;j<=2;j++)m.plane(p+f*.037f*j+Y*.002f,cross3(Y,f)*.054f,f*.006f,0xe5ded9);
 }
 for(int i=0;i<3;i++){
  m.line(23,[&](float t){
   return V{mix(-8.11f,9.11f,t),6.75f-3.22f*sinf(t*PI)+i*.21f+.13f*sinf(26*t),13.22f+i*.31f};
  },.017,0x1c1626,4);
 }
 for(int i=0;i<9;i++){
  float x=r(-12,12);if(abs(x)<2.9)continue;
  V p=V{x,0,6.53f};V a=norm(Y+X*r(-1.1,1.1));
  m.block(p+a*2.38f,a*2.57f,cross3(a,Z)*.11f,Z*.147f,0x393441);
 }
}
void haze(Mesh&m,Frame&F){
 float t=F.t;
 for(int j=0;j<6;j++)fume(m,V{float(-16.+j*5.71),1.3f,10.3f+(j%3)*1.6f},j==3?.97f:1.89f+.26f*sinf(j*4.2),t,301+j);
 Rand r(53);
 for(int i=0;i<295;i++){
  V p=V{r(-11,11),fract(r()-.06f*t)*10,r(-3.5,10)};
  p.x+=.267f*sinf(2*t+p.y+i);float l=r(.003,.026f);
  float d=dot3(p-F.eye,F.fw);l*=ease(.45,2.5,d);
  if(l>.0001)m.disc(p,F.rt*l,F.up*l*.68f,Pen(i%7?0xffffff:0x625e6d,0,LIT),5);
 }
}
