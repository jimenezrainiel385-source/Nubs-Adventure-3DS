// Camera follow from classes.dex camera/Camera.update (original runs it per frame at 60 fps).
// Following Nubs: 20 px dead zone per axis, step = rest/10 (rest/(100/speed) above 10 tiles/s).
// Script positions and scripted states: rest/20, or a jump when the script says instant.
// Not reproduced yet: velocity look-ahead and attractors.
#pragma once
#include <cmath>

struct FollowCam {
  float x=0,y=0; bool ready=false;
  static float axis(float pos,float target,float vel,bool platformer,float dt){
    float d=target-pos, dead=platformer?20.f/8:0, div=20;
    if(platformer){ float v=fabsf(vel); div=v<=10?10:100/v; if(div<1) div=1; }
    float rest=fabsf(d)-dead; if(rest<=0) return pos;
    return pos+copysignf(rest,d)*(1-powf(1-1/div,dt*60));
  }
  void step(float tx,float ty,bool snap,bool platformer,float vx,float vy,float dt){
    if(!ready||snap||fabsf(tx-x)>40||fabsf(ty-y)>40){ x=tx; y=ty; ready=true; return; } // first frame or teleport
    x=axis(x,tx,vx,platformer,dt); y=axis(y,ty,vy,platformer,dt);
  }
};
