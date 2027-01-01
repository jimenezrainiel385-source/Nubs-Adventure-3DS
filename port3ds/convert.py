"""Original data -> romfs for the prototype. Usage: python convert.py <folder with assets> <romfs>"""
import sys,os,zlib,struct,array,glob,re,shutil,xml.etree.ElementTree as ET
from PIL import Image
A,O=sys.argv[1],sys.argv[2]; os.makedirs(O+'/tex',exist_ok=True); os.makedirs(O+'/scripts',exist_ok=True)
MORTON=[(x&1)|((y&1)<<1)|((x&2)<<1)|((y&2)<<2)|((x&4)<<2)|((y&4)<<3) for y in range(8) for x in range(8)]
def tex(im,path):  # RGBA5551, 8x8 Morton tiles
    w,h=im.size; px=im.convert('RGBA').tobytes(); out=array.array('H',bytes(w*h*2))
    for y in range(h):
        for x in range(w):
            r,g,b,a=px[(y*w+x)*4:(y*w+x)*4+4]
            out[((y>>3)*(w>>3)+(x>>3))*64+MORTON[(y&7)*8+(x&7)]]=(r>>3)<<11|(g>>3)<<6|(b>>3)<<1|(a>=128)
    open(path,'wb').write(out.tobytes())
def tex_rgba8(im,path):  # RGBA8, 8x8 Morton tiles (PICA200 little-endian u32: 0xRRGGBBAA -> bytes A,B,G,R)
    w,h=im.size; px=im.convert('RGBA').tobytes(); out=array.array('I',bytes(w*h*4))
    for y in range(h):
        for x in range(w):
            r,g,b,a=px[(y*w+x)*4:(y*w+x)*4+4]
            out[((y>>3)*(w>>3)+(x>>3))*64+MORTON[(y&7)*8+(x&7)]]=(r<<24)|(g<<16)|(b<<8)|a
    open(path,'wb').write(out.tobytes())
def cim(p):
    r=zlib.decompress(open(p,'rb').read()); w,h,f=struct.unpack('>iii',r[:12]); assert f==4
    return Image.frombytes('RGBA',(w,h),r[12:])
allS=[]
for e in ET.parse(A+'/sectors/sectorData').getroot().iter('sectorData'):
    x,y,w,h=(int(e.get(k)) for k in 'xywh'); allS.append((x,y,w,h,f's{x:03d}_{y:03d}_{w}_{h}',int(e.find('mapInfo').get('tileset'))))
# Prototype: textures only for the first stretch of the green area.
play=sorted(s for s in allS if s[0]<=7 and (7<=s[1]<=13 or s[1]==30))
with open(O+'/sectors.txt','w',newline='\n') as f:
    for x,y,w,h,n,t in play:
        rows=ET.parse(f'{A}/sectors/{n}/m.xml').getroot().find('tiles').text.split()[::-1]
        assert len(rows)==h*63 and all(len(r)==w*63 for r in rows)
        f.write(f'{n} {x} {y} {w} {h}\n'+''.join(rows)+'\n')
        for i in range(w):
            for j in range(h):
                for l in ('back','front'):
                    k=f'b{x+i:03d}_{y+j:03d}_{l}'
                    if os.path.exists(f'{A}/blocks/{k}.cim'):
                        im=cim(f'{A}/blocks/{k}.cim')
                        if im.getbbox(): tex(im.resize((512,512),Image.NEAREST) if im.width!=512 else im,f'{O}/tex/{k}.bin')
tex_rgba8(Image.open(A+'/entities/entities.png'),O+'/tex/entities.bin')
atlas=open(A+'/entities/entities.atlas').read()
with open(O+'/anims.txt','w',newline='\n') as f:
    done=set()
    for p in sorted(glob.glob(A+'/animations/*.a.xml')):
        a=ET.parse(p).getroot(); n=a.get('name')
        m=re.search(r'^'+re.escape(a.get('imageFilename'))+r'\n.*\n\s*xy: (\d+), (\d+)',atlas,re.M)
        if not n.startswith(('hero','dummy','dumber','house')) or n in done or not m: continue
        done.add(n); rx,ry=map(int,m.groups())
        f.write(' '.join(map(str,[n,rx+int(a.get('offsetX')),ry+int(a.get('offsetY')),a.get('width'),a.get('height'),a.get('numFrames'),a.get('frameTime'),int(a.get('repeat')=='true')]))+'\n')
    # Ally (Wisp): a 14x14 sprite sheet, 0.2 s per frame (Wisp.WispRepresentation).
    m=re.search(r'^whisp\n.*\n\s*xy: (\d+), (\d+)\n\s*size: (\d+), (\d+)',atlas,re.M); x,y,w,h=map(int,m.groups())
    f.write(f'wisp {x} {y} 14 14 {w//14} 0.2 1\n')
