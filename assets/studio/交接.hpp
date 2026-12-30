// Foreground flower grown into the flight path. The seed head and every petal have depth.
void acrossPetals(Mesh& m,Frame& f,float a){
 if(a<-.75f || a>.58f)return;
 float z=1.0f;
 float scale=z/f.zoom;
 float k=ease(-.76f,.022f,a)*ease(.53f,-.021f,a);
 if(k<.001f)return;
 V center=f.screen(-.24f+4.94f*a+.42f*a*a,-.144f+1.35f*a,z);
 auto axis=[&](float x){return f.rt*cosf(x)+f.up*sinf(x);};
 Rand r(715);
 for(int layer:{1,0}){
  float rad=(layer?3.03f:2.78f)*k*scale;
  int n=layer?17:16;
  V o=center+f.fw*(.115f*layer);
  for(int i=0;i<n;i++){
   float th=(i+.49f*layer)*tau/n+a*(.8f+.3f*layer)+r(-.044f,.044f);
   V e=axis(th),side=axis(th+PI*.5f);
   float dx=r(-.14f,.11f),l=r(.94,1.12);
   V start=o+e*.05f*rad,end=o+(e*l+side*dx)*rad-f.fw*(.036f*k);
   V mid=o+(e*.69f-side*(dx*.76f))*rad-f.fw*(.094f*k);
   auto petal=[&](float v){
    float breadth=rad*(.065f+.235f*powf(max(0.f,sinf(PI*v)),.75f));
    V q=bezier(start,mid,end,v);
    return pair<V,V>{q,side*breadth};
   };
   int main[]={0xffa124,0xf5682f,0xffbe36,0xf58837,0xff7334,0xff9841};
   int dark[]={0xe44843,0xd83745,0xff7f30};
   Pen c=Pen(layer?dark[i%3]:main[i%6],1,PAINT).shade(r(.85,1.07));
   m.strip(32,petal,c,17*i);
   for(int j=0;j<26;j++){
    float lat=r(-.87f,.86f),u0=r(.02,.22),u1=r(.5,.96),w=r(.004,.041);
    Pen colr=Pen(mix(c.rgb,col(j%4?0xffe48e:0xd53d2a),r(.23f,.69f)),1,PAINT);
    m.strip(13,[&](float x){
     float v=mix(u0,u1,x);
     auto [q,b]=petal(v);
     V loc=q+b*(lat*(.57f+.65f*x)+.018f*sinf(9*x+i+j))-f.fw*.015;
     return pair<V,V>{loc,b*(w*sinf(PI*x))};
    },colr,j+i*94);
   }
  }
 }
 // Spiral disc florets, with pollen drifting at the lens.
 float size=.476f*k*scale;
 V o=center-f.fw*(.14f*k);
 m.orb(o,f.rt*size,f.up*size,f.fw*size*.29f,Pen(0x93442b,1),16);
 for(int i=0;i<327;i++){
  float h=sqrtf((i+.5f)/327),th=i*2.3999632f+a*.8f;
  V p=o+axis(th)*(h*size)-f.fw*(size*(.302f*sqrtf(1-h*h)+.007));
  float w=size*r(.039,.066);
  V x=axis(th)*w,y=axis(th+PI*.5f)*w;
  m.orb(p,x,y*.84f,f.fw*w*.86f,Pen(mix(col(0x8f3816),col(0xffc92a),(.35f+.65f*h)*r(.51f,1.f)),1),4);
 }
}
