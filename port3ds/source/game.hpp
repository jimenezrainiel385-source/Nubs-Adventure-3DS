// Portable game rules: entities of a sector, scripts, triggers, saving. No 3DS code here (tested on PC).
#pragma once
#include <map>
#include "core.hpp"
#include "actors.hpp"
#include "effects.hpp"
#include "camera.hpp"
#include "env.hpp"

#include "dialog.hpp"
struct Save {
  int bx=1,by=30; long long spawn=0; int houseBuilt=0,money=0; bool boomerang=false,umbrella=false;
  std::set<std::string> scripts,items; std::set<long long> diamonds,keys,signGates,sliverGates,keyGates,switches,beamers,riddles;
  std::set<int> signs; std::set<std::pair<int,int>> visited; int normalKeys=0,blueKeys=0;
  bool write(const std::string& path)const{
    std::string tmp=path+".tmp"; FILE* f=fopen(tmp.c_str(),"wb"); if(!f) return false;
    fprintf(f,"NUBS2\nP %d %d %lld %d %d %d %d %d %d\n",bx,by,spawn,houseBuilt,money,boomerang,umbrella,normalKeys,blueKeys);
    for(auto& s:scripts) fprintf(f,"S %s\n",s.c_str());
    for(auto& s:items) fprintf(f,"I %s\n",s.c_str());
    const std::set<long long>* sets[]={&diamonds,&keys,&signGates,&sliverGates,&keyGates,&switches,&beamers,&riddles};
    for(int k=0;k<8;k++) for(auto v:*sets[k]) fprintf(f,"L %d %lld\n",k,v);
    for(int v:signs) fprintf(f,"G %d\n",v);
    for(auto& v:visited) fprintf(f,"V %d %d\n",v.first,v.second);
    fprintf(f,"END\n"); if(fclose(f)!=0) return false;
    remove(path.c_str()); return rename(tmp.c_str(),path.c_str())==0;
  }
  bool parse(const std::string& path){
    FILE* f=fopen(path.c_str(),"rb"); if(!f) return false; Save t; char line[256]; bool ok=false,complete=false;
    if(fgets(line,sizeof line,f)&&!strncmp(line,"NUBS2",5)) while(fgets(line,sizeof line,f)){
      char s[128]; int a,b,c,d,e,g,h; long long v;
      if(sscanf(line,"P %d %d %lld %d %d %d %d %d %d",&a,&b,&v,&c,&d,&e,&g,&h,&t.blueKeys)==9){ t.bx=a;t.by=b;t.spawn=v;t.houseBuilt=c;t.money=d;t.boomerang=e;t.umbrella=g;t.normalKeys=h; ok=true; }
      else if(sscanf(line,"S %127s",s)==1) t.scripts.insert(s);
      else if(sscanf(line,"I %127s",s)==1) t.items.insert(s);
      else if(sscanf(line,"L %d %lld",&a,&v)==2&&a>=0&&a<8){ std::set<long long>* sets[]={&t.diamonds,&t.keys,&t.signGates,&t.sliverGates,&t.keyGates,&t.switches,&t.beamers,&t.riddles}; sets[a]->insert(v); }
      else if(sscanf(line,"G %d",&a)==1) t.signs.insert(a);
      else if(sscanf(line,"V %d %d",&a,&b)==2) t.visited.insert({a,b});
      else if(!strncmp(line,"END",3)) complete=true;
    }
    fclose(f); if(!ok||!complete) return false; *this=t; return true;
  }
  bool read(const std::string& path){ return parse(path)||parse(path+".tmp"); }
};

struct Zone { float x,y,w,h; std::string script; bool fired=false; };
struct Exit { float x,y; int dx,dy; bool inside=true; };
struct Spawn { long long sid; float x,y; bool right,isDefault; };
struct Pickup { long long sid; float x,y; char kind; std::string type; };

