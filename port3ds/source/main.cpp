#include <3ds.h>
#include <citro2d.h>
#include <map>
#include <list>
#include <sys/stat.h>
#include "game.hpp"
#define STB_VORBIS_HEADER_ONLY
extern "C" {
#include "stb_vorbis.c"
}
static const char* SAVE="sdmc:/3ds/nubs/inc1.sav";
struct Tex { C3D_Tex t; bool ok=false; unsigned used=0; };
static std::map<std::string,Tex> cache; static unsigned frame=0;
static C3D_Tex* texture(const std::string& name,int size){
  auto it=cache.find(name);
  if(it==cache.end()){
    if(cache.size()>=12){ auto old=cache.end(); for(auto i=cache.begin();i!=cache.end();++i) if(i->first!="entities"&&i->second.used!=frame&&(old==cache.end()||i->second.used<old->second.used)) old=i;
      if(old!=cache.end()){ if(old->second.ok) C3D_TexDelete(&old->second.t); cache.erase(old);} }
    it=cache.emplace(name,Tex()).first; FILE* f=fopen(("romfs:/tex/"+name+".bin").c_str(),"rb");
    if(f){ Tex& x=it->second; if(C3D_TexInit(&x.t,size,size,GPU_RGBA5551)){ x.ok=fread(x.t.data,1,x.t.size,f)==x.t.size; C3D_TexSetFilter(&x.t,GPU_NEAREST,GPU_NEAREST); C3D_TexFlush(&x.t); if(!x.ok) C3D_TexDelete(&x.t);} fclose(f);} }
  it->second.used=frame; return it->second.ok?&it->second.t:nullptr; }
struct Anim { int x,y,w,h,n; float t; bool repeat; };
// Music: decoded in the main loop. Cost on Old 3DS not yet measured (L toggles it). ndspInit is done in main.
struct Music { stb_vorbis* v=nullptr; ndspWaveBuf wb[3]={}; s16* mem=nullptr; int ch=2; bool on=false,paused=false; std::string name; static const int N=8192;
  void start(const std::string& n){ name=n; on=false; ndspChnWaveBufClear(0); if(v){ stb_vorbis_close(v); v=nullptr; }
    int err; v=stb_vorbis_open_filename(("romfs:/"+n+".ogg").c_str(),&err,nullptr); if(!v) return; auto i=stb_vorbis_get_info(v); ch=i.channels>1?2:1;
    if(!mem) mem=(s16*)linearAlloc(3*N*2*2); if(!mem) return; ndspChnSetRate(0,i.sample_rate); ndspChnSetFormat(0,ch==2?NDSP_FORMAT_STEREO_PCM16:NDSP_FORMAT_MONO_PCM16);
    for(int k=0;k<3;k++){ wb[k]={}; wb[k].data_vaddr=mem+k*N*ch; wb[k].status=NDSP_WBUF_DONE; } on=true; }
  void update(){ if(!on||paused) return; for(auto& b:wb) if(b.status==NDSP_WBUF_DONE){ int n=stb_vorbis_get_samples_short_interleaved(v,ch,b.data_pcm16,N*ch); if(n==0){stb_vorbis_seek_start(v);continue;} b.nsamples=n; DSP_FlushDataCache(b.data_pcm16,n*ch*2); ndspChnWaveBufAdd(0,&b);} } };
// Sound effects: decoded once into linear memory, played on channels 1..6 in turn.
struct Sounds { struct Clip { s16* data=nullptr; int n=0,ch=1,rate=44100; }; std::map<std::string,Clip> clips; ndspWaveBuf wb[6]={}; int next=0;
  void load(const char* name){ int ch=0,rate=0; short* out=nullptr; int n=stb_vorbis_decode_filename((std::string("romfs:/sfx/")+name+".ogg").c_str(),&ch,&rate,&out);
    if(n<=0) return; Clip c; c.n=n; c.ch=ch; c.rate=rate; if(ch<=2) c.data=(s16*)linearAlloc(n*ch*2); if(c.data){ memcpy(c.data,out,n*ch*2); DSP_FlushDataCache(c.data,n*ch*2); clips[name]=c; } free(out); }
  void play(const Sfx& s){ auto it=clips.find(s.name); if(it==clips.end()) return; const Clip& c=it->second; int k=next; next=(next+1)%6;
    ndspChnWaveBufClear(k+1); ndspChnSetRate(k+1,c.rate); ndspChnSetFormat(k+1,c.ch==2?NDSP_FORMAT_STEREO_PCM16:NDSP_FORMAT_MONO_PCM16);
    float mix[12]={s.volume,s.volume}; ndspChnSetMix(k+1,mix); wb[k]={}; wb[k].data_vaddr=c.data; wb[k].nsamples=c.n; ndspChnWaveBufAdd(k+1,&wb[k]); }
  void release(){ for(auto& c:clips) linearFree(c.second.data); clips.clear(); } };
