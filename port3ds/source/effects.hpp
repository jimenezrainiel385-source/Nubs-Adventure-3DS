// Scripted presentation effects: camera hit and shake, exclamation mark, sound and music requests.
// Formulas from classes.dex (CameraModifierHit, CameraModifierShake, Mark). Offsets are in world px.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Sfx { std::string name; float volume; };
struct Hit { float t,len,power,dir; };
struct Shake { float t,len,power,rise,fall; };

inline float rand01(){ return rand()/(float)RAND_MAX; }

struct Effects {
  std::vector<Hit> hits; std::vector<Shake> shakes; std::vector<Sfx> sounds; std::string music;
  long long markSid=0; bool markQuestion=false; float markT=-1; // seconds since shown, <0 = none
  float ox=0,oy=0;

  static float hitAmount(float p){ // outExpo up to 20%, then inOutCubic back to 0
    if(p<0.2f) return 1-powf(2,-10*p/0.2f);
    float q=(p-0.2f)/0.8f; float e=q<0.5f?4*q*q*q:1-powf(-2*q+2,3)/2; return 1-e;
  }
  static float shakeAmount(const Shake& s,float p){
    if(p<s.rise) return s.power*p/s.rise;
    if(p>s.fall) return s.power*(1-(p-s.fall)/(1-s.rise));
    return s.power;
  }
  float markScale()const{ // pop in, one bounce, pop out; lasts 2 s
    float p=markT/2; if(p<0.1f) return 10*p; if(p>0.9f) return 10*(1-p);
    if(p<0.5f){ float u=(p-0.1f)/0.4f; return 1+sinf(20*u)*0.1f*(1-u); } return 1;
  }
  void step(float dt){
    ox=oy=0;
    for(size_t i=0;i<hits.size();){ Hit& h=hits[i]; h.t+=dt; float p=h.t/h.len; if(p>=1){ hits.erase(hits.begin()+i); continue; }
      float a=h.power*20*hitAmount(p); ox+=cosf(h.dir)*a; oy+=sinf(h.dir)*a; i++; }
    for(size_t i=0;i<shakes.size();){ Shake& s=shakes[i]; s.t+=dt; float p=s.t/s.len; if(p>=1){ shakes.erase(shakes.begin()+i); continue; }
      float a=shakeAmount(s,p); ox+=a*(2*rand01()-1); oy+=a*(2*rand01()-1); i++; }
    if(markT>=0){ markT+=dt; if(markT>=2) markT=-1; }
  }
  // Script lines: "hit i", "shake i time rise fall", "mark sid question", "sound name volume", "music name".
  // muted: the scene is being skipped, so only the music change is kept.
  bool command(const char* c,bool muted){
    float a,b,d,e; long long sid; int q; char n[64];
    if(sscanf(c,"hit %f",&a)==1){ if(!muted&&a>0) hits.push_back({0,a,a,rand01()*6.28319f}); return true; }
    if(sscanf(c,"shake %f %f %f %f",&a,&b,&d,&e)==4){ if(!muted&&b>0) shakes.push_back({0,b,a,d,e}); return true; }
    if(sscanf(c,"mark %lld %d",&sid,&q)==2){ if(!muted){ markSid=sid; markQuestion=q!=0; markT=0; sounds.push_back({"notification",1}); } return true; }
    if(sscanf(c,"sound %63s %f",n,&a)==2){ if(!muted) sounds.push_back({n,a}); return true; }
    if(sscanf(c,"music %63s",n)==1){ music=n; return true; }
    return false;
  }
};