// Scenes of this increment (the opening chain). Other scripts stay dormant until their actors exist.
inline bool implemented(const std::string& n){
  for(const char* s:{"theFall","theWakeUp","enableRunningAndControls","showJumpTip","findDestroyedHouse","theDropOff","showInteractTip","showMinimapTip"}) if(n==s) return true;
  return false;
}

struct Script {
  std::string name; std::vector<std::string> cmds; size_t pc=0; float wait=0,untilTime=0; bool active=false,onlyOnce=false,saveAtEnd=false,canSkip=false;
};

struct Game {
  std::string root,savePath; std::vector<Sector> sectors; int cur=0; Hero hero; Save save; Script script;
  std::vector<Zone> zones; std::vector<Exit> exits; std::vector<Spawn> spawns; std::vector<Pickup> pickups; std::string initialScript;
  std::vector<Actor> actors; float talkTime=0,mdir=0; // talkTime: dialogs with autoContinueAfter; mdir: angle kept by scripted moves
  Effects effects;
  FollowCam cam; bool camInstant=true;
  EnvState env;
  std::vector<Deco> decos;
  std::map<std::string,std::pair<bool,int>> sectorEnv; // name -> (dark, tileset)
  std::map<std::string,std::string> sectorMusic; // name -> music track from m.xml
  // presentation state driven by scripts
  bool canMove=true,canJump=true,canAct=true,letterbox=false,camFixed=false,hidden=false,talking=false,skipping=false;
  float camX=0,camY=0,zoomMul=1,fade=0,fadeTarget=0,fadeSpeed=0,tipTime=0; std::string anim,dialogId,speaker,tip,notice;
  Input pad; bool freeMove=false; float fx=0,fy=0,turn=0; int pendingX=-999,pendingY=0;

  bool init(const std::string& r,const std::string& sv){ root=r; savePath=sv; sectors=loadSectors(r+"/sectors.txt"); loadCheckpoints(); loadDialogData(); loadEnvMeta(); return !sectors.empty(); }
  int sectorAt(int bx,int by)const{ for(size_t i=0;i<sectors.size();i++) if(sectors[i].contains(bx,by)) return (int)i; return -1; }
  const Sector& sector()const{ return sectors[cur]; }

  void resetScene(){
    canMove=canJump=canAct=true; letterbox=camFixed=hidden=talking=freeMove=false; zoomMul=1; fade=fadeTarget=0; anim=tip=""; pad=Input(); script=Script(); effects=Effects(); cam=FollowCam();
    auto it=sectorEnv.find(sector().name);
    bool isDark=it!=sectorEnv.end()?it->second.first:false;
    int ts=it!=sectorEnv.end()?it->second.second:0;
    env.resetForSector(isDark,ts);
    auto mt=sectorMusic.find(sector().name);
    if(mt!=sectorMusic.end()&&!mt->second.empty()) effects.music=mt->second;
  }

  void loadEntities(){
    zones.clear(); exits.clear(); spawns.clear(); pickups.clear(); actors.clear(); decos.clear(); env.grass.clear(); initialScript="";
    FILE* f=fopen((root+"/ent/"+sector().name+".txt").c_str(),"rb"); if(!f) return; char l[256];
    while(fgets(l,sizeof l,f)){
      char k,s[64]={0}; long long sid; float x,y,w,h; int a,b;
      if(parseActor(l,actors)) continue;
      if(sscanf(l,"P %f %f",&x,&y)==2){ env.addGrass(x,y); continue; }
      if(sscanf(l,"I %63s",s)==1) initialScript=s;
      else if(sscanf(l,"F %d %f %f",&a,&x,&y)==3) decos.push_back({0,a,x,y,x*1.73f+y*0.61f});
      else if(sscanf(l,"R %d %f %f",&a,&x,&y)==3) decos.push_back({1,a,x,y,0.f});
      else if(sscanf(l,"T %f %f %f %f %63s",&x,&y,&w,&h,s)==5) zones.push_back({x,y,w,h,s});
      else if(sscanf(l,"X %f %f %d %d",&x,&y,&a,&b)==4) exits.push_back({x,y,a,b});
      else if(sscanf(l,"S %lld %f %f %d %d",&sid,&x,&y,&a,&b)==5) spawns.push_back({sid,x,y,a!=0,b!=0});
      else if(sscanf(l,"%c %lld %f %f %63s",&k,&sid,&x,&y,s)==5&&(k=='D'||k=='K'||k=='G')){
        bool got=k=='D'?save.diamonds.count(sid):k=='K'?save.keys.count(sid):save.signs.count(atoi(s));
        if(!got) pickups.push_back({sid,x,y,k,s});
      }
    }
    fclose(f);
  }
  const Spawn* findSpawn(long long sid)const{ for(auto& s:spawns) if(s.sid==sid) return &s; for(auto& s:spawns) if(s.isDefault) return &s; return spawns.empty()?nullptr:&spawns[0]; }

