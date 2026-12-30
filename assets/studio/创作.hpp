// 新主题从这里开始。保留 scene 6 的灯河，scene 7 可按新分镜设计。
#include "灯河.hpp"
#include "星潮.hpp"

void makeSet(Mesh& m, const Shot& shot){
 if(shot.scene==6) {festivalSet(m,shot.seed);return;}
 if(shot.scene==9) {grassland(m,false);return;}
 alps(m,shot.seed,false);
 m.plane(O,X*300,Z*300,Pen(0xffffff,0,WATER));
}

void direct(Mesh& m, Frame& f, const Shot& shot, float u){
 if(shot.scene==6) {riverFlight(m,f,shot.seed,f.t/8.f);return;}
 if(shot.scene==8) {starFlight(m,f,shot);return;}
 if(shot.scene==9) {flowerSweep(m,f,shot.seed);return;}
 // 示例中，纸鹤掠过水面，颜色沿落点铺开。
 float t=f.t;
 float phase=t/7.f;
 V eye={1.75f*sinf(phase*5),1.35f+1.31f*ease(.3,.82,phase),-19+33*phase};
 f.camera(eye,eye+Z+.07f*Y,1.85f,.069f*sinf(t));
 f.u.sun=q4(norm(Z+.29f*Y),1);
 V p=f.screen(.24f*sinf(7*phase),-.18f+.12f*sinf(t*1.86f),5.7f);
 f.u.ctl.z=2;
 f.u.spot=q4(p,0);
 f.u.params.y=-3+151*ease(.15,.92,phase);
 f.u.params.x=ease(.21,.74,phase);
 crane(m,f,p,norm(Z+X*.26f*cosf(phase*7)),.97f,.31f*cosf(7*phase),t*7.3f);
 arcs(m,f,V{p.x,0,p.z},(phase-.23f)*7,2.57f,shot.seed,1,7);
 glints(m,f,p+Z*6,V{7,4,9},186,shot.seed,ease(.31,.63,phase));
}
