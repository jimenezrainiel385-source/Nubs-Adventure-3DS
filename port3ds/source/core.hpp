// Terrain and hero movement. Constants from the decompiled Java; 1 unit = 1 tile = 8 px.
// Approximation: tile-grid collision instead of the original Box2D bodies and rails.
#pragma once
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
struct Sector {
  std::string name; int x,y,w,h,cols,rows; std::string tiles; // row 0 = bottom
  int at(int i,int j)const{ if(i<0||i>=cols||j<0||j>=rows) return 0; return tiles[j*cols+i]-'0'; }
  bool contains(int bx,int by)const{ return bx>=x&&bx<x+w&&by>=y&&by<y+h; }
};
inline std::vector<Sector> loadSectors(const std::string& path){
  std::vector<Sector> v; FILE* f=fopen(path.c_str(),"rb"); if(!f) return v; char n[32]; Sector s;
  while(fscanf(f,"%31s %d %d %d %d",n,&s.x,&s.y,&s.w,&s.h)==5){
    s.name=n; s.cols=s.w*63; s.rows=s.h*63; s.tiles.assign((size_t)s.cols*s.rows,'0');
    if(fscanf(f," ")<0) break;
    if(fread(&s.tiles[0],1,s.tiles.size(),f)!=s.tiles.size()) break;
    v.push_back(s);
  }
  fclose(f); return v;
}
// Tile codes: 1 block, 2/5 floor slopes, 3/4 ceiling slopes (Map.findEdges).
inline bool solidAt(const Sector& s,float x,float y){
  int i=(int)floorf(x),j=(int)floorf(y); float fx=x-i,fy=y-j;
  switch(s.at(i,j)){ case 0: return false; case 2: return fy<1-fx; case 5: return fy<fx; case 3: return fy>fx; case 4: return fy>1-fx; default: return true; }
}
inline bool floorBetween(const Sector& s,float x,float from,float to,float& out){
  for(float y=from;y>=to;y-=1.f/16){
    if(!solidAt(s,x,y)) continue;
    float lo=y,hi=y+1.f/16; for(int k=0;k<6;k++){ float m=(lo+hi)/2; if(solidAt(s,x,m)) lo=m; else hi=m; }
    out=lo; return true;
  }
  return false;
}
struct Input { bool left=false,right=false,jump=false; };
struct Hero {
  static constexpr float W=0.88f,H=1.79f,WALK=4,RUN=7,JUMP=11,GRAV=-23,AIRDRAG=13,MAXFALL=20;
  float x=0,y=0,vx=0,vy=0,jumpEnergy=0,apex=-1e9f; bool ground=false,right=true,dead=false,jumpHeld=false,walking=false;
  void place(float px,float py){ x=px; y=apex=py; vx=vy=jumpEnergy=0; ground=false; dead=false; }
  bool wall(const Sector& s,float nx,float side)const{ for(float h:{-0.35f,0.2f,0.8f}) if(solidAt(s,nx+side*W/2,y+h)) return true; return false; }
  void step(const Sector& s,const Input& in,float dt){
    if(dead) return;
    float speed=walking?WALK:RUN;
    if(in.right){ vx=speed; right=true; } else if(in.left){ vx=-speed; right=false; }
    else if(ground) vx=0;
    else { vx-=(vx>0?1:vx<0?-1:0)*AIRDRAG*dt; if(fabsf(vx)<0.1f) vx=0; }
    bool press=in.jump&&!jumpHeld; jumpHeld=in.jump;
    if(press&&ground){ jumpEnergy=0.17f; ground=false; }
    bool jumping=in.jump&&jumpEnergy>0;
    if(jumping){ vy=JUMP; jumpEnergy-=dt; }
    else if(!ground){ jumpEnergy=0; if(vy>=0&&!in.jump) vy-=18*dt; vy+=GRAV*dt; }
    float dx=vx*dt, feet=y-H/2;
    if(ground&&dx){ // the original moves along the rail: speed is measured along the slope
      float a,b; if(floorBetween(s,x-0.1f,feet+0.4f,feet-0.4f,a)&&floorBetween(s,x+0.1f,feet+0.4f,feet-0.4f,b)){ float m=(b-a)/0.2f; if(fabsf(m)<1.5f) dx/=sqrtf(1+m*m); } }
    if(dx&&!wall(s,x+dx,dx>0?1:-1)) x+=dx;
    if(ground){ float g; if(floorBetween(s,x,feet+0.5f,feet-0.5f,g)){ y=g+H/2; vy=0; } else ground=false; }
    else {
      float ny=y+vy*dt;
      if(vy>0){ if(solidAt(s,x,ny+H/2)){ vy=0; jumpEnergy=0; } else y=ny; }
      else { float g; if(floorBetween(s,x,feet+0.05f,ny-H/2,g)){ if(apex-y>MAXFALL) dead=true; y=g+H/2; vy=0; ground=true; } else y=ny; }
    }
    apex=ground?y:std::max(apex,y);
  }
  // Same order and thresholds as HeroRepresentation.update in the original classes.dex.
  const char* anim()const{
    if(ground) return fabsf(vx)<0.01f?"heroIdle":walking?"heroWalk":"heroRun";
    if(vy>2.6f) return "heroJumpUp";
    if(vy<-1.8f) return apex-y>MAXFALL?"heroFall":"heroFallDown2";
    return vy<0?"heroFallDown1":"heroMidAir";
  }
};