  void enter(int index,float x,float y,bool facing){
    cur=index; resetScene(); loadEntities(); hero.place(x,y); hero.right=facing; hero.walking=false;
    env.syncCheckpointFromSave(save.spawn);
    save.visited.insert({sector().x,sector().y});
    for(auto& e:exits) e.inside=touches(e.x,e.y,1,1);
  }
  void startInitial(){ if(!initialScript.empty()) run(initialScript); }

  void newGame(){
    save=Save(); int i=sectorAt(1,30); if(i<0) i=0; cur=i; loadEntities(); const Spawn* s=findSpawn(0);
    enter(i,s?s->x:2,s?s->y:2,true); if(s) setSpawn(s->sid); startInitial();
  }
  bool loadGame(){
    Save t; if(!t.read(savePath)) return false; int i=sectorAt(t.bx,t.by); if(i<0) return false; save=t; respawn(); return true;
  }
  void respawn(){
    int i=sectorAt(save.bx,save.by); if(i<0) i=cur; cur=i; loadEntities(); const Spawn* s=findSpawn(save.spawn);
    float x=s?s->x:2,y=s?s->y:2; bool r=s?s->right:true;
    for(auto& p:pickupsAll()) if(p.sid==save.spawn){ x=p.x; y=p.y; }
    enter(i,x,y,r); startInitial();
  }
  // collected objects can be the respawn point, so their positions must be known even once collected
  std::vector<Pickup> pickupsAll()const{
    std::vector<Pickup> v; FILE* f=fopen((root+"/ent/"+sector().name+".txt").c_str(),"rb"); if(!f) return v; char l[256];
    while(fgets(l,sizeof l,f)){ char k,s[64]; long long sid; float x,y; if(sscanf(l,"%c %lld %f %f %63s",&k,&sid,&x,&y,s)==5&&(k=='D'||k=='K'||k=='G')) v.push_back({sid,x,y,k,s}); }
    fclose(f); return v;
  }
  void write(){ if(!save.write(savePath)) notice="No se pudo guardar"; }
  void setSpawn(long long sid){ save.bx=sector().x; save.by=sector().y; save.spawn=sid; }

  // Arrive in the sector that holds block (bx,by): nearest spawn point to the global tile position.
  bool travel(int bx,int by,float gx,float gy,bool scripted){
    int i=sectorAt(bx,by); if(i<0){ notice="Zona fuera de esta version"; return false; }
    if(bx!=7||by!=30) write(); // the original saves when leaving, before the next sector sets its spawn point
    cur=i; loadEntities(); const Spawn* best=nullptr;
    if(scripted) best=findSpawn(0);
    else { float bd=1e18f, lx=gx-sector().x*63, ly=gy-sector().y*63; for(auto& s:spawns){ float d=(s.x-lx)*(s.x-lx)+(s.y-ly)*(s.y-ly); if(d<bd){ bd=d; best=&s; } } }
    long long sid=best?best->sid:0; enter(i,best?best->x:2,best?best->y:2,best?best->right:true);
    if(best) setSpawn(sid);
    startInitial(); return true;
  }