with open(O+'/sprites.txt','w',newline='\n') as f:
    for n in ('diamondGreen','diamondBlue','diamondYellow','diamondRed','key','exclamationMark','questionMark',
              'greenSkyFill','greenUpperHills','greenUpperHillFill','greenLowerHills','greenLowerHillFill',
              'cloud01','cloud02','cloud03',
              'flower1','flower2','flower3','flower4','flower5','flower6','flower7',
              'stone1','stone2','stone3',
              'checkpointBase','lightCheckpoint',
              'simpleParticle','glowParticle1','smokeParticle1'):
        m=re.search(r'^'+n+r'\n.*\n\s*xy: (\d+), (\d+)\n\s*size: (\d+), (\d+)',atlas,re.M)
        if m: f.write(n+' '+' '.join(m.groups())+'\n')
def yn(v): return v=='true'
def compile_(el,out):
    for e in el:
        t,g=e.tag,e.get
        if t=='conditional':
            cond=next((c for c in e if c.tag.endswith('Condition')),None)
            kind,arg={'boomerangFoundCondition':('boomerang','-'),'diamondsCollectedCondition':('diamonds','amount'),'itemFoundCondition':('item','name'),'signFoundCondition':('sign','index')}.get(cond.tag if cond is not None else '',('never','-'))
            if arg!='-': arg=cond.get(arg)
            at=len(out); out.append(None)
            if e.find('ifBlock') is not None: compile_(e.find('ifBlock'),out)
            j=len(out); out.append(None); out[at]=f'unless {kind} {arg} {len(out)}'
            if e.find('elseBlock') is not None: compile_(e.find('elseBlock'),out)
            out[j]=f'jmp {len(out)}'; continue
        c=None
        sid=g('sid')
        if sid not in (None,'1') and t in ('control','hide','playAnimation','sleepUntilPosition','move','position'):  # other actors of the scene
            if t=='control': c=f'actl {sid}'+''.join(f' {k}' for k in ('left','right') if yn(g(k)))
            elif t=='move':
                d=e.find('direction'); dx,dy=(d.find('x').text,d.find('y').text) if d is not None else (0,0)
                c=f"amove {sid} {g('speed') or 0} {dx} {dy} {g('turnSpeed') or 0}"
            elif t=='position': p=e.find('position'); c=f"apos {sid} {p.find('x').text} {p.find('y').text}"
            elif t=='hide': c=f"ahide {sid} {int(yn(g('enable')))}"
            elif t=='playAnimation': c=f"aanim {sid} {int(yn(g('flippedX')))} {g('animation') or ''}"
            else: c=f"auntil {sid} {g('coordinate')} {g('comparator')} {g('value')}"
        elif t=='spawnWisp': p=e.find('position'); c=f"aspawn 2 wisp {p.find('x').text} {p.find('y').text}"  # Ally is sid 2
        elif t=='spawnParticle' and g('name'):
            p=e.find('position')
            if p is not None: c=f"particle {g('name')} {p.find('x').text} {p.find('y').text}"
        elif t=='setLetterbox': c=f"letterbox {int(yn(g('enable')))}"
        elif t=='disableControls': c='controls 0 0 0'
        elif t=='enableControls': c=f"controls 1 {int(not yn(g('exceptActionA')))} {int(not yn(g('exceptActionB')))}"
        elif t=='sleep': c=f"sleep {g('time')}"
        elif t=='movementType' and g('sid')=='1': c=f"walking {int(g('type')=='Walking')}"
        elif t=='sleepUntilPosition' and g('sid')=='1': c=f"until {g('coordinate')} {g('comparator')} {g('value')}"
        elif t=='control' and g('sid') in (None,'1'): c='control'+''.join(f' {k}' for k in ('left','right','actionA') if yn(g(k)))
        elif t=='position' and g('sid')=='1':
            p=e.find('position'); c=f"pos {p.find('x').text} {p.find('y').text}"
        elif t=='cameraPosition':
            p=e.find('position'); c='camerafree' if p is None else f"camera {p.find('x').text} {p.find('y').text} {int(yn(g('instant')))}"
        elif t=='cameraZoom': c=f"zoom {g('multiplicator') or 1}"
        elif t=='move' and g('sid')=='1':
            d=e.find('direction'); dx,dy=(d.find('x').text,d.find('y').text) if d is not None else (0,0)
            on=0 if g('length') in ('0','0.0') else 1
            c=f"move {g('speed') or 0} {dx} {dy} {on} {g('turnSpeed') or 0}"
        elif t=='fade': c=f"fade {int(g('fadeType')=='ToBlack')} {g('time') or 0}"
        elif t=='hide' and g('sid')=='1': c=f"hide {int(yn(g('enable')))}"
        elif t=='playAnimation' and g('sid')=='1': c=f"anim {g('animation') or ''}"
        elif t=='controlTip': c=f"tip {g('text').replace(' ','_')}"
        elif t=='dialog' and g('id'): c=f"dialog {g('id')} {(g('avatarName') or '-').replace(' ','_')} {g('autoContinueAfter') or 0} {g('avatar') or '-'} {int(yn(g('avatarRight')))}"
        elif t=='cameraHit': c=f"hit {g('intensity') or 0}"
        elif t=='cameraShake': c=f"shake {g('intensity') or 0} {g('time') or 0} {g('risePercentage') or 0} {g('fallPercentage') or 1}"
        elif t=='showMark': c=f"mark {g('sid')} {int(yn(g('question')))}"
        elif t=='playSound': c=f"sound {g('name').split('/')[-1]} {g('volume') or 1}"
        elif t=='playMusic': c=f"music {g('name')}"
        elif t=='changeSector': c=f"sector {g('toX')} {g('toY')}"
        if c: out.append(c.strip())