int main(){
  gfxInitDefault(); romfsInit(); C3D_Init(C3D_DEFAULT_CMDBUF_SIZE); C2D_Init(C2D_DEFAULT_MAX_OBJECTS); C2D_Prepare();
  C3D_RenderTarget* top=C2D_CreateScreenTarget(GFX_TOP,GFX_LEFT); C3D_RenderTarget* bot=C2D_CreateScreenTarget(GFX_BOTTOM,GFX_LEFT);
  C2D_TextBuf buf=C2D_TextBufNew(1024);
  mkdir("sdmc:/3ds",0777); mkdir("sdmc:/3ds/nubs",0777);
  static Game g; bool ok=g.init("romfs:",SAVE);
  std::map<std::string,Anim> anims; { FILE* f=fopen("romfs:/anims.txt","rb"); Anim a; char n[64]; int rep; while(f&&fscanf(f,"%63s %d %d %d %d %d %f %d",n,&a.x,&a.y,&a.w,&a.h,&a.n,&a.t,&rep)==8){ a.repeat=rep; anims[n]=a; } if(f) fclose(f); }
  std::map<std::string,Anim> sprites; { FILE* f=fopen("romfs:/sprites.txt","rb"); Anim a={}; char n[64]; while(f&&fscanf(f,"%63s %d %d %d %d",n,&a.x,&a.y,&a.w,&a.h)==5) sprites[n]=a; if(f) fclose(f); }
  std::map<std::string,std::string> text; { FILE* f=fopen("romfs:/text_es.txt","rb"); static char l[1024]; while(f&&fgets(l,sizeof l,f)){ l[strcspn(l,"\r\n")]=0; char* s=strchr(l,'\t'); if(s){ *s=0; text[l]=s+1; } } if(f) fclose(f); }
  if(!ok||!anims.count("heroIdle")){ consoleInit(GFX_BOTTOM,nullptr); printf("Faltan datos en romfs. SELECT sale."); while(aptMainLoop()){ hidScanInput(); if(hidKeysDown()&KEY_SELECT) break; gspWaitForVBlank(); } gfxExit(); return 1; }
  Save probe; bool hasSave=probe.read(SAVE), title=true;
  Music music; Sounds sounds; bool audio=R_SUCCEEDED(ndspInit());
  if(audio){ for(const char* n:{"doorOpen","doorClose","houseFight","nubsKickedOutOfHouse","nubsKicked","wormInitialEmerge","wormCatch","notification"}) sounds.load(n); music.start("music"); }
  const float z=1.5f; // fixed: the original shows 267x160 world px on a 800x480 screen (same 5:3 as 400x240)
  float bars=0,animTime=0,ms=0,noticeTime=0; std::string lastAnim; u64 last=svcGetSystemTick();
  while(aptMainLoop()){
    hidScanInput(); u32 d=hidKeysDown(),h=hidKeysHeld(); if(d&KEY_SELECT) break; frame++;
    u64 now=svcGetSystemTick(); float dt=(now-last)/(float)SYSCLOCK_ARM11; last=now; ms=dt*1000; dt=std::min(dt,1.f/30);
    if((d&KEY_L)&&music.v){ music.paused=!music.paused; ndspChnSetPaused(0,music.paused); }
    if(title){
      if((d&KEY_A)&&hasSave&&g.loadGame()) title=false;
      else if((d&KEY_Y)||((d&KEY_A)&&!hasSave)){ g.newGame(); title=false; }
    } else {
      if(d&KEY_START) g.skip();
      Input in; in.left=h&KEY_LEFT; in.right=h&KEY_RIGHT; in.jump=h&KEY_A;
      g.update(in,d&KEY_A,dt);
    }
    if(audio){
      for(auto& s:g.effects.sounds) sounds.play(s);
      std::string wanted=g.effects.music.empty()?"music":g.effects.music; if(wanted!=music.name) music.start(wanted);
      music.update();
    }
    g.effects.sounds.clear();
    animTime+=dt; bars=std::min(1.f,std::max(0.f,bars+(g.letterbox?dt:-dt)));
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TextBufClear(buf);
    u32 white=C2D_Color32(255,255,255,255), black=C2D_Color32(0,0,0,255);
    auto say=[&](const std::string& str,float x,float y,float sc){ C2D_Text tx; C2D_TextParse(&tx,buf,str.c_str()); C2D_TextOptimize(&tx); C2D_DrawText(&tx,C2D_WithColor|C2D_WordWrap,x,y,0.95f,sc,sc,white,370.f); };
    C2D_TargetClear(top,title?black:C2D_Color32(120,170,220,255)); C2D_SceneBegin(top);
    if(title){ say("Nubs' Adventure",130,80,0.8f); say(hasSave?"A: continuar     Y: partida nueva":"A: partida nueva",hasSave?70:140,140,0.6f); }
    else {
      const Sector& s=g.sector(); Hero& hero=g.hero; float u=8*z, hw=200/u, hh=120/u;
      float cx=g.camFixed?g.camX:hero.x, cy=g.camFixed?g.camY:hero.y;
      cx=std::max(hw,std::min(cx,s.cols-hw)); cy=std::max(hh,std::min(cy,s.rows-hh));
      cx+=g.effects.ox/8; cy+=g.effects.oy/8; // hit and shake, after the sector clamp
      // Camera on a whole screen pixel: every layer rounds the same way, so nothing jitters against the rest.
      cx=floorf(cx*u+0.5f)/u; cy=floorf(cy*u+0.5f)/u;
      // Block.finish shows only pixels 2..510 of each 512x512 block, so its top edge is 4 px above the tile grid.
      static const Tex3DS_SubTexture block={508,508,2/512.f,1-2/512.f,510/512.f,1-510/512.f};
      for(const char* layer:{"back","front"}) for(int i=0;i<s.w;i++) for(int j=0;j<s.h;j++){
        float X=200+(i*63-cx)*u, Y=120-((j+1)*63-cy)*u-4*z; if(X>400||Y>240||X+508*z<0||Y+508*z<0) continue;
        char n[32]; snprintf(n,sizeof n,"b%03d_%03d_%s",s.x+i,s.y+j,layer); C3D_Tex* tx=texture(n,512);
        if(tx) C2D_DrawImageAt(C2D_Image{tx,&block},floorf(X),floorf(Y),0.2f,nullptr,z,z); }
      if(C3D_Tex* e=texture("entities",1024)){
        auto draw=[&](const Anim& a,int px,float X,float Y,float depth,bool flip){
          Tex3DS_SubTexture sub={(u16)a.w,(u16)a.h,px/1024.f,1-a.y/1024.f,(px+a.w)/1024.f,1-(a.y+a.h)/1024.f};
          C2D_DrawImageAt(C2D_Image{e,&sub},floorf(X),floorf(Y),depth,nullptr,flip?-z:z,z); };
        for(auto& p:g.pickups){ const char* n=p.kind=='K'?"key":p.kind=='D'?(p.type=="1"?"diamondGreen":p.type=="2"?"diamondBlue":p.type=="5"?"diamondYellow":"diamondRed"):nullptr;
          if(n&&sprites.count(n)){ const Anim& a=sprites[n]; draw(a,a.x,200+(p.x-cx)*u-a.w*z/2,120-(p.y-cy)*u-a.h*z/2,0.4f,false); } }
        // Scene actors: centred on their position; characters 8.6 px higher. The house front layer goes over the hero.
        auto actor=[&](const Actor& q,float depth){ auto it=anims.find(q.name()); if(q.hidden||it==anims.end()) return; const Anim& a=it->second;
          int f=(int)(q.t/a.t); f=a.repeat?f%a.n:std::min(f,a.n-1); float lift=q.walker?8.6f*z:0;
          draw(a,a.x+a.w*f,200+(q.body.x-cx)*u-a.w*z/2,120-(q.body.y-cy)*u-lift-a.h*z/2,depth,q.flipped()); };
        for(auto& q:g.actors) if(!q.front) actor(q,q.walker?0.45f:0.3f);
        std::string name=g.anim; if(name.empty()||!anims.count(name)) name=hero.anim();
        if(name!=lastAnim){ lastAnim=name; animTime=0; }
        // As in the original, "hide" affects only the normal state: a scripted animation or move is always drawn,
        // centred 8.6 px above the body and not mirrored.
        bool scripted=!g.anim.empty()||g.freeMove;
        if((!g.hidden||scripted)&&anims.count(name)){ const Anim& a=anims[name]; int f=(int)(animTime/a.t); f=a.repeat?f%a.n:std::min(f,a.n-1);
          float Y=scripted?120-(hero.y-cy)*u-8.6f*z-a.h*z/2:120-(hero.y-Hero::H/2-cy)*u-a.h*z;
          draw(a,a.x+a.w*f,200+(hero.x-cx)*u-a.w*z/2,Y,0.5f,!scripted&&!hero.right); }
        for(auto& q:g.actors) if(q.front) actor(q,0.55f);
        // Exclamation mark one tile above its owner.
        const char* mk=g.effects.markQuestion?"questionMark":"exclamationMark";
        if(g.effects.markT>=0&&sprites.count(mk)){ const Anim& a=sprites[mk]; float sc=g.effects.markScale(), mx=hero.x, my=hero.y;
          if(Actor* q=findActor(g.actors,g.effects.markSid)){ mx=q->body.x; my=q->body.y; }
          if(sc>0){ Tex3DS_SubTexture sub={(u16)a.w,(u16)a.h,a.x/1024.f,1-a.y/1024.f,(a.x+a.w)/1024.f,1-(a.y+a.h)/1024.f};
            float W=a.w*sc*z, H=a.h*sc*z; C2D_DrawImageAt(C2D_Image{e,&sub},floorf(200+(mx-cx)*u-W/2),floorf(120-(my+1-cy)*u-H*1.5f),0.58f,nullptr,sc*z,sc*z); } }
      }
      if(g.fade>0) C2D_DrawRectSolid(0,0,0.6f,400,240,C2D_Color32(0,0,0,(u8)(255*std::min(1.f,g.fade))));
      if(bars>0){ C2D_DrawRectSolid(0,0,0.7f,400,24*bars,black); C2D_DrawRectSolid(0,240-24*bars,0.7f,400,24*bars,black); }
      if(g.talking){ C2D_DrawRectSolid(10,150,0.8f,380,80,C2D_Color32(20,20,30,235)); auto it=text.find(g.dialogId); say(g.speaker+": "+(it==text.end()?g.dialogId:it->second),18,156,0.5f); }
      if(g.tipTime>0&&!g.tip.empty()) say(g.tip=="move"?"Cruceta: moverse":g.tip=="jump"?"A: saltar":g.tip=="interact"?"B: interactuar (pendiente)":"Mapa (pantalla inferior)",20,30,0.55f);
      if(hero.dead) say("A: reaparecer",150,100,0.6f);
      if(!g.notice.empty()){ say(g.notice,20,200,0.5f); noticeTime+=dt; if(noticeTime>3){ g.notice=""; noticeTime=0; } }
    }
    C2D_TargetClear(bot,C2D_Color32(20,20,30,255)); C2D_SceneBegin(bot);
    if(!title){
      const Sector& s=g.sector(); float ox=s.x*63+g.hero.x, oy=s.y*63+g.hero.y; const float k=36.f/63;
      for(auto& q:g.sectors){ if(!g.save.visited.count({q.x,q.y})) continue; float X=160+(q.x*63-ox)*k, Y=120-((q.y+q.h)*63-oy)*k;
        C2D_DrawRectSolid(X+1,Y+1,0.1f,q.w*36-2,q.h*36-2,q.x==s.x&&q.y==s.y?C2D_Color32(90,170,80,255):C2D_Color32(60,100,60,255)); }
      C2D_DrawRectSolid(158,118,0.5f,5,5,white);
      char info[96]; snprintf(info,sizeof info,"%.1f ms  %s  diamantes %d",ms,s.name.c_str(),g.save.money); say(info,6,4,0.45f);
      say(g.script.active&&g.script.canSkip?"START: saltar escena":"Guardado automático",6,196,0.45f);
    }
    say("L música   SELECT salir",6,218,0.4f);
    C3D_FrameEnd(0);
  }
  if(music.v){ stb_vorbis_close(music.v); } ndspExit(); sounds.release(); if(music.mem) linearFree(music.mem);
  for(auto& c:cache) if(c.second.ok) C3D_TexDelete(&c.second.t);
  C2D_TextBufDelete(buf); C2D_Fini(); C3D_Fini(); romfsExit(); gfxExit(); return 0;
}
