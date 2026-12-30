// Scripted actors of a scene (house layers and the two red characters).
// From classes.dex: Dummy and Dumber walk at 4 units/s and are drawn 8.6 px above their body centre;
// AnimatedEntity is drawn centred on its position. Scripted animations freeze a walker.
#pragma once
#include "core.hpp"

struct Actor {
  long long sid=0; bool walker=false,front=false,hidden=false,flip=false,left=false,right=false;
  std::string kind,def,anim,shown; Hero body; float t=0;
  bool flying=false; float speed=0,dir=0,turn=0; // Ally: free flight driven by the script
  std::string name()const{
    if(!anim.empty()) return anim;
    if(!walker) return def;
    return kind+(fabsf(body.vx)>0.01f?"Walk":"Idle");
  }
  bool flipped()const{ return walker&&(anim.empty()?!body.right:flip); }
  void step(const Sector& s,float dt){
    if(walker){
      if(anim.empty()){ Input in; in.left=left; in.right=right; body.walking=true; body.step(s,in,dt); }
      else body.vx=0;
    }
    if(flying){ dir+=turn*dt; body.x+=speed*cosf(dir)*dt; body.y+=speed*sinf(dir)*dt; }
    std::string n=name(); if(n!=shown){ shown=n; t=0; } else t+=dt;
  }
};

// Entity lines: "W sid kind x y" (walker) and "A sid animation front x y" (animated entity).
inline bool parseActor(const char* l,std::vector<Actor>& v){
  Actor a; char n[64]; int front; float x,y;
  if(sscanf(l,"W %lld %63s %f %f",&a.sid,n,&x,&y)==4){ a.walker=true; a.kind=n; }
  else if(sscanf(l,"A %lld %63s %d %f %f",&a.sid,n,&front,&x,&y)==5){ a.def=n; a.front=front!=0; }
  else return false;
  a.body.place(x,y); v.push_back(a); return true;
}
inline Actor* findActor(std::vector<Actor>& v,long long sid){ for(auto& a:v) if(a.sid==sid) return &a; return nullptr; }

enum ActorCmd { NOT_ACTOR, ACTOR_DONE, ACTOR_WAIT };
// Script lines: "actl sid [left] [right]", "ahide sid 0|1", "aanim sid flip [name]", "auntil sid X|Y GTE|LTE value".
inline ActorCmd actorCommand(std::vector<Actor>& v,const char* c){
  long long sid; int n=0; char a[64]={0},b[64]={0}; float val=0,x=0,y=0,turn=0;
  if(sscanf(c,"aspawn %lld %63s %f %f",&sid,a,&x,&y)==4){
    Actor* p=findActor(v,sid); if(!p){ v.push_back(Actor()); p=&v.back(); }
    *p=Actor(); p->sid=sid; p->def=a; p->flying=p->front=true; p->body.place(x,y); return ACTOR_DONE; }
  if(sscanf(c,"amove %lld %f %f %f %f",&sid,&val,&x,&y,&turn)==5){ if(Actor* p=findActor(v,sid)){ if(x!=0||y!=0) p->dir=atan2f(y,x); p->speed=val; p->turn=turn; } return ACTOR_DONE; }
  if(sscanf(c,"apos %lld %f %f",&sid,&x,&y)==3){ if(Actor* p=findActor(v,sid)) p->body.place(x,y); return ACTOR_DONE; }
  if(sscanf(c,"actl %lld%n",&sid,&n)==1){ if(Actor* p=findActor(v,sid)){ p->left=strstr(c+n," left")!=nullptr; p->right=strstr(c+n," right")!=nullptr; } return ACTOR_DONE; }
  if(sscanf(c,"ahide %lld %d",&sid,&n)==2){ if(Actor* p=findActor(v,sid)) p->hidden=n!=0; return ACTOR_DONE; }
  int flip=0;
  if(sscanf(c,"aanim %lld %d %63s",&sid,&flip,a)>=2){ if(Actor* p=findActor(v,sid)){ p->anim=a; p->flip=flip!=0; } return ACTOR_DONE; }
  if(sscanf(c,"auntil %lld %63s %63s %f",&sid,a,b,&val)==4){
    Actor* p=findActor(v,sid); if(!p) return ACTOR_DONE;
    float q=a[0]=='X'?p->body.x:p->body.y; return (b[0]=='G'?q>=val:q<=val)?ACTOR_DONE:ACTOR_WAIT;
  }
  return NOT_ACTOR;
}