for p in glob.glob(A+'/scripts/*.xml'):
    r=ET.parse(p).getroot()
    out=[]; compile_(r,out)
    head=f"flags {int(yn(r.get('onlyOnce')))} {int(yn(r.get('saveAtEnd')))} {int(yn(r.get('FFAllowed')))}"
    open(O+'/scripts/'+os.path.basename(p)[:-4]+'.txt','w',newline='\n').write(head+'\n'+'\n'.join(out)+'\n')
# Audio of the first scene: its sound effects and the house theme.
os.makedirs(O+'/sfx',exist_ok=True)
for e in [e for s in ('theFall','findDestroyedHouse','theDropOff') for e in ET.parse(f'{A}/scripts/{s}.xml').getroot().iter('playSound')]:  # GAP-015
    n=e.get('name'); shutil.copy(f'{A}/sounds/ogg/{n}.ogg',f"{O}/sfx/{n.split('/')[-1]}.ogg")
shutil.copy(A+'/sounds/ogg/various/notification.ogg',O+'/sfx/notification.ogg')
shutil.copy(A+'/music/ogg/house.ogg',O+'/house.ogg')
if os.path.exists(A+'/music/ogg/lost.ogg'):
    shutil.copy(A+'/music/ogg/lost.ogg',O+'/lost.ogg')
os.makedirs(O+'/ent',exist_ok=True); cps=[]
D={'Right':(1,0),'Left':(-1,0),'Up':(0,1),'Down':(0,-1)}
for x,y,w,h,n,ts in play:
    r=ET.parse(f'{A}/sectors/{n}/e.xml').getroot(); ids={e.get('id'):e for e in r.iter() if e.get('id')}
    res=lambda e: ids.get(e.get('ref'),e) if e is not None and e.get('ref') else e
    def vec(e,tag='position'):
        v=res(e.find(tag)); return float(res(v.find('x')).text or 0),float(res(v.find('y')).text or 0)
    out=[]
    mi=ET.parse(f'{A}/sectors/{n}/m.xml').getroot().get('initialScript')
    if mi: out.append('I '+mi)
    # Grass effect emitters, as MapRepresentation.load: grass tileset, variation 0 or 2, every other column,
    # tile solid 1, 2 or 5 with air above. Layer "set" holds tileset and variation, two characters per tile.
    mr=ET.parse(f'{A}/sectors/{n}/m.xml').getroot()
    g=mr.find('tiles').text.split()[::-1]; st=mr.findtext('set'); st=st.split()[::-1] if st else ['0'*2*len(g[0])]*len(g)
    out+=[f'P {i+0.5} {j+1}' for j in range(len(g)-1) for i in range(0,len(g[0]),2) if g[j][i] in '125' and g[j+1][i]=='0' and st[j][2*i]=='0' and st[j][2*i+1] in '02']
    for e in r.iter('myEntityData'):
        e=res(e); c=(e.get('class') or '').split('$')[-1]; sid=e.get('sid')
        if c=='ScriptTriggerData':
            (px,py),(sw,sh)=vec(e),vec(e,'size'); out.append(f"T {px} {py} {sw} {sh} {e.get('script')}")
        elif c in ('SectorLeaverData','SectorChangerData'):
            px,py=vec(e); dx,dy=D[e.get('direction')]
            k=1+int(float(e.get('offset') or 0)) if c=='SectorLeaverData' else 1
            out.append(f'X {px} {py} {dx*k} {dy*k}')
            if c=='SectorChangerData':
                out.append(f"S {sid} {px+2.5*D[e.get('direction')][0]} {py-1.5*D[e.get('direction')][1]} {int(yn(e.get('facingRight')))} 0")
        elif c in ('DefaultSpawnpointData','SectorEntranceData','CheckpointData'):
            if c=='CheckpointData' and e.get('active')=='false': continue
            px,py=vec(e)
            if c=='CheckpointData': py+=0.89; cps.append(sid)
            out.append(f"S {sid} {px} {py} {int(e.get('facingRight')!='false')} {int(c=='DefaultSpawnpointData')}")
        elif c in ('DummyData','DumberData') and n=='s001_030_2_2':  # actors of the first scene only
            px,py=vec(e); out.append(f"W {sid} {c[:-4].lower()} {px} {py}")
        elif c=='AnimatedEntityData':  # GAP-014: every sector (the burned house lives in s003_030_4_2)
            px,py=vec(e); out.append(f"A {sid} {e.get('defaultAnimation')} {int(int(e.get('zIndex') or 0)>0)} {px} {py}")
        elif c=='DiamondData' and e.get('isTemporary')!='true':
            px,py=vec(e); out.append(f"D {sid} {px} {py} { {'One':1,'Two':2,'Five':5,'Ten':10}[e.get('type')]}")
        elif c=='KeyData': px,py=vec(e); out.append(f"K {sid} {px} {py} {e.get('type')}")
        elif c=='SignData': px,py=vec(e); out.append(f"G {sid} {px} {py} {e.get('index')}")
        elif c=='FlowerData': px,py=vec(e); out.append(f"F {int(e.get('index') or 0)} {px} {py}")
        elif c=='StoneData': px,py=vec(e); out.append(f"R {int(e.get('index') or 0)} {px} {py}")
    open(f'{O}/ent/{n}.txt','w',newline='\n').write('\n'.join(out)+'\n')
