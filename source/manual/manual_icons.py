"""설명서에 쓰는 버튼 그림. 문명6 패드모드 설명서의 것을 가져와 씀"""
from pathlib import Path
from xml.sax.saxutils import escape
import re
from PIL import Image, ImageDraw, ImageFont
from reportlab.lib.colors import HexColor, white
from reportlab.platypus import Paragraph
from reportlab.lib.styles import ParagraphStyle

HERE=Path(__file__).resolve().parent
ICONS=HERE/'manual-icons'
ICONS.mkdir(exist_ok=True)
UI=HERE
ASSETS={}
def game(key,name):
    dest=ICONS/(key+'.png')
    if not dest.exists():
        im=Image.open(UI/(name+'.dds')).convert('RGBA')
        box=im.getchannel('A').getbbox()
        if box: im=im.crop(box)
        if key in ('dsL3','dsR3'):
            backdrop=Image.new('RGBA',(im.width+8,im.height+8))
            ImageDraw.Draw(backdrop).rounded_rectangle((0,0,backdrop.width-1,backdrop.height-1),radius=5,fill='#243746')
            backdrop.alpha_composite(im,(4,4));im=backdrop
        im.save(dest)
    ASSETS[key]=dest

for k in ('A','B','X','Y','LS','RS','L3','R3','LB','RB','LT','RT','View','Menu','Dpad'):
    game(k,'ControllerButton'+k)
for k,n in {'십자':'Cross','동그라미':'Circle','네모':'Square','세모':'Triangle','L1':'L1','R1':'R1','L2':'L2','R2':'R2','Options':'Options'}.items():
    game(k,'ControllerDualSense'+n)
for key in ('L3','R3'):game('ds'+key,'ControllerDualSense'+key)

game('Create','Create')
TOKENS={k:k for k in ASSETS}
TOKENS.update({'디패드':'Dpad'})
PAT=re.compile('|'.join((r'(?<![A-Za-z0-9_])'+re.escape(k)+r'(?![A-Za-z0-9_])') if re.fullmatch('[A-Za-z0-9]+',k) else re.escape(k) for k in sorted(TOKENS,key=len,reverse=True)))
USAGE={}
def glyph(key,height=15):
    p=ASSETS[key];w,h=Image.open(p).size
    return f'<img src="{p.as_posix()}" width="{height*w/h:.2f}" height="{height}" valign="-3"/>'
def rich(text,height=15,device=None):
    result=[];last=0
    for m in PAT.finditer(str(text)):
        result.append(escape(str(text)[last:m.start()]).replace('\n','<br/>'))
        key=TOKENS[m.group()]
        if device=='dualsense' and key in ('L3','R3'):key='ds'+key
        result.append(glyph(key,height));USAGE[key]=USAGE.get(key,0)+1;last=m.end()
    result.append(escape(str(text)[last:]).replace('\n','<br/>'))
    return ''.join(result)

