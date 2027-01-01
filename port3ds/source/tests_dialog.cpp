// PC tests for the lower-screen dialog, over every real line of the converted scripts.
// Run from port3ds after convert.py:  g++ -std=gnu++17 source/tests_dialog.cpp -o tests_dialog
#include <dirent.h>
#include <set>
#include "game.hpp"
static int fails=0,total=0;
#define CHECK(c) do{ total++; if(!(c)){ fails++; printf("FALLA linea %d: %s\n",__LINE__,#c); } }while(0)
static bool fits(const Dialog& d){
  DialogLayout o=d.layout(); int last=o.textX;
  for(auto& l:d.pages[d.page]) last=std::max(last,o.textX+(int)(l.size()*Dialog::ADVANCE));
  bool ok=o.boxX>=0&&o.boxY>=0&&o.boxX+o.boxW<=320&&o.boxY+o.boxH<=240&&last<=o.boxX+o.boxW&&o.buttonX>=o.boxX&&o.buttonX+20<=320&&o.buttonY+20<=240;
  if(o.scale){ int w=d.avatar.w*o.scale; ok=ok&&o.portraitX>=0&&o.portraitX+w<=320&&o.portraitY>=0&&(d.right?last<=o.portraitX:o.textX>=o.portraitX+w); }
  return ok;
}
int main(){
  Game g; CHECK(g.init("romfs","t.sav")); CHECK(!g.avatars.empty()&&!g.text.empty());
  AvatarRegion a=g.avatars["avatarWiley"];
  Dialog d; d.open("Wiley","OK, let's do this!",a,false);
  CHECK(d.pages.size()==1&&d.pages[0].size()==2); // the wrap shown in the mockup
  { DialogLayout o=d.layout(); CHECK(o.scale==14&&o.portraitX==10&&o.portraitY==64); CHECK(o.boxX==95&&o.boxY==158&&o.boxH==74&&abs(o.boxW-216)<=2); }
  // indicator disabled while revealing; a press completes the text without advancing
  CHECK(!d.ready()); d.update(1.f/60,false); CHECK(!d.ready()); d.update(1.f/60,true); CHECK(d.ready()&&!d.finished);
  d.update(1.f/60,false); CHECK(!d.finished); d.update(1.f/60,true); CHECK(d.finished);
  // long text is paged, never shrunk
  std::string lng; for(int i=0;i<40;i++) lng+="palabra ";
  d.open("Marv",lng,g.avatars["avatarMarv"],true); CHECK(d.pages.size()>1);
  { size_t n=0; while(!d.finished&&n++<50){ CHECK(fits(d)); d.update(1,false); CHECK(d.ready()); d.update(0,true); } CHECK(d.finished&&n==d.pages.size()); }
  d.open("-","\xc2\xbf" "Qu\xc3\xa9? \xc2\xa1" "A\xc3\xb1o!",AvatarRegion(),false); CHECK(d.pages[0][0]==U"\u00bfQu\u00e9? \u00a1" U"A\u00f1o!"&&d.layout().scale==0&&fits(d));
  d.open("X",std::string(90,'a'),a,false); CHECK(fits(d));
  // every dialog command of every script: data preserved and nothing overflows
  std::set<unsigned> glyphs; { FILE* f=fopen("romfs/ui_font.txt","rb"); unsigned c; while(f&&fscanf(f,"%u",&c)==1) glyphs.insert(c); if(f) fclose(f); }
  int lines=0,left=0,rightSide=0,none=0; DIR* dir=opendir("romfs/scripts"); CHECK(dir!=nullptr);
  while(dirent* e=dir?readdir(dir):nullptr){
    FILE* f=fopen((std::string("romfs/scripts/")+e->d_name).c_str(),"rb"); char l[256];
    while(f&&fgets(l,sizeof l,f)){
      char id[64],who[64],av[64]; float t; int side;
      if(sscanf(l,"dialog %63s %63s %f %63s %d",id,who,&t,av,&side)!=5) continue;
      lines++; CHECK(g.text.count(id)); AvatarRegion r=g.avatars.count(av)?g.avatars[av]:AvatarRegion();
      (!r.w?none:side?rightSide:left)++;
      d.open(who,g.text[id],r,side!=0);
      for(d.page=0;d.page<d.pages.size();d.page++){ CHECK(fits(d)); for(auto& s:d.pages[d.page]) for(char32_t c:s) CHECK(glyphs.count(c)); }
    }
    if(f) fclose(f);
  }
  if(dir) closedir(dir);
  CHECK(lines>0&&left>0&&rightSide>0);
  printf("%d intervenciones (%d izquierda, %d derecha, %d sin retrato)\n%d de %d comprobaciones correctas\n",lines,left,rightSide,none,total-fails,total);
  return fails!=0;
}