open(O+'/checkpoints.txt','w').write('\n'.join(cps)+'\n')
with open(O+'/env.txt','w',newline='\n') as f:
    for x,y,w,h,n,ts in play:
        mr=ET.parse(f'{A}/sectors/{n}/m.xml').getroot()
        dk=int(mr.get('dark')=='true')
        mu=mr.get('music') or '-'
        f.write(f'{n} {dk} {ts} {mu}\n')
loc={}
for p in glob.glob(A+'/I18n/dialogs_es.properties'):
    for l in open(p,encoding='utf-8',errors='replace'):
        if '=' in l and not l.startswith('#'): k,v=l.rstrip('\n').split('=',1); loc[k.strip()]=v.strip()
open(O+'/text_es.txt','w',encoding='utf-8',newline='\n').write(''.join(f'{k}\t{v}\n' for k,v in loc.items()))
# --- Lower-screen dialog UI (texture 'ui' 512x512: background, font cells, A button) and portrait regions ---
from PIL import Image, ImageDraw, ImageFont
import re, os
UI=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','Pantalla Inferior')
with open(O+'/avatars.txt','w',newline='\n') as f:
    for m in re.finditer(r'^(avatar\w+)\n.*\n\s*xy: (\d+), (\d+)\n\s*size: (\d+), (\d+)',open(A+'/entities/entities.atlas').read(),re.M):
        f.write(' '.join(m.groups())+'\n')
ui=Image.new('RGBA',(512,512),(0,0,0,0))
bg=Image.open(os.path.join(UI,'Fondo_Inf.png')).convert('RGBA'); assert bg.size==(320,240); ui.paste(bg,(0,0))
# every character used by the dialog texts and names, so no glyph is ever missing
chars=sorted(set(''.join(loc.values())+''.join(map(chr,range(32,127)))+'áéíóúüñÁÉÍÓÚÜÑ¿¡…')-set('\r\n\t'))
assert len(chars)<=16*32
try: font=ImageFont.truetype(A+'/fonts/PressStart2PCustom.ttf',32/3)  # 10.67 px advance, as in the mockup
except TypeError: font=ImageFont.truetype(A+'/fonts/PressStart2PCustom.ttf',11)
for i,ch in enumerate(chars):
    cell=Image.new('L',(12,16),0); ImageDraw.Draw(cell).text((0,11),ch,font=font,fill=255,anchor='ls')
    white=Image.new('RGBA',(12,16),(255,255,255,0)); white.putalpha(cell); ui.paste(white,(320+i%16*12,i//16*16))
button=Image.open(os.path.join(UI,'Botón «A» pixelado crema con brillo.png')).convert('RGBA')
button=button.crop(button.getchannel('A').point(lambda a:255 if a>32 else 0).getbbox())
button.thumbnail((20,20),Image.LANCZOS); ui.paste(button,(0,240))
tex_rgba8(ui,O+'/tex/ui.bin')
open(O+'/ui_font.txt','w').write('\n'.join(str(ord(c)) for c in chars)+'\n')
print(len(play),'sectors')
