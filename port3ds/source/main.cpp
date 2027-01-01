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
static C3D_Tex* texture(const std::string& name,int size,GPU_TEXCOLOR fmt=GPU_RGBA5551){
  auto it=cache.find(name);
  if(it==cache.end()){
    if(cache.size()>=12){ auto old=cache.end(); for(auto i=cache.begin();i!=cache.end();++i) if(i->first!="entities"&&i->first!="ui"&&i->second.used!=frame&&(old==cache.end()||i->second.used<old->second.used)) old=i;
      if(old!=cache.end()){ if(old->second.ok) C3D_TexDelete(&old->second.t); cache.erase(old);} }
    it=cache.emplace(name,Tex()).first; FILE* f=fopen(("romfs:/tex/"+name+".bin").c_str(),"rb");
    if(f){ Tex& x=it->second; if(C3D_TexInit(&x.t,size,size,fmt)){ x.ok=fread(x.t.data,1,x.t.size,f)==x.t.size; C3D_TexSetFilter(&x.t,GPU_NEAREST,GPU_NEAREST); C3D_TexFlush(&x.t); if(!x.ok) C3D_TexDelete(&x.t);} fclose(f);} }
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
// Lower-screen dialog following the approved mockup. Texture "ui": background, font cells, A button.
static void drawDialog(const Dialog& d,const std::map<char32_t,int>& glyphs){
  C3D_Tex* ui=texture("ui",512,GPU_RGBA8); if(!ui) return;
  const DialogLayout o=d.layout();
  auto part=[&](C3D_Tex* t,int size,int x,int y,int w,int h,float X,float Y,float depth,float sx,float sy,const C2D_ImageTint* tint){
    Tex3DS_SubTexture s={(u16)w,(u16)h,x/(float)size,1-y/(float)size,(x+w)/(float)size,1-(y+h)/(float)size};
    C2D_DrawImageAt(C2D_Image{t,&s},X,Y,depth,tint,sx,sy); };
  part(ui,512,0,0,320,240,0,0,0.1f,1,1,nullptr);
  const u32 box=C2D_Color32(255,255,255,204);
  // rounded corners from non-overlapping strips, so the transparency stays constant
  static const int inset[6]={5,3,2,1,1,0};
  for(int i=0;i<6;i++){ C2D_DrawRectSolid(o.boxX+inset[i],o.boxY+i,0.3f,o.boxW-2*inset[i],1,box);
    C2D_DrawRectSolid(o.boxX+inset[i],o.boxY+o.boxH-1-i,0.3f,o.boxW-2*inset[i],1,box); }
  C2D_DrawRectSolid(o.boxX,o.boxY+6,0.3f,o.boxW,o.boxH-12,box);
  if(o.scale) if(C3D_Tex* e=texture("entities",1024,GPU_RGBA8))
    part(e,1024,d.avatar.x,d.avatar.y,d.avatar.w,d.avatar.h,o.portraitX,o.portraitY,0.5f,d.right?-o.scale:o.scale,o.scale,nullptr);
  C2D_ImageTint black; C2D_PlainImageTint(&black,C2D_Color32(20,20,20,255),1.0f);
  int left=(int)d.shown;
  if(d.page<d.pages.size()) for(size_t l=0;l<d.pages[d.page].size();l++){ const std::u32string& line=d.pages[d.page][l];
    for(size_t i=0;i<line.size()&&left>0;i++,left--){ auto g=glyphs.find(line[i]); if(g==glyphs.end()) g=glyphs.find(U'?'); if(g==glyphs.end()) continue;
      part(ui,512,320+g->second%16*12,g->second/16*16,12,16,floorf(o.textX+i*Dialog::ADVANCE),o.textY-3+(float)l*Dialog::LINE_H,0.7f,1,1,&black); } }
  C2D_ImageTint alpha; C2D_AlphaImageTint(&alpha,d.ready()?1.0f:0.35f);
  part(ui,512,0,240,20,20,o.buttonX,o.buttonY,0.8f,1,1,&alpha);
}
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
  std::map<char32_t,int> glyphs; { FILE* f=fopen("romfs:/ui_font.txt","rb"); unsigned c; int i=0; while(f&&fscanf(f,"%u",&c)==1) glyphs[c]=i++; if(f) fclose(f); }
  Save probe; bool hasSave=probe.read(SAVE), title=true;
  Music music; Sounds sounds; bool audio=R_SUCCEEDED(ndspInit());
  if(audio){ for(const char* n:{"doorOpen","doorClose","houseFight","nubsKickedOutOfHouse","nubsKicked","wormInitialEmerge","wormCatch","houseBurning","notification"}) sounds.load(n); music.start("music"); }
  const float z=EnvState::CAMERA_ZOOM; // 2.0f: crisp 2x pixel scale (200x120 world px on 400x240 top screen)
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
    C2D_TargetClear(top,title?black:(g.env.isOutdoor()?C2D_Color32(112,163,189,255):C2D_Color32(18,18,24,255))); C2D_SceneBegin(top);
    if(title){ say("Nubs' Adventure",130,80,0.8f); say(hasSave?"A: continuar     Y: partida nueva":"A: partida nueva",hasSave?70:140,140,0.6f); }
    else {
      const Sector& s=g.sector(); Hero& hero=g.hero; float u=8*z, hw=200/u, hh=120/u;
      float cx=g.cam.ready?g.cam.x:g.camFixed?g.camX:hero.x, cy=g.cam.ready?g.cam.y:g.camFixed?g.camY:hero.y;
      cx=std::max(hw,std::min(cx,s.cols-hw)); cy=std::max(hh,std::min(cy,s.rows-hh));
      cx+=g.effects.ox/8; cy+=g.effects.oy/8; // hit and shake, after the sector clamp
      // Camera on a whole screen pixel: every layer rounds the same way, so nothing jitters against the rest.
      cx=floorf(cx*u+0.5f)/u; cy=floorf(cy*u+0.5f)/u;
      C3D_Tex* e=texture("entities",1024,GPU_RGBA8);
      auto subOf=[&](const Anim& a,int px)->Tex3DS_SubTexture{
        return {(u16)a.w,(u16)a.h,px/1024.f,1-a.y/1024.f,(px+a.w)/1024.f,1-(a.y+a.h)/1024.f};
      };
      auto drawRect=[&](const Anim& a,float x0,float y0,float w0,float h0,float depth,const C2D_ImageTint* tint=nullptr){
        Tex3DS_SubTexture sub=subOf(a,a.x);
        C2D_DrawParams p={{floorf(x0),floorf(y0),w0,h0},{0,0},depth,0.f};
        C2D_DrawImage(C2D_Image{e,&sub},&p,tint);
      };
      // Background sky, distant clouds, far mountains, mid clouds, near mountains (outdoor sectors only).
      if(e&&g.env.isOutdoor()){
        if(sprites.count("greenSkyFill")){
          drawRect(sprites["greenSkyFill"],0,0,400.f,240.f,0.02f);
        }
        auto drawClouds=[&](int minVar,int maxVar,float depth){
          static const char* cn[3]={"cloud01","cloud02","cloud03"};
          for(int i=0;i<EnvState::MAX_CLOUDS;i++){
            const Cloud& cl=g.env.clouds[i];
            if(cl.variant<minVar||cl.variant>maxVar) continue;
            auto it=sprites.find(cn[cl.variant]); if(it==sprites.end()) continue;
            const Anim& a=it->second;
            float px=fmodf(cl.x-cx*8*cl.parallax,Cloud::SPAN);
            if(px<0) px+=Cloud::SPAN;
            float sx=px-a.w*z;
            if(sx<=400&&sx+a.w*z>=0) drawRect(a,sx,cl.y,a.w*z,a.h*z,depth);
          }
        };
        auto drawHills=[&](const char* ridge,const char* fill,float pxMul,float baseY,float vertRange,float depthFill,float depthRidge){
          if(!sprites.count(ridge)) return;
          const Anim& r=sprites[ridge];
          float tw=r.w*z, th=r.h*z;
          float offX=fmodf(-cx*8*pxMul,tw); if(offX>0) offX-=tw;
          float normY=s.rows>0?std::max(0.f,std::min(1.f,cy/(float)s.rows)):0.5f;
          float yTop=floorf(baseY+(normY-0.5f)*vertRange);
          for(float x=offX;x<400.f;x+=tw){
            drawRect(r,x,yTop,tw,th,depthRidge);
          }
          if(sprites.count(fill)&&yTop+th<240.f){
            drawRect(sprites[fill],0,yTop+th-1.f,400.f,240.f-(yTop+th)+1.f,depthFill);
          }
        };
        drawClouds(2,2,0.04f); // farthest clouds behind upper hills
        drawHills("greenUpperHills","greenUpperHillFill",0.12f,84.f,24.f,0.05f,0.06f);
        drawClouds(0,1,0.08f); // nearer clouds between hill planes
        drawHills("greenLowerHills","greenLowerHillFill",0.24f,114.f,40.f,0.09f,0.10f);
      }
      // Block.finish shows only pixels 2..510 of each 512x512 block, so its top edge is 4 px above the tile grid.
      static const Tex3DS_SubTexture block={508,508,2/512.f,1-2/512.f,510/512.f,1-510/512.f};
      for(int li=0;li<2;li++){ const char* layer=li?"front":"back"; float bdepth=li?0.22f:0.20f;
        for(int i=0;i<s.w;i++) for(int j=0;j<s.h;j++){
          float X=200+(i*63-cx)*u, Y=120-((j+1)*63-cy)*u-4*z; if(X>400||Y>240||X+508*z<0||Y+508*z<0) continue;
          char n[32]; snprintf(n,sizeof n,"b%03d_%03d_%s",s.x+i,s.y+j,layer); C3D_Tex* tx=texture(n,512);
          if(tx) C2D_DrawImageAt(C2D_Image{tx,&block},floorf(X),floorf(Y),bdepth,nullptr,z,z); } }
      if(e){
        auto draw=[&](const Anim& a,int px,float X,float Y,float depth,bool flip,const C2D_ImageTint* tint=nullptr){
          Tex3DS_SubTexture sub=subOf(a,px);
          C2D_DrawImageAt(C2D_Image{e,&sub},floorf(X),floorf(Y),depth,tint,flip?-z:z,z); };
        // Ambient ground particles (pollen) and chimney smoke behind terrain decoration.
        for(int i=0;i<EnvState::MAX_PARTICLES;i++){
          const EnvParticle& pt=g.env.particles[i];
          if(!pt.active||pt.kind==PK_CHECKPOINT) continue;
          float sx=200+(pt.x-cx)*u, sy=120-(pt.y-cy)*u;
          if(sx<-16||sx>416||sy<-16||sy>256) continue;
          float al=EnvState::particleAlpha(pt); if(al<=0.01f) continue;
          u8 ab=(u8)(255*std::min(1.f,al));
          C2D_ImageTint tint;
          if(pt.kind==PK_POLLEN&&sprites.count("simpleParticle")){
            C2D_PlainImageTint(&tint,C2D_Color32(187,194,142,ab),1.0f);
            float sz=std::max(1.f,pt.size*z);
            drawRect(sprites["simpleParticle"],sx-sz/2,sy-sz/2,sz,sz,0.25f,&tint);
          } else if(pt.kind==PK_HOPPER&&sprites.count("simpleParticle")){
            C2D_PlainImageTint(&tint,C2D_Color32(114,114,105,ab),1.0f);
            float sz=std::max(1.f,pt.size*z);
            drawRect(sprites["simpleParticle"],sx-sz/2,sy-sz/2,sz,sz,0.25f,&tint);
          } else if(pt.kind==PK_DUST&&sprites.count("simpleParticle")){
            C2D_PlainImageTint(&tint,C2D_Color32(47,43,25,ab),1.0f);
            float sz=std::max(1.f,pt.size*z);
            drawRect(sprites["simpleParticle"],sx-sz/2,sy-sz/2,sz,sz,0.27f,&tint);
          } else if(pt.kind==PK_SMOKE&&sprites.count("smokeParticle1")){
            C2D_PlainImageTint(&tint,C2D_Color32(151,151,151,ab),1.0f);
            float sz=pt.size*z;
            drawRect(sprites["smokeParticle1"],sx-sz/2,sy-sz/2,sz,sz,0.26f,&tint);
          }
        }
        // Stones and animated flowers from e.xml (FlowerData / StoneData).
        static const char* flNames[7]={"flower1","flower2","flower3","flower4","flower5","flower6","flower7"};
        static const char* stNames[3]={"stone1","stone2","stone3"};
        for(auto& d:g.decos){
          float sx=200+(d.x-cx)*u, sy=120-(d.y-cy)*u;
          if(sx<-24||sx>424||sy<-24||sy>264) continue;
          if(d.kind==1){
            int idx=std::max(0,std::min(2,d.index)); auto it=sprites.find(stNames[idx]); if(it==sprites.end()) continue;
            const Anim& a=it->second;
            draw(a,a.x,sx-a.w*z/2,sy-a.h*z,0.28f,false);
          } else {
            int idx=std::max(0,std::min(6,d.index)); auto it=sprites.find(flNames[idx]); if(it==sprites.end()) continue;
            const Anim& a=it->second;
            Tex3DS_SubTexture sub=subOf(a,a.x);
            float W=a.w*z, H=a.h*z;
            C2D_DrawParams p={{floorf(sx),floorf(sy),W,H},{W/2.f,H},0.32f,g.env.flowerAngle(d)};
            C2D_DrawImage(C2D_Image{e,&sub},&p,nullptr);
          }
        }
        // Checkpoints: base pad, soft RGBA8 glow, and translucent hero echo driven by state machine.
        for(auto& sp:g.spawns){
          if(!g.isCheckpoint(sp.sid)) continue;
          float sx=200+(sp.x-cx)*u, sy=120-((sp.y-0.89f)-cy)*u;
          if(sx<-60||sx>460||sy<-60||sy>300) continue;
          CheckpointState st=g.env.checkpointStateFor(sp.sid);
          if(sprites.count("checkpointBase")){
            const Anim& a=sprites["checkpointBase"];
            draw(a,a.x,sx-a.w*z/2,sy-a.h*z/2,0.35f,false);
          }
          if(sprites.count("lightCheckpoint")){
            const Anim& a=sprites["lightCheckpoint"];
            C2D_ImageTint tint; C2D_AlphaImageTint(&tint,g.env.checkpointGlowAlpha(st));
            float W=a.w*z, H=a.h*z;
            drawRect(a,sx-W/2,sy-H*0.62f,W,H,0.36f,&tint);
          }
          float hAlpha=g.env.checkpointHeroAlpha(st);
          if(hAlpha>0.01f&&anims.count("heroIdle")){
            const Anim& a=anims["heroIdle"];
            int f=((int)(g.env.time/a.t))%std::max(1,a.n);
            C2D_ImageTint tint; C2D_AlphaImageTint(&tint,hAlpha);
            draw(a,a.x+a.w*f,sx-a.w*z/2,sy-a.h*z,0.38f,!sp.right,&tint);
          }
        }
        // Checkpoint glow motes.
        if(sprites.count("glowParticle1")){
          const Anim& gp=sprites["glowParticle1"];
          for(int i=0;i<EnvState::MAX_PARTICLES;i++){
            const EnvParticle& pt=g.env.particles[i];
            if(!pt.active||pt.kind!=PK_CHECKPOINT) continue;
            float sx=200+(pt.x-cx)*u, sy=120-(pt.y-cy)*u;
            if(sx<-16||sx>416||sy<-16||sy>256) continue;
            float al=EnvState::particleAlpha(pt); if(al<=0.01f) continue;
            C2D_ImageTint tint; C2D_PlainImageTint(&tint,C2D_Color32(255,250,220,(u8)(255*std::min(1.f,al))),1.0f);
            float sz=pt.size*z;
            drawRect(gp,sx-sz/2,sy-sz/2,sz,sz,0.39f,&tint);
          }
        }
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
      if(g.tipTime>0&&!g.tip.empty()) say(g.tip=="move"?"Cruceta: moverse":g.tip=="jump"?"A: saltar":g.tip=="interact"?"B: interactuar (pendiente)":"Mapa (pantalla inferior)",20,30,0.55f);
      if(hero.dead) say("A: reaparecer",150,100,0.6f);
      if(!g.notice.empty()){ say(g.notice,20,200,0.5f); noticeTime+=dt; if(noticeTime>3){ g.notice=""; noticeTime=0; } }
    }
    C2D_TargetClear(bot,C2D_Color32(20,20,30,255)); C2D_SceneBegin(bot);
    if(!title&&g.talking) drawDialog(g.dlg,glyphs);
    else {
    if(!title){
      const Sector& s=g.sector(); bool follow=g.hidden&&g.cam.ready; float ox=s.x*63+(follow?g.cam.x:g.hero.x), oy=s.y*63+(follow?g.cam.y:g.hero.y); const float k=36.f/63;
      for(auto& q:g.sectors){ if(!g.save.visited.count({q.x,q.y})) continue; float X=160+(q.x*63-ox)*k, Y=120-((q.y+q.h)*63-oy)*k;
        C2D_DrawRectSolid(X+1,Y+1,0.1f,q.w*36-2,q.h*36-2,q.x==s.x&&q.y==s.y?C2D_Color32(90,170,80,255):C2D_Color32(60,100,60,255)); }
      C2D_DrawRectSolid(158,118,0.5f,5,5,white);
      char info[96]; snprintf(info,sizeof info,"%.1f ms  %s  diamantes %d",ms,s.name.c_str(),g.save.money); say(info,6,4,0.45f);
      say(g.script.active&&g.script.canSkip?"START: saltar escena":"Guardado automático",6,196,0.45f);
    }
    say("L música   SELECT salir",6,218,0.4f);
    }
    C3D_FrameEnd(0);
  }
  if(music.v){ stb_vorbis_close(music.v); } ndspExit(); sounds.release(); if(music.mem) linearFree(music.mem);
  for(auto& c:cache) if(c.second.ok) C3D_TexDelete(&c.second.t);
  C2D_TextBufDelete(buf); C2D_Fini(); C3D_Fini(); romfsExit(); gfxExit(); return 0;
}
