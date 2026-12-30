#pragma once
#include <simd/simd.h>
#include <vector>
#include <array>
#include <cmath>
#include <string>
#include <cstdio>
#include <random>
#include <algorithm>
#include <functional>
#include <cassert>
using namespace std;
using V=simd_float3;
using Q=simd_float4;
constexpr float PI=M_PI,tau=2*M_PI;
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1},O{0,0,0},W{1,1,1};
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float ramp(float a,float b,float t){return sat((t-a)/(b-a));}
inline float ease(float a,float b,float t){float q=ramp(a,b,t);return q*q*(3-2*q);}
inline float bell(float x){return expf(-x*x);}
inline float wave(float t){return .5+.5*sinf(t);}
inline float fract(float x){return x-floorf(x);}
inline float pow2(float x){return x*x;}
template<class A> inline A mix(A a,A b,float t){return a+(b-a)*t;}
inline V norm(V p){return p*simd_rsqrt(max(1.e-14f,simd_dot(p,p)));}
inline float len(V v){return simd_length(v);}
inline V cross3(V a,V b){return simd_cross(a,b);}
inline float dot3(V a,V b){return simd_dot(a,b);}
inline V col(unsigned c){return V{float((c>>16)&255),float((c>>8)&255),float(c&255)}/255.f;}
inline Q q4(V p,float w){return Q{p.x,p.y,p.z,w};}
inline V xyz(Q p){return V{p.x,p.y,p.z};}
inline V rot(V p,V a,float th){float c=cosf(th),s=sinf(th);return p*c+cross3(a,p)*s+a*dot3(p,a)*(1.f-c);}
inline V radial(float a){return X*cosf(a)+Z*sinf(a);}
struct Rand {
 unsigned state;
 Rand(unsigned seed=257):state(seed+123456){}
 unsigned bits(){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
 float operator()(){return (bits()>>8)*(1.f/16777216);}
 float operator()(float a,float b){return mix(a,b,(*this)());}
 int pick(int n){return bits()%n;}
 V dir(){float u=(*this)(-1,1);return radial((*this)(0,tau))*sqrtf(max(0.f,1-u*u))+Y*u;}
};
struct Pose{
 V p=O,x=X,y=Y,z=Z;
 V vec(V v)const{return x*v.x+y*v.y+z*v.z;}
 V pt(V v)const{return p+vec(v);}
 Pose offset(V v)const{return {pt(v),x,y,z};}
 Pose turn(V axis,float a)const{return {p,vec(rot(X,axis,a)),vec(rot(Y,axis,a)),vec(rot(Z,axis,a))};}
 Pose scl(float s)const{return {p,x*s,y*s,z*s};}
};
struct U {
 Q eye,rt,up,fw,sun,atm,params,fx,ctl,tone,spot,shadow,grade,trail;
};
struct Frame {
 float t;
 U u={};
 V eye,rt,up,fw;float zoom;
 float portrait=0;
 Frame(float tm=0):t(tm){
  u.atm={175,0,0,0};u.params={0,-100,1,1};
  u.fx={0,0,0,0};u.tone={1,1,1,0};u.ctl={0,0,0,0};u.spot={0,0,0,0};
  u.sun=q4(norm(Z+Y*.27f),1);
  camera(O,Z);
 }
 void camera(V a,V b,float f=1.82,float roll=0,V sky=Y){
  eye=a;fw=norm(b-a);rt=rot(norm(cross3(sky,fw)),fw,roll);up=cross3(fw,rt);
  zoom=f;u.eye=q4(a,f);u.rt=q4(rt,16.f/9.f);u.up=q4(up,t);u.fw=q4(fw,0);
 }
 V screen(float x,float y,float depth){return eye+depth*(fw+(rt*x+up*y)/zoom);}
};
struct Vert{Q p,c,n,d;};
enum {BASE,LIT,ROCK,WATER,FOAM,GLOW,CLOUD,WOOL,PRINT,SOIL,SMOKE,PLANET,TILE,PAINT,BARK,SILK,NIGHT,SHINE,GLASS};
struct Pen{
 V rgb;float dye;int m;
 Pen(V rgb=W,float dye=0,int mat=BASE):rgb(rgb),dye(dye),m(mat){}
 Pen(int c,float dye=0,int mat=BASE):rgb(col(c)),dye(dye),m(mat){}
 Pen shade(float l)const{return Pen(rgb*l,dye,m);}
 Pen mat(int a)const{return Pen(rgb,dye,a);}
 Pen tint(float a)const{return Pen(rgb,a,m);}
};
struct Mesh{
 vector<Vert> vs;
 vector<unsigned> is;
 unsigned add(V p,V n,Pen c,float x=0,float y=0,float r=0,float b=0){
  unsigned idx=vs.size();vs.push_back({q4(p,c.m),q4(c.rgb,c.dye),q4(n,0),Q{x,y,r,b}});return idx;
 }
 void tri(unsigned a,unsigned b,unsigned c){is.insert(is.end(),{a,b,c});}
 void quad(unsigned a,unsigned b,unsigned c,unsigned d){is.insert(is.end(),{a,b,c,c,d,a});}
 void tri(V a,V b,V c,Pen p){V n=norm(cross3(b-a,c-a));auto i=add(a,n,p,0,0);add(b,n,p,1,0);add(c,n,p,.5,1);tri(i,i+1,i+2);}
 void quad(V a,V b,V c,V d,Pen p,float seed=0){
  V n=norm(cross3(b-a,d-a));auto i=add(a,n,p,0,0,seed);add(b,n,p,1,0,seed);add(c,n,p,1,1,seed);add(d,n,p,0,1,seed);quad(i,i+1,i+2,i+3);
 }
 void plane(V o,V x,V y,Pen p,float seed=0){quad(o-x-y,o+x-y,o+x+y,o-x+y,p,seed);}
 void rect(V o,V size,Pen p){plane(o,X*size.x*.5f,Y*size.y*.5f,p);}
 void block(V o,V a,V b,V c,Pen p){
  plane(o-c,a,b,p);plane(o+c,a,b,p);
  plane(o-a,c,b,p.shade(.83));plane(o+a,c,b,p.shade(.86));
  plane(o+b,a,c,p.shade(1.12));plane(o-b,a,c,p.shade(.55));
 }
 void box(V o,V dim,Pen p){block(o,X*dim.x*.5f,Y*dim.y*.5f,Z*dim.z*.5f,p);}
 void frustum(V a,V b,float r1,float r2,Pen p,int sides=7,bool cap=true){
  V v=norm(b-a);if(dot3(v,v)<.5f)return;
  V x=norm(cross3(fabs(v.y)<.92f?Y:Z,v)),y=cross3(v,x);
  unsigned i=vs.size();V d=v*((r1-r2)/len(b-a));
  for(int k=0;k<sides;k++){
   float th=tau*k/sides;V n=x*cosf(th)+y*sinf(th);V nm=norm(n+d);
   add(a+n*r1,nm,p,float(k)/sides,0);add(b+n*r2,nm,p,float(k)/sides,1);
   unsigned j=i+2*k,l=i+2*((k+1)%sides);quad(j,j+1,l+1,l);
   if(cap&&k>=2){if(r1>0)tri(i,j-2,j);if(r2>0)tri(i+1,j-1,j+1);}
  }
 }
 void rod(V a,V b,float r,Pen p,int n=6){frustum(a,b,r,r,p,n);}
 void orb(V o,V x,V y,V z,Pen p,int h=8,int m=0){
  int w=m?m:h*2;unsigned i=vs.size();
  V xn=x/max(1.e-10f,dot3(x,x)),yn=y/max(1.e-10f,dot3(y,y)),zn=z/max(1.e-10f,dot3(z,z));
  for(int j=0;j<=h;j++){
   float v=float(j)/h,t=PI*(v-.5f),b=sinf(t),r=cosf(t);
   for(int k=0;k<=w;k++){
    float u=float(k)/w,s=tau*u,a=r*cosf(s),c=r*sinf(s);
    unsigned id=add(o+x*a+y*b+z*c,norm(xn*a+yn*b+zn*c),p,u,v);
    if(j&&k)quad(id-w-2,id-w-1,id,id-1);
   }
  }
 }
 void ell(V o,V size,Pen c,int h=8){orb(o,X*size.x,Y*size.y,Z*size.z,c,h);}
 void ball(V o,float r,Pen c,int h=6){ell(o,W*r,c,h);}
 void disc(V o,V x,V y,Pen p,int n=16){
  V nm=norm(cross3(x,y));auto id=add(o,nm,p,.5,.5);
  for(int j=0;j<=n;j++){float a=tau*j/n,u=cosf(a),v=sinf(a);unsigned k=add(o+x*u+y*v,nm,p,.5+.5*u,.5+.5*v);if(j)tri(id,k-1,k);}
 }
 template<class F>void line(int n,F pos,float r,Pen p,int sides=6){V a=pos(0.f);for(int i=1;i<=n;i++){V b=pos(float(i)/n);rod(a,b,r,p,sides);a=b;}}
 template<class F>void strip(int n,F f,Pen p,float seed=0){
  for(int i=0;i<=n;i++){float s=float(i)/n;auto [v,w]=f(s);V normal=-Z;auto k=add(v-w,normal,p,0,s,seed);add(v+w,normal,p,1,s,seed);if(i)quad(k-2,k-1,k+1,k);}
 }
 void ring(V o,V a,V b,float r,Pen p,int n=24){line(n,[&](float s){return o+a*cosf(tau*s)+b*sinf(tau*s);},r,p,5);}
 void clear(){vs.clear();is.clear();}
};
V bezier(V a,V b,V c,float f){return mix(mix(a,b,f),mix(b,c,f),f);}
const int warm[]={0xffb323,0xfc4621,0xff8111,0xffca28,0xffec8c,0xdb242d,0xffdc52};
const int cool[]={0x072da7,0x165dd4,0x459aff,0x80ecf3,0x4735ac,0x16bbcd,0x1152e9};
const int flora[]={0xfc3961,0xffb51f,0xff632b,0xff7898,0x1470ef,0x25c4de,0xf1c7ff,0x9351d4,0xffdc37};
