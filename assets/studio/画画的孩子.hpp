const Pen red=Pen(0xf33524,1,WOOL),redFold=Pen(0xb81529,1,WOOL),oat=Pen(0xdad2ba,0,WOOL),coat=Pen(0xb2afbf,0,WOOL),boot=Pen(0x49404c),mitt=Pen(0x716e84,0,WOOL);
void limb(Mesh&m,V a,V b,float r,Pen c){
 V d=b-a,v=norm(cross3(d,X)),w=norm(cross3(v,d));
 m.orb((a+b)*.5f,w*r,d*.68f,v*r,c,10);
}
void card(Mesh&m,V p,V right,V up,float size=1){
 right*=.59f*size;up*=.331875f*size;
 V n=norm(cross3(right,up));
 m.plane(p+n*.002f,right*1.049f,up*1.087f,Pen(0xfffbea,1,LIT));
 m.plane(p,right,up,Pen(0xffffff,1,PRINT));
}
struct Action{
 V pos=O;
 float yaw=0,raise=1,walk=0,phase=0,bend=0,focus=0,carry=1,lean=0,head=0,final=0;
 V finger=O,shaft=Y;
};
struct Hands{
 V brush,left,right,paper;
};
Hands kid(Mesh&m,Frame&F,Action a){
 float t=F.t,phase=a.phase,k=a.bend;V pos=a.pos;
 Pose f=Pose{pos}.turn(Y,a.yaw);
 float hip=.556f-.19*k+.036f*a.walk*cosf(phase*2)+.008f*sinf(t*3.5f);
 V body=pos+Y*hip-f.z*.128f*k;
 Pose b=f.turn(X,.55f*k+.069f*a.focus+.025f*sinf(t*2.36f)*a.walk).turn(Z,.062f*a.walk*sinf(phase)+a.lean);
 b.p=body;
 V shoulder=b.pt(Y*.431f);
 // ankle, knee, hip. Alternating foot contact.
 for(int i:{-1,1}){
  V root=b.pt(X*i*.1f);
  float swing=sinf(phase)*i*(t<21?1:-1);
  float planted=2.f*acosf(clamp(cosf(phase),-1.f,1.f))/PI-1.f;
  float vv=i*mix(planted,-cosf(phase),ease(-.03,.45,swing))*a.walk;
  float lift=powf(max(0.f,swing),1.46f)*a.walk;
  V foot=f.pt(V{float(i*.119),.092f+.117f*lift,(t<21?.168f:.195f)*vv-.096f*k});
  V knee=mix(foot,root,.51f)+f.z*(.087f+.10f*lift+.125f*k);
  limb(m,root,knee,.106,0x555064);limb(m,knee,foot,.094,0x565060);
  m.ball(knee,.089,0x675f6a);
  Pose shoe=f.turn(X,.26f*lift);
  m.orb(foot+f.z*.038f,shoe.x*.106f,shoe.y*.088f,shoe.z*.173f,boot,8);
  m.orb(foot+f.z*.039f-shoe.y*.054f,shoe.x*.109f,shoe.y*.032f,shoe.z*.177f,0x292331,8);
  m.frustum(foot,foot+Y*.125f,.093,.104,boot,12);
  m.frustum(foot+Y*.11f,foot+Y*.141f,.112,.112,oat,15);
 }
 m.disc(pos+Y*.008f+X*.07f,X*.336f,Z*.223f,0xa9a5a1,25);
 m.disc(pos+Y*.009f+X*.042f,X*.243f,Z*.163f,0x8b8380,24);
 m.orb(b.pt(Y*.192f),b.x*.276f,b.y*.38f,b.z*.204f,oat,17);
 // flared duffle coat
 for(int j=0;j<=18;j++){
  float v=float(j)/18,y=mix(-.108f,.458f,v),r=.306f-.092f*v+.007f*cosf(t*3+v)*a.walk;
  for(int i=0;i<=44;i++){
   float u=float(i)/44,th=u*tau;
   V n=b.vec(radial(th)),p=b.pt(Y*y+V{cosf(th)*r,0,sinf(th)*r*.794f});
   auto id=m.add(p,n,Pen(j<2?0x787582:0xe5e1d5,0,WOOL),u,v);
   if(i&&j)m.quad(id-46,id-45,id,id-1);
  }
 }
 m.orb(b.pt(V{0,.286f,-.071f}),b.x*.259f,b.y*.194f,b.z*.174f,coat,13);
 m.ring(b.pt(V{0,.296f,-.111f}),b.x*.218f,b.y*.14f-b.z*.082f,.018f,oat,24);
 m.rod(b.pt(-Y*.073f-Z*.25f),b.pt(Y*.217f-Z*.209f),.0047f,0x55535d);
 V neck=shoulder+b.y*.074f;
 Pose head=b.turn(Y,a.head+.075f*sinf(t*2)).turn(X,.11f*sinf(t*1.7f)-.178f*a.raise+.16f*k);
 head.p=neck+head.y*.193f;
 m.orb(head.p,head.x*.216f,head.y*.221f,head.z*.212f,0xccc3b0,16);
 for(int i:{-1,1}){
  m.ball(head.pt(V{i*.199f,-.041f,.021f}),.04f,0xd29a78);
  m.ball(head.pt(V{i*.086f,-.04f,.192f}),.015f,0x211b29);
 }
 Rand r(242);
 for(int j=0;j<19;j++){
  float th=PI+j*.171f;
  V mid=head.pt(radial(th)*.201f-Y*.061f);
  m.orb(mid,head.x*.041f,head.y*r(.06,.144),head.z*.049f,Pen(0x352238).shade(r(.67,1.19)),6);
 }
 V cap=head.p+head.y*.085f-head.z*.013f;
 m.orb(cap,head.x*.246f,head.y*.233f,head.z*.243f,coat,20);
 for(int j=0;j<23;j++){
  V v=head.vec(radial(j*tau/23));
  m.line(8,[&](float h){return cap+v*.244f*cosf(h*1.48f)+head.y*(.232f*sinf(h*1.48f));},.0076f,Pen(0xd6d1c2,0,WOOL),5);
 }
 m.frustum(cap-head.y*.081f,cap+head.y*.027f,.253,.256,oat,40);
 for(float h:{-.081f,.026f})m.ring(cap+head.y*h,head.x*.251f,head.z*.25f,.0094,oat,40);
 V pom=cap+head.y*.26f-head.z*.061f-head.x*.043f;
 m.ball(pom,.088f,red,9);
 for(int i=0;i<51;i++)m.ball(pom+r.dir()*r(.062,.088),r(.018,.028),red.shade(r(.73,1.14)),4);
 // layered scarf and its two wind-driven ends
 for(int j:{-1,1})m.orb(neck+head.y*(.019f*j),head.x*.251f,head.y*.071f+head.x*.025f*j,head.z*.244f,j==1?red:redFold,14);
 V knot=neck-b.z*.218f-b.x*.113f;
 m.ball(knot,.078f,redFold,9);
 for(int j=0;j<2;j++){
  auto ribbon=[&](float s){
   float gust=.19f+.54f*wave(t*1.82f)+.21f*wave(t*3.5f)+a.walk*.23f;
   float angle=(j?.23f:.01f)+gust*s*.93f;
   V cen=knot-b.z*(.087f+.35f*s*gust+.04f*sinf(8.f*s-t*5.8f))*ease(0,.36,s)-b.x*((.13f+j*.11f)*s+.101f*sinf(7.f*s-t*4.14f)*s+gust*.39f*s*s);
   cen+=Y*((j?.51f:.76f)*s*(-1+.42f*gust)+s*.06f*sinf(7.6f*s-t*4+j*.22f));
   V w=(b.x*cosf(angle)-Y*sinf(angle)+b.z*(.35f*sinf(s*10-t*4)))*.070f;
   return pair<V,V>{cen,w};
  };
  m.strip(31,ribbon,j?redFold:red);
  for(float u:{-.85f,.86f}){
   m.strip(29,[&](float s){
    auto [center,v]=ribbon(s);
    return pair<V,V>{center+u*v-b.z*.003f,v*.026f};
   },Pen(0xff9761,1,LIT));
  }
  auto [a0,w]=ribbon(.96);auto [c1,w1]=ribbon(1);
  m.quad(a0-w-b.z*.002f,a0+w-b.z*.002f,c1+w1-b.z*.002f,c1-w1-b.z*.002f,Pen(0xff924c,1,LIT));
  for(int i=-4;i<=4;i++)m.rod(c1+w1*(i*.22f),c1+w1*(i*.227f)+(c1-a0)*r(.85,2.28),.0052,red,4);
 }
 float raise=a.raise;
 V leftGrip=shoulder-b.x*.391f-b.y*.354f+b.z*.031f+Y*.086f*sinf(phase)*a.walk;
 float pitch=a.final*ease(75.17,76.35,t)*1.525f;
 V high=pos+Y*(1.829f-.118f*sinf(pitch))+f.z*.204f;
 V low=leftGrip-f.x*.282f-Y*.282f;
 V origin=mix(low,high,raise);
 V u=f.x,v=rot(f.y,f.x,pitch);
 if(a.carry<1){
  origin=mix(V{-1.1f,.026f,-.592f},origin,a.carry);
  u=norm(mix(norm(X-Z*.29f),u,a.carry));v=norm(mix(norm(Z+X*.29f),v,a.carry));
 }
 card(m,origin,u,v);
 Hands res{O,O,O,origin};
 for(int i:{-1,1}){
  V arm=shoulder+b.x*(i*.214f);
  V down=i==1?shoulder+b.x*.34f-b.y*.36f+b.z*(.145f+.13f*sinf(phase)*a.walk):leftGrip;
  if(i==1)down=mix(down,a.finger,a.focus);
  if(i<0)down=mix(down,origin+u*.31f+v*.284f-b.z*.029f,a.carry);
  V hand=mix(down,high+f.x*i*.504f-v*(.348f+.151f*ease(.48,0,t-(a.final>0?73.77f:13.30f)))-f.z*.019f,raise);
  V elbow=mix(arm,hand,.49f)+f.x*(i*.112f)+b.z*(-.108f-.069f*a.focus)+Y*(-.064f);
  limb(m,arm,elbow,.107,coat);
  m.ball(arm,.108,coat,10);m.ball(elbow,.098,coat,8);
  limb(m,elbow,hand,.096,coat);
  V d=norm(hand-elbow);
  m.frustum(hand-d*.123f,hand-d*.066f,.101,.102,oat,16);
  m.orb(hand,norm(cross3(d,cross3(b.x,d)))*.081f,d*.111f,norm(cross3(b.x,d))*.082f,mitt,11);
  m.ball(hand+Y*.044f-b.x*i*.055f,.047f,mitt);
  if(i>0){
   res.right=hand;
   V di=norm(mix(norm(b.x*.37f-b.y+.02f*b.z),a.shaft,a.focus));
   V tip=hand+di*.419f;
   if(raise<.86&&a.final<.4){
    float scale=ease(.86,.41,raise);di*=scale;
    m.frustum(hand-di*.176f,hand+di*.26f,.013,.024,0x402437,9);
    m.frustum(hand+di*.24f,hand+di*.321f,.026,.032,Pen(0xffc851,1),11);
    m.frustum(hand+di*.32f,hand+di*.419f,.042,.0001,Pen(0xe32c27,1),14);
   }
   res.brush=tip;
  }else res.left=hand;
 }
 return res;
}