  bool touches(float x,float y,float w,float h)const{ return fabsf(hero.x-x)<=(w+Hero::W)/2 && fabsf(hero.y-y)<=(h+Hero::H)/2; }

  void run(const std::string& n){
    if(!implemented(n)||save.scripts.count(n)) return;
    FILE* f=fopen((root+"/scripts/"+n+".txt").c_str(),"rb"); if(!f) return; Script s; s.name=n; char l[256];
    while(fgets(l,sizeof l,f)){ l[strcspn(l,"\r\n")]=0; int a,b,c; if(sscanf(l,"flags %d %d %d",&a,&b,&c)==3){ s.onlyOnce=a; s.saveAtEnd=b; s.canSkip=c; } else if(*l) s.cmds.push_back(l); }
    fclose(f); s.active=true; script=s; talking=false;
  }
  void finish(){
    if(script.onlyOnce) save.scripts.insert(script.name);
    bool sv=script.saveAtEnd; script=Script(); letterbox=camFixed=talking=freeMove=skipping=false; zoomMul=1; fadeTarget=fade=0; pad=Input(); anim="";
    if(sv) write();
  }
  bool condition(const char* kind,const char* arg)const{
    if(!strcmp(kind,"boomerang")) return save.boomerang;
    if(!strcmp(kind,"diamonds")) return save.money>=atoi(arg);
    if(!strcmp(kind,"item")) return save.items.count(arg)>0;
    if(!strcmp(kind,"sign")) return save.signs.count(atoi(arg))>0;
    return false;
  }
  Dialog dlg; std::map<std::string,std::string> text; std::map<std::string,AvatarRegion> avatars;
  void loadDialogData(){
    FILE* f=fopen((root+"/text_es.txt").c_str(),"rb"); static char l[1024];
    while(f&&fgets(l,sizeof l,f)){ l[strcspn(l,"\r\n")]=0; char* t=strchr(l,'\t'); if(t){ *t=0; text[l]=t+1; } }
    if(f) fclose(f);
    f=fopen((root+"/avatars.txt").c_str(),"rb"); char n[64]; AvatarRegion a;
    while(f&&fscanf(f,"%63s %d %d %d %d",n,&a.x,&a.y,&a.w,&a.h)==5) avatars[n]=a;
    if(f) fclose(f);
  }
  void runScript(float dt,bool confirm){
    if(!script.active) return;
    if(script.wait>0){ script.wait-=dt; return; }
    if(talking){
      if(!skipping){
        dlg.update(dt,confirm);
        // autoContinueAfter counts from the moment the text is complete, as in the original
        if(talkTime>0&&dlg.ready()){ talkTime-=dt; if(talkTime<=0) dlg.finished=true; }
        if(!dlg.finished) return;
      }
      talking=false;
    }
    while(script.active&&script.pc<script.cmds.size()){
      const char* c=script.cmds[script.pc++].c_str(); char a[64]={0},b[64]={0}; float v=0,w=0,z=0,u=0; int n=0;
      ActorCmd ac=actorCommand(actors,c);
      if(ac==ACTOR_WAIT&&script.untilTime<20){ script.untilTime+=dt; script.pc--; return; } // 20 s: safety limit only
      if(ac!=NOT_ACTOR){ script.untilTime=0; continue; }
      if(effects.command(c,skipping)) continue;
      if(sscanf(c,"sleep %f",&v)==1){ script.wait=v; return; }
      if(sscanf(c,"jmp %d",&n)==1) script.pc=n;
      else if(sscanf(c,"unless %63s %63s %d",a,b,&n)==3){ if(!condition(a,b)) script.pc=n; }
      else if(sscanf(c,"letterbox %f",&v)==1) letterbox=v!=0;
      else if(sscanf(c,"controls %f %f %f",&v,&w,&z)==3){ canMove=v!=0; canJump=w!=0; canAct=z!=0; }
      else if(sscanf(c,"walking %f",&v)==1) hero.walking=v!=0;
      else if(!strncmp(c,"control",7)){ pad=Input(); pad.left=strstr(c," left"); pad.right=strstr(c," right"); pad.jump=strstr(c," actionA"); }
      else if(sscanf(c,"until %63s %63s %f",a,b,&v)==3){
        float p=a[0]=='X'?hero.x:hero.y; bool done=b[0]=='G'?p>=v:p<=v;
        if(!done&&script.untilTime<20){ script.untilTime+=dt; script.pc--; return; }
        script.untilTime=0;
      }
      else if(sscanf(c,"camera %f %f %f",&v,&w,&z)>=2){ camInstant=z!=0; camFixed=true; camX=v; camY=w; }
      else if(!strcmp(c,"camerafree")) camFixed=false;
      else if(sscanf(c,"zoom %f",&v)==1) zoomMul=v;
      else if(sscanf(c,"pos %f %f",&v,&w)==2){ freeMove=false; hero.place(v,w); }
      else if(sscanf(c,"move %f %f %f %f %f",&v,&w,&z,&u,&turn)==5){ // as AdvancedWalker.actOn: angle from direction, previous angle if none
        if(w!=0||z!=0) mdir=atan2f(z,w); freeMove=u!=0; fx=v*cosf(mdir); fy=v*sinf(mdir); }
      else if(sscanf(c,"fade %f %f",&v,&w)==2){ fadeTarget=v; if(w<=0){ fade=v; fadeSpeed=0; } else fadeSpeed=1/w; }
      else if(sscanf(c,"particle %63s %f %f",a,&v,&w)==3){ if(!strcmp(a,"chimneySmoke1")) env.addSmokeEmitter(v,w); }
      else if(sscanf(c,"hide %f",&v)==1) hidden=v!=0;
      else if(!strncmp(c,"anim",4)) anim=strlen(c)>5?c+5:"";
      else if(sscanf(c,"tip %63s",a)==1){ tip=a; tipTime=6; }
      else if(sscanf(c,"dialog %63s %63s %f",a,b,&v)>=2){
        char av[64]="-"; int side=0; sscanf(c,"dialog %*s %*s %*s %63s %d",av,&side);
        dialogId=a; speaker=b; talking=true; talkTime=v;
        auto t=text.find(dialogId); auto r=avatars.find(av);
        dlg.open(speaker,t==text.end()?dialogId:t->second,r==avatars.end()?AvatarRegion():r->second,side!=0);
        return;
      }
      else if(sscanf(c,"sector %f %f",&v,&w)==2){ int X=(int)v,Y=(int)w; finish(); travel(X,Y,0,0,true); return; }
    }
    if(script.active) finish();
  }
  void skip(){ // original fast-forward: the script runs at high speed with dialogs skipped
    if(!script.active||!script.canSkip) return; std::string n=script.name; skipping=true;
    for(int i=0;i<4000&&script.active&&script.name==n;i++){ script.wait=0; runScript(1.f/30,true); physics(Input(),1.f/30); }
    skipping=false;
  }
  void physics(const Input& user,float dt){
    Input in; if(script.active&&(!canMove||pad.left||pad.right||pad.jump)) in=pad;
    if(canMove){ in.left|=user.left; in.right|=user.right; } if(canJump) in.jump|=user.jump;
    if(freeMove){ if(turn){ float c=cosf(turn*dt),s=sinf(turn*dt),x=fx*c-fy*s; fy=fx*s+fy*c; fx=x; mdir+=turn*dt; } hero.x+=fx*dt; hero.y+=fy*dt; hero.apex=hero.y; hero.ground=false; hero.vx=fx; hero.vy=0; }
    else if(script.active&&!anim.empty()){ hero.vx=hero.vy=0; } // scripted animation: no walking or gravity, as in the original
    else {
      bool wasGround=hero.ground; float fallVy=hero.vy;
      hero.step(sector(),in,dt);
      bool takeoff=wasGround&&!hero.ground&&hero.vy>0, landing=!wasGround&&hero.ground&&fallVy<-5;
      if((takeoff||landing)&&!skipping) env.triggerDust(hero.x,hero.y-Hero::H/2);
    }
    for(auto& a:actors) a.step(sector(),dt);
    effects.step(dt);
    cam.step(camFixed?camX:hero.x,camFixed?camY:hero.y,camFixed&&camInstant,!camFixed&&!freeMove&&anim.empty(),hero.vx,hero.vy,dt);
    bool hasCp=false; float cpx=0,cpy=0;
    for(auto& sp:spawns) if(isCheckpoint(sp.sid)){ hasCp=true; cpx=sp.x; cpy=sp.y-0.89f; if(sp.sid==save.spawn) break; }
    float vx=std::max(12.5f,std::min(cam.x,sector().cols-12.5f)), vy=std::max(7.5f,std::min(cam.y,sector().rows-7.5f)); // what is on screen
    env.step(dt,decos,vx,vy,hasCp,cpx,cpy);
  }
  void update(const Input& in,bool confirm,float dt){
    if(fade!=fadeTarget){ float d=fadeSpeed*dt; fade=fade<fadeTarget?std::min(fadeTarget,fade+d):std::max(fadeTarget,fade-d); }
    if(tipTime>0) tipTime-=dt;
    int before=cur; runScript(dt,confirm); if(before!=cur) return;
    physics(in,dt);
    if(script.active) return;
    const Sector& s=sector();
    if(hero.y<-2) hero.dead=true;
    hero.x=std::min(std::max(hero.x,0.5f),s.cols-0.5f);
    if(hero.dead){ if(confirm) respawn(); return; }
    for(auto& e:exits){
      bool t=touches(e.x,e.y,1,1);
      if(t&&!e.inside){
        float gx=s.x*63+std::max(1.f,std::min(s.cols-1.f,e.x)), gy=s.y*63+std::max(1.f,std::min(s.rows-1.f,e.y));
        e.inside=true; travel((int)(gx/63)+e.dx,(int)(gy/63)+e.dy,gx,gy,false); return;
      }
      e.inside=t;
    }
    for(size_t i=0;i<pickups.size();i++){
      Pickup p=pickups[i]; if(!touches(p.x,p.y,1,1)) continue;
      if(p.kind=='D'){ save.diamonds.insert(p.sid); save.money+=atoi(p.type.c_str()); }
      else if(p.kind=='K'){ save.keys.insert(p.sid); (p.type=="Blue"?save.blueKeys:save.normalKeys)++; }
      else save.signs.insert(atoi(p.type.c_str()));
      pickups.erase(pickups.begin()+i); setSpawn(p.sid); write(); break;
    }
    for(auto& sp:spawns) if(!sp.isDefault&&sp.sid!=save.spawn&&isCheckpoint(sp.sid)&&fabsf(hero.x-sp.x)<0.6f&&fabsf(hero.y-(sp.y-0.89f+2.5f))<3.4f){ setSpawn(sp.sid); env.activateCheckpoint(sp.sid,sp.x,sp.y-0.89f); write(); }
    for(auto& z:zones) if(!z.fired&&touches(z.x,z.y,z.w,z.h)){ z.fired=true; run(z.script); }
  }
  std::set<long long> checkpoints;
  bool isCheckpoint(long long sid)const{ return checkpoints.count(sid)>0; }
  void loadCheckpoints(){ FILE* f=fopen((root+"/checkpoints.txt").c_str(),"rb"); long long v; while(f&&fscanf(f,"%lld",&v)==1) checkpoints.insert(v); if(f) fclose(f); }
  void loadEnvMeta(){ FILE* f=fopen((root+"/env.txt").c_str(),"rb"); char l[160],n[64],m[64]; int dk,ts;
    while(f&&fgets(l,sizeof l,f)){ m[0]=0; int k=sscanf(l,"%63s %d %d %63s",n,&dk,&ts,m);
      if(k>=3){ sectorEnv[n]={dk!=0,ts}; if(k==4&&strcmp(m,"-")!=0) sectorMusic[n]=m; } }
    if(f) fclose(f); }
};
