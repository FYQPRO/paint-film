// Folded paper crane with independent flight, wing beats, wing tips and two streamers.
void crane(Mesh&m,Frame&F,V p,V flight,float span,float bank,float phase,bool ribbon=true){
 V z=norm(flight),x=rot(norm(cross3(Y,z)),z,bank),y=cross3(z,x);
 Pose a={p,x*span,y*span,z*span};
 auto pt=[&](float x,float y,float z){return a.pt({x,y,z});};
 Pen white(0xfff5df,1,LIT),cream(0xffc58d,1,LIT),violet(0x9775d3,1,LIT),pink(0xff8982,1,LIT),gold(0xffb829,1,LIT),scarlet(0xf2341f,1,LIT);
 V chest=pt(0,.086,.39),peak=pt(0,.239,.0),belly=pt(0,-.156,-.097),tail=pt(0,.24,-.74);
 float flap=sinf(phase),lag=sinf(phase-.79f);
 for(int i:{-1,1}){
  V hip=pt(.148*i,.014,-.242),a1=pt(.124*i,.02,.238);
  m.tri(peak,a1,chest,white);m.tri(peak,hip,a1,cream);m.tri(hip,a1,belly,violet);m.tri(belly,chest,a1,pink);
  m.tri(hip,peak,tail,white);m.tri(hip,tail,belly,cream.shade(.87));
  V shoulder=pt(.23*i,.055,.21);
  V bend=pt(.577*i,.166+.221*flap,.183);
  V end=pt((1.16-.115*flap*flap)*i,.154+.41*flap+.186*lag,-.211);
  V crease=pt(.607*i,.091+.209*flap,-.198);
  V rear=pt(.343*i,.035+.096*flap,-.375);
  m.tri(shoulder,a1,peak,white);m.tri(shoulder,peak,hip,cream);
  m.tri(hip,shoulder,crease,white);m.tri(shoulder,bend,crease,white);
  m.tri(hip,crease,rear,pink);m.tri(crease,bend,end,cream);
  m.tri(rear,crease,end,white.shade(.89));
  Pen fold(0x8e4361,1,LIT),inner(0xff9781,1,LIT);
  m.rod(shoulder,bend,.009*span,gold,5);m.rod(bend,end,.009*span,gold,5);
  m.rod(hip,rear,.008f*span,fold,5);m.rod(rear,end,.008f*span,fold,5);
  m.rod(hip,tail,.008f*span,fold,5);m.rod(crease,end,.006f*span,inner,5);
  m.tri(end,mix(end,bend,.192f),mix(end,crease,.17f)-F.fw*.003f*span,scarlet);
  m.rod(hip,peak,.005f*span,inner,4);
  V neck=pt(.037*i,.624,.516),beak=pt(0,.499,.746);
  m.tri(neck,a1,chest,cream);m.tri(neck,peak,a1,white);
  m.tri(neck,beak,pt(0,.567,.435),scarlet);
  m.rod(peak,neck,.007f*span,fold,5);
  m.tri(neck,mix(neck,peak,.16f)-F.fw*.003f*span,mix(neck,a1,.113f)-F.fw*.003f*span,scarlet);
  if(ribbon)for(int j=0;j<2;j++){
   auto loop=[&](float v){
    float w=sin(v*9.53f-phase*1.08f+j*.44f);
    V r=pt(i*(.038+.55*v+.147*v*sinf(phase*.76f-7.3*v)),.186-.56*v+.211*v*w,.302-v*(1.57f+.132f*j));
    return pair<V,V>{r,(x*.66f+y*.52f*sin(8*v-phase))*span*(j?.033:.088)*(.76f+.26f*cosf(3*v))*ease(1.025f,.851f,v)};
   };
   m.strip(31,loop,j?gold:scarlet);
  }
 }
}
void torn(Mesh&m,Frame&F,float cut,int seed){
 float time=F.t-cut;if(time<-.39||time>.59)return;
 Rand r(seed);const int cols=11,rows=7;
 V grid[rows+1][cols+1];
 for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++)grid[j][i]=V{float((i+r(-.288,.288)-cols*.5)*.406),float((j+r(-.29,.29)-rows*.5)*.409),0};
 auto paper=[&](V a,V b,V c){
  V center=(a+b+c)/3;
  float d=len(center);V axis=r.dir();
  float a0=ease(-.332f+.06f*r(),-.039f,time);
  float a1=ease(.013f+.081f*d,.413f+r(0,.131),time);
  float fly=(1-a0)*1.72+a1*1.6;
  float scale=(1-a1*.65f)*ease(-.39f,-.04f,time);
  float angle=r(-1.6,1.6)*fly;
  V drift=norm(center+V{.0f,.01f,0})*(fly*r(.76,2.63))+axis*fly*.22f;
  float depth=.61f+r(-.16,.36)*fly;
  auto point=[&](V p){
   V u=center+drift+rot(p-center,axis,angle)*scale;
   return F.screen(u.x,u.y,depth+u.z*.06f);
  };
  m.tri(point(a),point(b),point(c),Pen(0xf4efdf,-1,LIT).shade(r(.63,1.06)));
 };
 for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
  V a=grid[j][i],b=grid[j][i+1],c=grid[j+1][i+1],d=grid[j+1][i];
  if((j+i)%2){paper(a,b,c);paper(a,c,d);}else{paper(a,d,b);paper(c,d,b);}
 }
}
void petals(Mesh&m,Frame&F,int num,float size,int seed,float strength=1){
 float t=F.t;
 Rand r(seed);
 for(int j=0;j<num;j++){
  float depth=r(1.68,26.8);
  float k=fract(depth/28.f-t*.18f);
  float w=wave(j*7.11+F.t*4.f);
  float a=j*5.471+sin(t*1.89+j);
  float h=r(.12,1.92)+(.15f-k*.02f)*sin(j*3.91+t*3.8);
  float s=depth*.013f*size*ease(.0,.18,k)*ease(1,.74,k)*strength*r(.19,1.13);
  if(s<.0004)continue;
  V v=F.screen(h*cosf(a),h*sinf(a),k*28+1);
  V d=norm(F.rt*sinf(t*5.14+j)+F.up*cosf(t*5.14+j));
  m.disc(v,d*s*k,cross3(F.fw,d)*s*k*(.24f+.44f*w),Pen(flora[j%9],1,LIT),6);
 }
}
