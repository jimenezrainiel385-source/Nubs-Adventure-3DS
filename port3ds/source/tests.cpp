// PC tests for the game rules, run against the real converted data.
#include "game.hpp"
static int fails=0,total=0;
#define CHECK(c) do{ total++; if(!(c)){ fails++; printf("FALLA linea %d: %s\n",__LINE__,#c); } }while(0)
static void tick(Game& g,int n,Input in=Input(),bool ok=false){ for(int i=0;i<n;i++) g.update(in,ok,1.f/60); }
static void finishScene(Game& g){ for(int i=0;i<20000&&g.script.active;i++) g.update(Input(),i%2==0,1.f/30); }
static const Zone* zone(Game& g,const char* n){ for(auto& z:g.zones) if(z.script==n) return &z; return nullptr; }
static Sector flat(){ Sector s{"t",0,0,1,1,63,63,std::string(63*63,'0')}; for(int i=0;i<63*10;i++) s.tiles[i]='1'; return s; }
static float run1s(const Sector& s,bool walking){ Hero h; h.place(5,10+Hero::H/2); h.ground=true; h.walking=walking; Input r; r.right=true; for(int i=0;i<60;i++) h.step(s,r,1.f/60); return h.x-5; }
static float jump(int held){ Sector s=flat(); Hero h; h.place(10,10+Hero::H/2); h.ground=true; float y0=h.y,top=h.y; for(int i=0;i<180;i++){ Input in; in.jump=i<held; h.step(s,in,1.f/60); top=std::max(top,h.y);} return top-y0; }
int main(){
  // movement
  Sector s=flat(); CHECK(fabsf(run1s(s,false)-7)<0.05f); CHECK(fabsf(run1s(s,true)-4)<0.05f);
  CHECK(jump(1)<2.2f); CHECK(jump(60)>4&&jump(60)<5);
  Sector sl=flat(); for(int k=0;k<20;k++){ sl.tiles[(10+k)*63+10+k]='5'; for(int i=11+k;i<63;i++) sl.tiles[(10+k)*63+i]='1'; }
  { Hero h; h.place(11,11+Hero::H/2); h.ground=true; Input r; r.right=true; float x=h.x,y=h.y; for(int i=0;i<60;i++) h.step(sl,r,1.f/60); float d=hypotf(h.x-x,h.y-y); CHECK(fabsf(d-7)<0.4f); CHECK(h.x-x<5.5f); }
  // everything below needs the converted game data: say so instead of crashing without it
  { FILE* f=fopen("romfs/sectors.txt","rb"); if(!f){ printf("SIN DATOS: falta romfs/sectors.txt (ejecutar convert.py). Pruebas sin datos: %d de %d correctas; el resto NO SE EJECUTO.\n",total-fails,total); return 2; } fclose(f); }
  // new game
  { Game h; CHECK(h.init("romfs","fall.sav")); remove("fall.sav"); h.newGame(); CHECK(h.actors.size()==4); // door, facade, Wiley, Marv
    float wiley=0,marv=0,shake=0; int n=0; std::set<std::string> heard;
    while(h.sector().x==1&&n<60*120){ h.update(Input(),false,1.f/60); n++; if(h.sector().x!=1) break; for(auto& s:h.effects.sounds) heard.insert(s.name); h.effects.sounds.clear(); shake=std::max(shake,fabsf(h.effects.ox)+fabsf(h.effects.oy)); for(auto& a:h.actors){ if(a.kind=="dummy") wiley=std::max(wiley,a.body.x); if(a.kind=="dumber") marv=std::max(marv,a.body.x); } }
    printf("theFall: %.1f s, Wiley x max %.1f, Marv x max %.1f\n",n/60.f,wiley,marv);
    CHECK(h.sector().x==3&&h.script.name=="theWakeUp"); CHECK(wiley>=44); CHECK(marv>=42); CHECK(heard.size()>=7); CHECK(shake>5); remove("fall.sav"); }
  // Ally: from the burned house to the drop-off
  { Game h; CHECK(h.init("romfs","ally.sav")); remove("ally.sav"); h.newGame(); h.skip(); h.skip();
    bool found=false; for(auto& z:h.zones) if(z.script=="findDestroyedHouse"){ h.hero.place(z.x,z.y); found=true; } CHECK(found); h.run("findDestroyedHouse");
    bool ally=false; for(int n=0;n<60*90&&h.script.name=="findDestroyedHouse";n++){ h.update(Input(),false,1.f/60); if(findActor(h.actors,2)) ally=true; }
    CHECK(ally); CHECK(h.script.name=="theDropOff");
    ally=false; for(int n=0;n<60*90&&h.script.active;n++){ h.update(Input(),false,1.f/60); if(findActor(h.actors,2)) ally=true; }
    CHECK(ally&&!h.script.active); printf("Ally: Nubs termina en %.1f %.1f\n",h.hero.x,h.hero.y); remove("ally.sav"); }
  Game g; CHECK(g.init("romfs","test.sav")); remove("test.sav"); g.newGame();
  CHECK(g.sector().x==1&&g.sector().y==30); CHECK(g.script.name=="theFall"&&g.script.active); CHECK(!g.save.boomerang&&g.save.money==0&&g.save.scripts.empty());
  g.update(Input(),false,1.f/60); CHECK(g.effects.music=="house"); // the opening script's music command runs before the sector transition
  g.skip(); CHECK(g.sector().x==3&&g.sector().y==30); CHECK(g.script.name=="theWakeUp");
  CHECK(g.effects.music=="lost"); // the destination sector default takes effect once on entry
  // control is locked during the scene
  { float x=g.hero.x; Input r; r.right=true; tick(g,60,r); CHECK(fabsf(g.hero.x-x)<0.01f); }
  g.skip(); CHECK(!g.script.active); CHECK(g.save.scripts.count("theWakeUp")==1); CHECK(g.canMove&&!g.canJump&&g.hero.walking);
  tick(g,60); float ground=g.hero.y; { Input j; j.jump=true; tick(g,10,j); CHECK(fabsf(g.hero.y-ground)<0.01f); }
  // real terrain: walking right must reach the first zone and enable running and jumping
  { Input r; r.right=true; int n=0; while(g.hero.walking&&n++<900) g.update(r,false,1.f/60); printf("zona alcanzada en x=%.1f tras %d cuadros\n",g.hero.x,n); CHECK(!g.hero.walking); tick(g,5); CHECK(g.canJump); }
  CHECK(zone(g,"enableRunningAndControls")&&zone(g,"enableRunningAndControls")->fired);
  { g.hero.walking=true; g.hero.place(53.5f,g.hero.y); tick(g,10); CHECK(g.hero.walking); g.hero.walking=false; } // fired zones stay quiet
  // one-time scenes never repeat, even after reloading
  g.run("theWakeUp"); CHECK(!g.script.active);
  g.run("showJumpTip"); finishScene(g); g.run("showJumpTip"); CHECK(g.script.active); finishScene(g); // repeatable
  g.run("theBoomerang"); CHECK(!g.script.active);
  // checkpoint and autosave
  long long cp=0; float cx=0,cy=0; for(auto& sp:g.spawns) if(g.isCheckpoint(sp.sid)){ cp=sp.sid; cx=sp.x; cy=sp.y; } CHECK(cp!=0);
  g.hero.place(cx,cy); tick(g,2); CHECK(g.save.spawn==cp);
  { Game h; h.init("romfs","test.sav"); CHECK(h.loadGame()); CHECK(h.sector().x==3&&h.save.spawn==cp); CHECK(fabsf(h.hero.x-cx)<0.1f); CHECK(!h.script.active&&!h.hero.walking&&h.canJump); }
  // death returns to the checkpoint
  g.hero.place(20,60); g.hero.dead=true; g.update(Input(),true,1.f/60); CHECK(!g.hero.dead&&fabsf(g.hero.x-cx)<0.1f);
  // story transition through the third zone
  { const Zone* z=zone(g,"findDestroyedHouse"); CHECK(z!=nullptr); if(z){ g.hero.place(z->x,z->y); g.update(Input(),false,1.f/60); CHECK(g.script.name=="findDestroyedHouse"); g.skip(); CHECK(g.sector().x==0&&g.sector().y==10); CHECK(g.script.name=="theDropOff"); g.skip(); CHECK(!g.script.active); CHECK(g.save.scripts.count("theDropOff")==1); } }
  { Game h; h.init("romfs","test.sav"); CHECK(h.loadGame()); CHECK(h.sector().x==3&&h.save.spawn==cp); } // saved on leaving: nothing has saved since arriving
  { g.write(); Game h; h.init("romfs","test.sav"); CHECK(h.loadGame()); CHECK(h.sector().x==0&&!h.script.active); }
  // pickups persist and are not offered again
  { g.cur=0; int found=-1; for(size_t i=0;i<g.sectors.size()&&found<0;i++){ g.cur=(int)i; g.loadEntities(); for(auto& p:g.pickups) if(p.kind=='D'){ found=(int)i; break; } }
    CHECK(found>=0); if(found>=0){ Pickup p; for(auto& q:g.pickups) if(q.kind=='D'){ p=q; break; } g.enter(found,p.x,p.y,true); int before=g.save.money; g.update(Input(),false,1.f/600); CHECK(g.save.money==before+atoi(p.type.c_str())); CHECK(g.save.spawn==p.sid);
      Game h; h.init("romfs","test.sav"); CHECK(h.loadGame()); CHECK(h.save.money==g.save.money&&h.save.diamonds.count(p.sid)); bool again=false; for(auto& q:h.pickups) again|=q.sid==p.sid; CHECK(!again); CHECK(fabsf(h.hero.x-p.x)<0.1f); } }
  // every persistent field survives a round trip; a damaged file is rejected
  { Save a; a.bx=5; a.by=10; a.spawn=-77; a.houseBuilt=2; a.money=40; a.boomerang=true; a.normalKeys=1; a.blueKeys=2; a.scripts={"x"}; a.items={"y"}; a.signGates={1}; a.sliverGates={2}; a.keyGates={3}; a.switches={4}; a.beamers={5}; a.riddles={6}; a.signs={3}; a.visited={{5,10}}; CHECK(a.write("rt.sav")); Save b; CHECK(b.read("rt.sav"));
    CHECK(b.bx==5&&b.spawn==-77&&b.houseBuilt==2&&b.money==40&&b.boomerang&&b.blueKeys==2&&b.normalKeys==1&&b.scripts==a.scripts&&b.items==a.items&&b.riddles==a.riddles&&b.keyGates==a.keyGates&&b.signs==a.signs&&b.visited==a.visited);
    FILE* f=fopen("rt.sav","wb"); fputs("NUBS2\nP 1 30 0",f); fclose(f); CHECK(!b.read("rt.sav")); remove("rt.sav"); }
  // environment state: camera zoom, slow clouds, flower phases, particle cap, checkpoint state machine
  { CHECK(fabsf(EnvState::CAMERA_ZOOM-2.0f)<0.001f);
    EnvState ev; float c0=ev.clouds[0].x; std::vector<Deco> ds={{0,1,10,20,10*1.73f+20*0.61f},{0,2,12,20,12*1.73f+20*0.61f}};
    CHECK(fabsf(ev.flowerAngle(ds[0])-ev.flowerAngle(ds[1]))>0.001f); // different sway phases
    for(int i=0;i<60;i++) ev.step(1.f/60,ds,10,20,true,10,20);
    float cd=ev.clouds[0].x-c0; CHECK(cd>0.05f&&cd<1.0f); // very slow drift
    CHECK(ev.checkpointHeroAlpha(CP_UNACTIVATED)==0.0f); // no echo before activation
    ev.activateCheckpoint(12345,10,20); CHECK(ev.checkpointStateFor(12345)==CP_ACTIVATING);
    CHECK(ev.checkpointStateFor(99999)==CP_UNACTIVATED);
    for(int i=0;i<120;i++) ev.step(1.f/60,ds,10,20,true,10,20);
    CHECK(ev.checkpointStateFor(12345)==CP_ACTIVATED);
    CHECK(ev.checkpointHeroAlpha(CP_ACTIVATED)>0.2f&&ev.checkpointHeroAlpha(CP_ACTIVATED)<0.8f);
    ev.activateCheckpoint(12345,10,20); CHECK(ev.checkpointStateFor(12345)==CP_ACTIVATED); // no re-trigger
    ev.syncCheckpointFromSave(12345); CHECK(ev.checkpointStateFor(12345)==CP_ACTIVATED);
    for(int i=0;i<200;i++) ev.spawnParticle(PK_POLLEN,10,20,0,1,2,1.5f);
    CHECK(ev.activeParticleCount()==EnvState::MAX_PARTICLES); // strict pool cap
    ev.resetForSector(true,3); CHECK(!ev.isOutdoor()&&ev.activeParticleCount()==0); }
  remove("test.sav"); printf("%d de %d comprobaciones correctas\n",total-fails,total); return fails!=0; }
