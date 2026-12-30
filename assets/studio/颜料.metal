#include <metal_stdlib>
using namespace metal;
constant float PI=3.14159265,TAU=6.2831853;
struct U {float4 eye,rt,up,fw,sun,atm,params,fx,ctl,tone,spot,shadow,grade,trail;};
struct Vert{float4 p,c,n,d;};
struct Out{float4 pos [[position]];float4 c;float3 n;float4 d;float3 wp;float dist;int m [[flat]];};
constexpr sampler S(coord::normalized,address::repeat,filter::linear);
constexpr sampler C(coord::normalized,address::clamp_to_edge,filter::linear);
using Tex=texture2d<float>;
inline float h(float2 p){
 float3 q=fract(p.xyx*float3(.1031,.103,.0973));q+=dot(q,q.yzx+33.33);
 return fract((q.x+q.y)*q.z);
}
inline float noise(Tex tex,float2 p){return tex.sample(S,(p+.5)*(1./256)).r;}
inline float detail(Tex tex,float2 p){return noise(tex,p)*.54+noise(tex,p*2.3+15.4)*.28+noise(tex,p*5.46+47.)*.13+noise(tex,p*15.4)*.05;}
inline float pulse(float t){return exp(-t*t);}
inline float2 spin(float2 p,float a){float c=cos(a),s=sin(a);return float2(p.x*c-p.y*s,p.x*s+p.y*c);}
inline float sm(float a,float b,float t){float f=saturate((t-a)/(b-a));return f*f*(3.-2.*f);}
inline float3 hue(float t){return .48+.48*cos(TAU*(t+float3(0.,.67,.33)));}
inline float luma(float3 p){return dot(p,float3(.27,.59,.14));}
inline float2 scr(float2 uv,float a){return (uv-float2(.5))*float2(2.*a,-2.);}
inline float3 ray(float2 uv,constant U& u){float2 q=scr(uv,u.rt.w);return normalize(u.fw.xyz+(q.x*u.rt.xyz+q.y*u.up.xyz)/u.eye.w);}
inline float3 stria(Tex tex,float2 p) {
 // A block of broken bristles. Each band has its own stagger, pigment and split ends.
 float id=floor(p.y);p.x+=h(float2(id,1.76))*17.;
 float2 k=floor(p),local=fract(p);
 float bristle=noise(tex,float2(p.x*2.,p.y*18.));
 float ridge=sm(.0,.15,local.y)*sm(1.,.85,local.y);
 float cut=sm(0.,.09,local.x+.09*(bristle-.5))*sm(1.,.91,local.x+.08*(bristle-.5));
 return float3(h(k),bristle,ridge*cut);
}
inline float3 paintSky(Tex tex,float3 d,constant U&u){
 float t=u.up.w,phase=u.atm.z,space=u.atm.w;
 float3 s=normalize(u.sun.xyz);
 float3 a=normalize(cross(float3(.001,1,0),s)),b=cross(s,a);
 float2 p=float2(dot(d,a),dot(d,b));
 float r=length(p)+.00001;
 float th=atan2(p.y,p.x),back=sm(-.4,.45,dot(d,s));
 float q=detail(tex,p*3.+d.z*2.3+float2(t*.034,0.));
 float f=detail(tex,p*11.+.39*q+float2(.066*t,0.));
 float wr=r+.087*(q-.5)+.024*(f-.5)+.018*sin(th*3.+r*20.-t*.48)*sm(.06,.45,r);
 float v=wr*89.+.83*sin(th*2.+t*.45)+.24*noise(tex,p*121.);
 float ang=th/TAU-t*.015+wr*.19;
 float2 uv=float2(ang*max(9.,floor(wr*129.)),v);
 float3 st=stria(tex,uv),fine=stria(tex,uv*float2(1.2,2.6));
 float l=sm(-.002,.031,abs(p.y)+max(0.,p.x))*((st.x-.5)*.48+(st.y-.5)*.25+(st.z-.72)*.19+(fine.x-.5)*.16);
 float band=sin(wr*36.-2.*th+t*.35+4.*q);
 float val=.14+q*.63+.31*band+.32*(f-.5)+l;
 float3 dark=mix(float3(.028,.044,.245),float3(.17,.026,.255),phase);
 float3 cobalt=mix(float3(.045,.26,.65),float3(.6,.115,.405),phase);
 float3 light=mix(float3(.21,.645,.9),float3(1.,.478,.455),phase);
 float3 sky=mix(dark,cobalt,sm(.03,.57,val));
 sky=mix(sky,light,sm(.48,1.,val));
 sky=mix(sky,float3(.71,.88,1.),sm(.86,1.32,val)*.89);
 sky=mix(sky,sky*float3(.31,.23,.59)+float3(.01,.006,.013),space*.86);
 float3 gold=mix(float3(.77,.174,.1),float3(1.,.69,.128),saturate(.53+1.8*l+.29*band));
 gold=mix(gold,float3(1.19,1.,.65),sm(.65,1.26,val));
 float halo=wr+.09*(f-.48)+.12*l+.04*band;
 float bloom=(sm(.365,.125,halo)*.97+.21*sm(.56,.19,halo))*(1.-space*.83)*u.sun.w*back;
 sky=mix(sky,gold,saturate(bloom));
 float sun=sm(.116,.109,r+.006*l+.01*(f-.5))*u.sun.w*back;
 sky=mix(sky,float3(1.34,.95,.44)+float3(.2,.34,.51)*(l+.19+q*.24),sun);
 sky+=(l*.31+.07*(f-.5))*(1.-.6*space);
 sky+=float3(.27,.14,.07)*pulse(r*6.)*back*u.sun.w;
 float2 sp=float2(atan2(d.x,d.z),asin(d.y))*16.;
 float2 cell=floor(sp),loc=fract(sp)-.5;
 float rnd=h(cell);loc+=.52*(float2(h(cell+32.),h(cell+11.))-.5);
 float rd=length(loc);
 float star=step(.82,rnd)*(pulse(rd*21.)+pulse(rd*6.)*.4+sm(.02,.0,abs(rd-.09))*.13)*(.7+.3*sin(t*1.4+rnd*300.));
 sky+=float3(1.4,1.,.46)*star*(1.-sun);
 float mist=sm(.33,-.14,d.y+q*.12);
 sky=mix(sky,mix(float3(1.,.585,.431),float3(.98,.32,.4),phase),mist*(1.-space)*.71);
 return max(sky,.00);
}
vertex float4 cover(uint id [[vertex_id]]){
 return float4(id==1 ? 3.:-1.,id==2 ? 3.:-1.,.999999,1.);
}
fragment float4 horizon(float4 coord [[position]],constant U&u [[buffer(0)]],Tex tex [[texture(0)]]){
 float2 uv=coord.xy*u.ctl.xy;
 float3 d=ray(uv,u);float3 sky=paintSky(tex,d,u);
 float2 p=float2(atan2(d.x,d.z),asin(d.y));
 float v=detail(tex,p*3.+.015*u.up.w);
 float g=.21+.6*sm(.67,-.24,d.y)+.31*(v-.5)+.14*noise(tex,p*18.);
 float grey=u.params.x;
 if(u.ctl.z>0.5)g=mix(g,.38+.29*v,.5);
 if(u.ctl.z>2.5)g=.04+.11*v;
 return float4(mix(float3(g),sky,grey),grey);
}
vertex Out project(uint idx [[vertex_id]],constant U&u [[buffer(0)]],device const Vert *v [[buffer(1)]]){
 Vert p=v[idx];float3 dp=p.p.xyz-u.eye.xyz;
 float z=dot(dp,u.fw.xyz);Out o;
 o.pos=float4(dot(dp,u.rt.xyz)*u.eye.w/u.rt.w,dot(dp,u.up.xyz)*u.eye.w,z-.038,z);
 o.wp=p.p.xyz;o.dist=z;o.c=p.c;o.n=p.n.xyz;o.d=p.d;o.m=int(p.p.w+.5);return o;
}
inline float3 sea(Tex tex,float2 p,float t,float3 v,float phase,float dist){
 float2 a=p*float2(.55,1.65);
 float n=detail(tex,a*.29+float2(.12*t,t*.06));
 a.y+=.75*sin(a.x*1.43+t*.83)+1.85*n;
 float w=noise(tex,a*float2(1.7,3.9)+t*.35);
 a+=.31*float2(w+n,w-n)+float2(.16*t,.53*t);
 float3 r=stria(tex,a),s=stria(tex,a*float2(2.,2.3)+.3*w);
 float f=.37+.68*(n-.5)+.5*(w-.5)+.47*(r.x-.5)+.39*(s.x-.5)+.25*(r.z-.5);
 float3 c=mix(float3(.025,.038,.265),float3(.01,.266,.765),sm(.04,.55,f));
 c=mix(c,float3(.04,.81,.91),sm(.44,.94,f));c=mix(c,float3(.84,.97,1.),sm(.8,1.07,f));
 float gleam=pulse((v.x-.03-.075*sin(p.y*1.4+t*.86)-.25*(n-.5))*(7.-1.6*r.x));
 float gold=sm(.55,.81,.31*r.x+.17*s.x+.32*w+.45*gleam+.15*r.z-.11);
 c=mix(c,mix(float3(1.,.62,.04),float3(1.,.29,.37),phase)+.38*s.x,gold);
 c+=.11*(s.y-.47)+.041*sin(a.y*42.);
 return c;
}
fragment float4 pigment(Out in [[stage_in]],constant U&u [[buffer(0)]],Tex tex [[texture(0)]],Tex memory [[texture(1)]],depth2d<float> shadowMap [[texture(2)]]){
 float3 p=in.wp,n=normalize(in.n),view=normalize(u.eye.xyz-p);
 float2 uv=in.d.xy;
 float t=u.up.w;int m=in.m;
 float3 base=in.c.xyz;float dye=in.c.w;
 float shade=1.;
 float3 light=normalize(float3(-.51,.79,-.38));
 if(dot(n,view)<-.001)n=-n;
 float dl=dot(n,light);
 float3 rgb=base;
 float d=max(.001,in.dist);
 float fog=sm(0.,u.atm.x,d);
 float2 wp=float2(p.x+.51*p.z,p.y-.34*p.z);
 float gn=noise(tex,wp*5.3);
 float rgh=noise(tex,wp*39.7);
 float f=detail(tex,wp*.65);
 float wobble=1.15*(f-.5)+.56*(gn-.5)+.22*(rgh-.5);
 float painted=u.params.x;
 if(u.ctl.z==1.)painted=sm(-4.,3.,u.params.y-p.z+5.*wobble);
 if(u.ctl.z==2.)painted=sm(-2.,1.,u.params.y-length(p.xz-u.spot.xz)+2.5*wobble);
 if(u.ctl.z==4.)painted=.0;
 if(u.ctl.z==3.)painted=sm(-.13,.08,u.params.y+p.y*.024+.18*wobble);
 if(u.ctl.z==5. && (m==3 || m==9)){
  float travel=u.spot.z-p.z;
  float center=u.spot.x+u.trail.x*sin((p.z-u.spot.y)*u.trail.y+u.trail.z);
  float width=u.spot.w+u.trail.w*max(0.,travel);
  float edge=min(min(travel+.1,p.z-u.spot.y),width-abs(p.x-center));
  painted=sm(-.14,.12,edge+.34*wobble);
 }
 float ink=dye<0.?0.:max(dye,painted);
 if(m==0||m==7||m==12||m==14||m==15||m==18){
  float3 amb=mix(float3(.56,.57,.74),float3(1.14,1.07,.96),sm(-.59,.81,dl));
  float rim=pow(1.-saturate(abs(dot(n,view))),3.);
  float2 grainUV=float2(p.x+p.z,p.y+.07*p.z)*float2(2.,6.)+wobble*.36;
  float3 dash=stria(tex,grainUV);
  float paint=.15*wobble+.12*(dash.z-.72)+.164*(dash.x-.5)+.07*(dash.y-.5);
  rgb=rgb*(amb+mix(.12*wobble,paint,ink))+.055*rim*float3(1.,.8,.48);
  if(m==7){
   float2 l=uv*float2(62.,44.);l.y+=abs(fract(l.x)-.5)*1.43;
   float knot=cos(l.x*TAU)*.04+.07*sin(l.y*TAU)+.048*sin(6.*l.y-3.*l.x);
   rgb+=knot+.05*(rgh-.5);
  }
  if(m==12){
   float2 a=uv*float2(16.,13.);
   a.x+=.5*floor(a.y);
   float line=sm(.82,.98,fract(a.y+.03*gn))+.46*sm(.8,.99,fract(a.x));
   rgb*=1.04-.205*line+.27*(h(floor(a))-.5);
  }
  if(m==14)rgb*=.85+.29*noise(tex,float2(p.x*91.,p.y*3.+p.z*26.));
  if(m==15)rgb+=.09*sin(uv.x*65.+uv.y*4.)+.11*rim;
  if(m==18)rgb+=float3(1,.78,.19)*.32*pulse((uv.x-.5)*3.);
 }else if(m==2){
  float2 a=float2(p.x+p.z*.63,p.y+.5*p.x);
  float dd=dl+.48*(detail(tex,a*.41)-.5)+.35*wobble;
  float3 b=mix(float3(.065,.13,.395),float3(.424,.47,.754),sm(-.38,.52,dd));
  b=mix(b,float3(1.,.513,.343),sm(.16,.83,dd+.16*(gn-.5)));
  float snow=sm(-.055,.06,in.d.x-.81+.54*wobble+.11*dd+.12*n.y);
  float3 cap=mix(float3(.44,.62,.88),float3(1.,.94,.84),sm(-.37,.49,dd));
  rgb=mix(b,cap,snow)*base+.22*wobble;
 }else if(m==3){
  rgb=sea(tex,p.xz,t,view,u.atm.z,d);
 }else if(m==4){rgb=base*(1.+wobble*.3);
 }else if(m==5){rgb=base*1.36;fog*=.1;
 }else if(m==6||m==10){
  float3 q=normalize(in.n);
  float cloud=detail(tex,(p.xy+p.z*.56)*.52+float2(t*.042,-t*.093));
  float edge=sm(-.15,.13,dot(q,light)+1.6*(cloud-.46));
  float b=.38*edge+.38*(cloud-.45)+.12*wobble;
  rgb=base*(.66+b)+.07*edge;
  if(m==10)rgb=base*(.27+b)+.13*edge+.058*wobble;
 }else if(m==8){
  constexpr sampler cardSampler(coord::normalized,address::clamp_to_edge,filter::linear,mip_filter::linear);
  float2 xy=float2(uv.x,1.-uv.y);
  float4 drawing=memory.sample(cardSampler,xy,bias(-.31));
  rgb=drawing.rgb;ink=drawing.a;fog=0.;
 }else if(m==9){
  float blot=detail(tex,p.xz*.45);
  rgb=mix(float3(.009,.181,.245),float3(.07,.71,.52),sm(.18,.76,blot));
  rgb=mix(rgb,float3(.946,.812,.225),sm(.56,.89,blot+.13*wobble))+.21*wobble;
  rgb*=base;
  rgb=mix(base*(.86+.08*blot+.046*wobble),rgb,ink);
 }else if(m==11){
  float lat=(uv.y-.5)*PI,lon=(uv.x-.5)*TAU;
  float3 pt=float3(cos(lat)*sin(lon),sin(lat),-cos(lat)*cos(lon));
  float2 pr=pt.xy*6.+pt.z*float2(1.64,-2.87);
  float blot=detail(tex,pr)+.15*(detail(tex,pt.yz*19.)-.5);
  float2 a=uv*float2(182.,198.);a.y+=5.*blot+2.81*sin(lon*4.+lat*7.);
  float3 marks=stria(tex,a);
  float3 land=mix(float3(.013,.44,.31),float3(1.,.84,.142),sm(.27,.86,blot+.36*(marks.x-.5)));
  float3 ocean=mix(float3(.002,.046,.315),float3(.029,.64,.95),sm(.19,.88,blot+.48*(marks.x-.5)));
  float cst=sm(.31,.69,in.d.z+.83*(noise(tex,pr*20.)-.5));
  rgb=mix(ocean,land,cst)+.16*(marks.z-.58)+.11*(marks.y-.5);
  rgb=mix(rgb,float3(.83,.934,1.),sm(1.17,1.39,abs(lat)+.19*(blot-.5))*.83);
  rgb*=.83+.34*dl;
  rgb+=float3(.37,.65,1.)*pow(1.-abs(dot(n,view)),3.)*.57;
  float cloud=detail(tex,pr*1.7+float2(0.,u.up.w*.029));
  rgb=mix(rgb,float3(1.,.924,.873),.63*sm(.69,.86,cloud+.26*(marks.x-.5)));
  rgb=mix(float3(.74-.4*cst+.18*dl),rgb,sm(.0,.31,ink));
  if(u.fx.w>.0){
   float2 xy=in.pos.xy*u.ctl.xy;
   float rad=u.spot.x;
   float2 dir=scr(xy,u.rt.w);
   float radius=length(dir-u.spot.yz);
   float retreat=1.-u.fx.w;
   float k=sm(2.06,.62,rad);
   // The wake bends toward the horizon on a spherical surface.
   float2 st=.5+(xy-.5)*(1.+k*.23*max(0.,1.-abs(dir.y))*min(1.,radius/max(.12,rad)));
#ifdef PF_NARROW
   // Keep the projected ocean inside the sensor at the sides of portrait and square frames.
   st.x=mix(xy.x,st.x,sm(.5,.29,abs(xy.x-.5)));
#endif
   float4 tide=memory.sample(C,st);
   float rim=(radius/max(.12,rad))+.081*wobble+.098*(marks.x-.5);
   float limit=1.23-1.45*pow(retreat,1.36);
   float seam=sm(.105,-.092,rim-limit);
   float light=pulse(20.*(rim-limit))*(.45+.55*gn);
   rgb=mix(rgb,tide.rgb,seam)+float3(.67,.9,1.)*light;
   ink=mix(ink,tide.a,seam);
   ink=max(ink,light);
   fog*=1.-seam;
  }
 }else if(m==13){
  float k=uv.x,s=uv.y,seed=in.d.z;
  float br=noise(tex,float2(k*42.+seed*120.,s*1.6));
  float l=noise(tex,float2(k*11.+seed*32.,s*3.8));
  if(abs(k*2.-1.)>.925+.19*(l-.44)||s>.90+.15*(br-.3)||s<.12*(l-.25))discard_fragment();
  rgb=base*(.84+.25*l+.17*br)+.096*(br-.45)+.15*sm(.79,.97,br);
  fog*=.33;
 }else if(m==19){
  float2 dv=uv*2.-1.;float r=length(dv);float ang=atan2(dv.x,dv.y)+in.d.z;
  if(r>.78+.163*cos(ang*11.)+.052*gn)discard_fragment();
  rgb=mix(float3(.337,.109,.032),base*(.81+.24*cos(ang*11.)+.16*rgh),sm(.22,.32,r));
 }else if(m==17){
  rgb=base*(.84+.27*sin(uv.x*6.28)+.17*wobble);
 }
 if(m==1)rgb=base;
 if(u.ctl.z==1.&&m==0&&abs(p.y-1.3)<.015&&abs(p.x)>6.4&&abs(p.x)<13.) {
  float side=abs(p.x);
  float sh=sm(8.8,11.9,side+1.05*(gn-.5));
  float az=fract((p.z+5.12+.83*(side-9.))/8.4);
  float tree=sm(1.0,.14,length(float2((side-8.3)/2.,(az-.5)*4.7))+.28*(gn-.5));
  float2 tile=p.xz*float2(1.2,1.92)+gn*.07;
  tile.x+=floor(tile.y)*.5;
  rgb*=1.-.29*sh-.21*tree-.15*sm(.09,.0,min(fract(tile.x),fract(tile.y)));
 }
 if(u.shadow.y>.001&&m!=5&&m!=6&&m!=8&&m!=10&&m!=13&&m!=19){
  constexpr sampler ss(coord::normalized,address::clamp_to_edge,filter::linear,compare_func::less_equal);
  float2 pos=float2(p.x+.535*p.y,-p.z-.37*p.y+u.shadow.z)/u.shadow.x;
  float bound=max(abs(pos.x),abs(pos.y));
  if(bound<1.){
   float shadow=0.;
   float bias=u.shadow.x*(.0000039+.0000072*(1.-abs(dl)));
   float depth=.56-p.y*.004-bias;
   for(int i=0;i<8;i++){
    float a=i*2.399963;
    float2 uv=pos*.5+.5+float2(cos(a),sin(a))*(.00024+.000092*i);
    shadow+=shadowMap.sample_compare(ss,uv,depth);
   }
   float shade=(1.-shadow*.125)*sm(1.,.76,bound)*u.shadow.y;
   rgb*=1.-shade*mix(float3(.346,.331,.291),float3(.429,.36,.127),ink);
   rgb+=float3(.025,.021,.062)*shade*ink;
  }
 }
 float3 haze=mix(float3(.59,.64,.884),float3(.96,.45,.53),u.atm.z);
 rgb=mix(rgb,haze,fog*.62);
 if(ink<1.&&m!=9){
  float g=luma(rgb);
  if(m==3)g=.52+.26*g;
  if(m==2)g=.31+.66*g;
  rgb=mix(float3(g),rgb,ink);
 }
 return float4(max(rgb,0.),ink);
}
kernel void glaze(Tex beauty [[texture(0)]],depth2d<float> deep [[texture(1)]],Tex tex [[texture(2)]],texture2d<half,access::write> out [[texture(3)]],constant U&u [[buffer(0)]],uint2 id [[thread_position_in_grid]]){
 float2 uv=(float2(id)+.5)*u.ctl.xy;
 float2 px=1./(float2(u.rt.w,1.)*max(900.,680./u.rt.w));
 float2 q=scr(uv,u.rt.w);
 float2 pp=uv/px;
 float t=u.up.w;
 float2 rr=tex.sample(S,pp/256.).xy;
 float paper=rr.x-.5;
 float2 br=tex.sample(S,pp/749.).xy-.5;
 float2 wr=tex.sample(S,pp/2703.).xy-.5;
 float2 v=uv+(br*.88+wr*1.33+(rr-.5)*.47)*px;
 float4 cc=beauty.sample(C,v);
 float ink=cc.a;
 float3 rgb=cc.rgb;
 float2 dx=float2(px.x,0)*.96,dy=float2(0,px.y)*.96;
 float3 a=beauty.sample(C,v+dx).rgb,b=beauty.sample(C,v-dx).rgb,c=beauty.sample(C,v+dy).rgb,d=beauty.sample(C,v-dy).rgb;
 float2 grad=float2(luma(a-b),luma(c-d));
 float edge=length(grad);
 constexpr sampler D(coord::normalized,address::clamp_to_edge,filter::nearest);
 float hh=1.-deep.sample(D,v);
 float dz=abs(deep.sample(D,v+dx)-deep.sample(D,v-dx))+abs(deep.sample(D,v+dy)-deep.sample(D,v-dy));
 float geo=sm(.041,.46,dz/(hh+.00006));
 float intensity=luma(rgb);
 float g=saturate(intensity);
 float2 p=spin(pp,-.66);
 float sc=noise(tex,pp*.029);
 float s=(p.x+2.3*sc+br.y*1.3)*.23;
 float lead=sm(.48,.44*saturate(.89-g),abs(fract(s)-.5))*(.45+.55*noise(tex,float2(p.x*.76,p.y*.027)));
 float crossh=sm(.39,.08,abs(fract((p.y-.21*p.x+1.27*sc+br.x*1.5)*.31)-.5));
 float dep=sm(.8,.07,g);
 float graphite=.981-.357*dep-.387*lead*sm(.87,.14,g)-.292*crossh*sm(.48,.07,g)-.163*sm(.24,.0,g);
 float lines=saturate(.88*geo+sm(.028,.42,edge)*.91);
 graphite=mix(graphite,.064+.065*rr.x+.104*g,lines*.806);
 float3 mono=mix(float3(.048,.057,.096),float3(1.,.974,.916),saturate(graphite))+(paper*.075+br.x*.037+wr.y*.035);
 // Pull brief streaks along isophotes, preserving silhouettes with a range test.
 float2 tangent=normalize(float2(grad.y,-grad.x)+.075*float2(1.,wr.x*2.));
 float2 j=tangent*px*(1.36+1.91*sc);
 float3 nearA=beauty.sample(C,v+j).rgb;
 float3 nearB=beauty.sample(C,v-j).rgb;
 rgb+=.23*(nearA-rgb)*sm(.6,.1,length(nearA-rgb))+.23*(nearB-rgb)*sm(.6,.1,length(nearB-rgb));
 float stroke=noise(tex,float2(p.x*.38,p.y*.09)+wr*.7)-.5;
 float depthControl=sm(.9,.25,g);
 rgb*=1.-.17*lines*(.32+.68*depthControl);
 rgb+=(.044*br.x+.042*wr.y+.072*stroke+.04*paper)*(.48+g);
 rgb=mix(float3(luma(rgb)),rgb,1.086);
 // Shift inks only. The pencil values and paper white stay neutral.
 float l0=saturate(luma(rgb));
 int look=int(u.grade.x+.5);
 if(look==1){ // malachite, turquoise, pale gold
  float3 jade=mix(float3(.022,.12,.16),float3(.07,.68,.62),sm(.02,.60,l0));
  jade=mix(jade,float3(1.,.90,.60),sm(.44,.95,l0));
  rgb=mix(rgb,jade,.25+.42*sm(-.21,.32,rgb.b-rgb.r));
 } else if(look==2){
  float3 amber=mix(float3(.17,.05,.18),float3(1.,.41,.12),sm(.03,.65,l0));
  rgb=mix(rgb,mix(amber,float3(1.,.96,.68),sm(.54,.94,l0)),.55);
 } else if(look==3){
  float3 night=mix(float3(.03,.04,.18),float3(.24,.32,.81),sm(.0,.60,l0));
  night=mix(night,float3(.86,.95,1.),sm(.51,1.,l0));
  rgb=mix(rgb,night,.68-.42*sm(.03,.59,rgb.r-rgb.b));
 }
 float3 col=mix(mono,rgb,sm(.0,.97,ink));
 float3 glow=0.;
 for(int k=0;k<7;k++){
  float angle=2.39996*k;
  float3 hi=beauty.sample(C,v+float2(cos(angle),sin(angle))*px*(3.7+k*3.1)).rgb;
  glow+=max(hi-.91,0.)*max(0.,luma(hi)-.63);
 }
 col+=glow*.083*ink;
 float r=length(q*float2(1.03/u.rt.w,.92));
 float vign=1.-.14*smoothstep(.54,1.5,r);
 col=col*vign*(.985+.015*sin(t*10.)*.16)*u.tone.rgb;
 col+=u.fx.x*float3(1.,.796,.49)*(.49+.55*pulse(r*1.3));
 if(u.fx.y>.0){
  float fac=sm(u.fx.y-.02,u.fx.y+.092,length(q-u.spot.xy)+.025*wr.y);
  col*=mix(float3(.343,.345,.447)+ink*.475,float3(1.),fac);
 }
 col=mix(col,float3(.02,.018,.054),u.tone.w);
 // A crest of cobalt and sea foam carries the field into the next shot.
 if(u.fx.z>.01){
  float age=u.fx.z-1.;
  float2 d=q;
  float ripple=detail(tex,float2(d.x*2.,d.y*2.-age*5.1));
  float sweep=d.y-d.x*.36+.29*sin(2.9*d.x+.7-age*6.)+.18*(ripple-.5);
  float v=sweep-age*(7.1+3.7*sm(.026,.48,abs(age)));
  float2 brine=float2(d.x*1.83+1.71*age,15.*v+3.74*ripple+.53*sin(20.*d.x+2.*v));
  float3 hair=stria(tex,brine);
  float rgh=.37*(hair.x-.5)+.23*(hair.y-.5)+.44*(ripple-.5);
  float body=max(sm(2.36,1.76,abs(v)+rgh),sm(.065,.014,abs(age)));
  float foam=sm(1.45,2.17,v+rgh+.16*hair.z);
  float3 c=mix(float3(.023,.08,.39),float3(.036,.54,.86),sm(-1.7,1.52,v+1.1*rgh+.5*sin(7.*v)));
  c=mix(c,float3(.25,.875,.916),sm(.69,1.65,v+1.27*rgh));
  c=mix(c,float3(1.,.943,.793),foam+.27*sm(.54,.85,rgh+hair.y)*sm(.27,1.6,v));
  c+=.090*(hair.x-.42)+.091*(hair.z-.62)+.109*stroke+.062*(hair.y-.5);
  float goldline=pulse((abs(v+.42+.095*sin(4.3*d.x))-.18+.043*rgh)*19.);
  c=mix(c,float3(1.,.71,.24),goldline*(.45+.49*hair.z));
  col=mix(col,c,body);
 }
 col*=u.params.z;
 out.write(half4(half3(col),1.h),id);
}
kernel void resolve(texture2d<half,access::read> src [[texture(0)]],texture2d<half,access::read_write> acc [[texture(1)]],texture2d<half,access::write> dest [[texture(2)]],constant int2& count [[buffer(0)]],uint2 id [[thread_position_in_grid]]){
 half4 c=src.read(id);
 if(count.x>0)c+=acc.read(id);
 if(count.x==count.y-1)dest.write(c/half(count.y),id);
 else acc.write(c,id);
}

// Directional light in the same world as the original geometry. One texel per 2.5 cm in town.
vertex float4 shadowVS(uint id [[vertex_id]],device const Vert*v [[buffer(1)]],constant U&u [[buffer(0)]]){
 float3 p=v[id].p.xyz;
 int m=int(v[id].p.w+.5);
 if(m==5||m==6||m==10||m==13||m==19)return float4(2.,2.,2.,1.);
 return float4((p.x+.535*p.y)/u.shadow.x,(p.z+.37*p.y-u.shadow.z)/u.shadow.x,.56-p.y*.004,1.);
}
