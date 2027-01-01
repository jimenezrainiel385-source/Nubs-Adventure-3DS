// Lower-screen dialog: pagination, reveal state and layout. No 3DS code (tested on PC).
// Behaviour from hud/Dialog.java: 'Name: "text"', one character per frame, a press while revealing
// completes the text, a press on complete text advances. Layout measured on MKP_Pantalla_Dialogos.png.
#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

struct AvatarRegion { int x=0,y=0,w=0,h=0; };
struct DialogLayout {
  int boxX=0,boxY=0,boxW=0,boxH=0,textX=0,textY=0,buttonX=0,buttonY=0;
  int portraitX=0,portraitY=0,scale=0; // scale 0: no portrait
};

inline std::u32string decodeUtf8(const std::string& s){
  std::u32string out;
  for(size_t i=0;i<s.size();){
    unsigned char c=s[i]; int n=c<0x80?0:(c>>5)==6?1:(c>>4)==14?2:3; char32_t v=n==0?c:c&(0x3f>>n);
    for(int k=1;k<=n&&i+k<s.size();k++) v=(v<<6)|(s[i+k]&0x3f);
    out+=v; i+=n+1;
  }
  return out;
}

struct Dialog {
  static constexpr float ADVANCE=32.f/3,REVEAL=60; static constexpr int LINES=4,LINE_H=21;
  std::vector<std::vector<std::u32string>> pages; size_t page=0; float shown=0; bool finished=false,right=false;
  AvatarRegion avatar;

  int scale()const{ return avatar.w>0&&avatar.h>0?std::max(1,std::min({14,112/avatar.w,270/avatar.h})):0; }
  int textStart()const{ if(!scale()) return 21; return right?21:std::max(118,10+avatar.w*scale()+8); }
  int textEnd()const{ if(!scale()) return 299; return right?std::min(203,310-avatar.w*scale()-4):303; }
  int columns()const{ return std::max(1,(int)((textEnd()-textStart())/ADVANCE)); }

  void open(const std::string& speaker,const std::string& text,AvatarRegion a,bool avatarRight){
    avatar=a; right=avatarRight; pages.clear(); page=0; shown=0; finished=false;
    std::u32string full=decodeUtf8(speaker.empty()||speaker=="-"?text:speaker+": \""+text+"\"");
    std::replace(full.begin(),full.begin()+std::min(full.size(),speaker.size()),U'_',U' ');
    std::vector<std::u32string> lines; size_t width=columns(),i=0;
    while(i<full.size()){
      while(i<full.size()&&full[i]==U' ') i++;
      if(i>=full.size()) break;
      size_t end=std::min(full.size(),i+width);
      if(end<full.size()&&full[end]!=U' '){ size_t sp=full.rfind(U' ',end); if(sp!=std::u32string::npos&&sp>i) end=sp; }
      lines.push_back(full.substr(i,end-i)); i=end;
    }
    if(lines.empty()) lines.push_back(U"");
    for(size_t k=0;k<lines.size();k+=LINES) pages.emplace_back(lines.begin()+k,lines.begin()+std::min(lines.size(),k+LINES));
  }
  size_t length()const{ size_t n=0; if(page<pages.size()) for(auto& l:pages[page]) n+=l.size(); return n; }
  bool ready()const{ return shown>=length(); } // state of the A indicator
  void update(float dt,bool press){
    if(finished) return;
    if(!ready()){ shown=press?(float)length():std::min((float)length(),shown+dt*REVEAL); return; }
    if(!press) return;
    if(page+1<pages.size()){ page++; shown=0; } else finished=true;
  }
  DialogLayout layout()const{
    DialogLayout o; if(page>=pages.size()) return o;
    size_t longest=0; for(auto& l:pages[page]) longest=std::max(longest,l.size());
    int textW=(int)std::ceil(longest*ADVANCE), s=scale();
    int before=!s?12:right?12:textStart()-95, after=!s?12:right?23:12;
    o.boxW=std::max(120,before+textW+after);
    o.boxH=53+LINE_H*((int)pages[page].size()-1); o.boxY=232-o.boxH;
    o.boxX=!s?160-o.boxW/2:right?9:95;
    o.textX=o.boxX+before; o.textY=o.boxY+19;
    o.scale=s;
    if(s){ o.portraitX=right?310-avatar.w*s:10; o.portraitY=274-avatar.h*s; }
    int edge=o.boxX+o.boxW; if(s&&right) edge=std::min(edge,o.portraitX);
    o.buttonX=edge-28; o.buttonY=o.boxY+o.boxH-24;
    return o;
  }
};
