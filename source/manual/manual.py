"""삼국지5 황금판 패드모드 사용설명서 PDF. 문명6 패드모드 설명서(manuals_v3.py)와 같은 틀.
쓰는 법: python manual.py <나올 PDF 경로>    글꼴: 나눔고딕 (SIL OFL, fonts/OFL.txt)"""
from pathlib import Path
import re, sys
from reportlab.pdfgen import canvas
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor, white
from reportlab.lib.styles import ParagraphStyle
from reportlab.platypus import Paragraph, Table, TableStyle

HERE = Path(__file__).resolve().parent
pdfmetrics.registerFont(TTFont('Korean', str(HERE / 'fonts/NanumGothic-Regular.ttf')))
pdfmetrics.registerFont(TTFont('KoreanBold', str(HERE / 'fonts/NanumGothic-Bold.ttf')))
pdfmetrics.registerFontFamily('Korean', normal='Korean', bold='KoreanBold')
from manual_icons import rich  # noqa: E402

VER = 'v' + re.search(r'#define VERSION "(.*)"', (HERE.parent / 'src/pad.h').read_text(encoding='utf8'))[1]
GAME = 'v2026.1228.2215'
DATE = '2026-12-31'
BLOG = 'https://blog.naver.com/dkaien777'
REPO = 'https://github.com/hanidayo/San5_Gold'
BUG = REPO + '/issues/new/choose'
W, H = 595.276, 841.89
M = 43
BW = W - 2 * M
NAVY = HexColor('#102b41'); TEAL = HexColor('#127b7d'); GOLD = HexColor('#c19245'); INK = HexColor('#243746')
GRAY = HexColor('#627381'); LIGHT = HexColor('#eef4f6')
P = ParagraphStyle('body', fontName='Korean', fontSize=10.4, leading=19, textColor=INK, wordWrap=None)
SM = ParagraphStyle('small', parent=P, fontSize=9.2, leading=17)
CELL = ParagraphStyle('cell', parent=P, fontSize=9.8, leading=17)
HD = ParagraphStyle('heading', fontName='KoreanBold', fontSize=13, leading=18, textColor=NAVY, wordWrap=None)
NOTE = ParagraphStyle('note', parent=P, fontSize=9.8, leading=18, textColor=NAVY)


def link(url):
    return f'<link href="{url}" color="#127b7d"><u>{url}</u></link>'


class Manual:
    def __init__(self, path, name, version):
        self.c = canvas.Canvas(str(path), pagesize=(W, H))
        self.c.setTitle(name + ' ' + version + ' 사용설명서'); self.c.setAuthor('Hanidayo'); self.c.setSubject(name + ' ' + version)
        self.name, self.version, self.n, self.y = name, version, 0, 0

    def page(self, title, chapter):
        if self.n:
            self.c.showPage()
        self.c.setPageSize((W, H)); self.n += 1; c = self.c
        c.setFillColor(NAVY); c.rect(0, H - 12, W, 12, fill=1, stroke=0)
        c.setFillColor(TEAL); c.setFont('Helvetica-Bold', 8); c.drawString(M, H - 41, chapter)
        c.setFillColor(NAVY); c.setFont('KoreanBold', 21); c.drawString(M, H - 76, title)
        c.setStrokeColor(HexColor('#d6e0e5')); c.line(M, 49, W - M, 49)
        c.setFont('Korean', 8); c.setFillColor(GRAY)
        c.drawString(M, 34, self.name + ' ' + self.version + ' · Hanidayo'); c.drawRightString(W - M, 34, str(self.n))
        self.y = H - 100

    def ensure(self, h):
        if self.y - h < 58:
            raise ValueError(f'넘침: {self.n}쪽 y={self.y:.0f} h={h:.0f}')

    def put(self, markup, style, gap):
        p = Paragraph(markup, style); _, h = p.wrap(BW, 1000)
        self.ensure(h); p.drawOn(self.c, M, self.y - h); self.y -= h + gap

    def para(self, s, small=False, raw=False):
        self.put(s if raw else rich(s), SM if small else P, 10)

    def heading(self, s):
        self.y -= 6; self.put(rich(s), HD, 7)

    def note(self, s, raw=False):
        p = Paragraph(s if raw else rich(s), NOTE); _, h = p.wrap(BW - 28, 1000)
        self.ensure(h + 16)
        self.c.setFillColor(HexColor('#fbf5ea')); self.c.roundRect(M, self.y - h - 16, BW, h + 16, 6, fill=1, stroke=0)
        self.c.setFillColor(GOLD); self.c.rect(M, self.y - h - 16, 4, h + 16, fill=1, stroke=0)
        p.drawOn(self.c, M + 16, self.y - h - 8); self.y -= h + 28

    def table(self, rows, widths):
        header = ParagraphStyle('whitecell', parent=CELL, textColor=white, fontName='KoreanBold')
        data = [[Paragraph(x[4:] if str(x).startswith('raw:') else rich(str(x)), header if i == 0 else CELL) for x in row] for i, row in enumerate(rows)]
        t = Table(data, colWidths=widths, hAlign='LEFT')
        t.setStyle(TableStyle([('VALIGN', (0, 0), (-1, -1), 'MIDDLE'), ('BACKGROUND', (0, 0), (-1, 0), NAVY),
                               ('ROWBACKGROUNDS', (0, 1), (-1, -1), [white, LIGHT]),
                               ('LEFTPADDING', (0, 0), (-1, -1), 10), ('RIGHTPADDING', (0, 0), (-1, -1), 10),
                               ('TOPPADDING', (0, 0), (-1, -1), 5), ('BOTTOMPADDING', (0, 0), (-1, -1), 6),
                               ('LINEBELOW', (0, 0), (-1, 0), 1, TEAL)]))
        _, h = t.wrap(BW, 1000); self.ensure(h); t.drawOn(self.c, M, self.y - h); self.y -= h + 13


def controller_page(m, device):
    """가로 한 장짜리 조작도: 버튼마다 본 화면에서의 역할을 선으로 이어 붙임"""
    m.c.showPage(); m.n += 1
    c = m.c; c.setPageSize((H, W)); ds = device == 'dualsense'
    c.setFillColor(NAVY); c.rect(0, W - 12, H, 12, fill=1, stroke=0)
    c.setFillColor(TEAL); c.setFont('Helvetica-Bold', 8); c.drawString(35, 554, '02 / DUALSENSE' if ds else '03 / XBOX')
    c.setFillColor(NAVY); c.setFont('KoreanBold', 21); c.drawString(35, 523, ('듀얼센스' if ds else '엑스박스 패드') + ': 그림으로 보는 기본 조작')
    c.setFont('Korean', 9.5); c.setFillColor(GRAY); c.drawString(35, 502, '도시와 명령 창이 보이는 본 화면 기준입니다. 목록, 전투, 낚시에서 달라지는 것은 5~7쪽에 있습니다.')
    x, y, w = 177, 140, 488; h = w * 559 / 1024
    c.drawImage(str(HERE / (device + '.png')), x, y, w, h, mask='auto')
    style = ParagraphStyle('diagram', fontName='Korean', fontSize=9.2, leading=14, textColor=NAVY, wordWrap=None)

    def box(bx, by, bw, bh, title, body, target=None, edge='right'):
        if target:
            ex, ey = x + w * target[0] / 1024, y + h * (559 - target[1]) / 559
            sx = bx + bw if edge == 'right' else bx if edge == 'left' else bx + bw / 2
            sy = by + bh / 2 if edge in ('left', 'right') else by + bh if edge == 'top' else by
            c.setStrokeColor(TEAL); c.setLineWidth(.8)
            if edge in ('top', 'bottom'):
                mid = sy + (7 if edge == 'top' else -7); c.lines([(sx, sy, sx, mid), (sx, mid, ex, ey)])
            else:
                mid = sx + (10 if edge == 'right' else -10); c.lines([(sx, sy, mid, sy), (mid, sy, ex, ey)])
            c.setFillColor(TEAL); c.circle(ex, ey, 2.2, fill=1, stroke=0)
        c.setFillColor(white); c.setStrokeColor(HexColor('#ccdce2')); c.roundRect(bx, by, bw, bh, 5, fill=1, stroke=1)
        p = Paragraph(rich(title) + '<br/>' + rich(body, 12), style); _, ph = p.wrap(bw - 14, 200)
        assert ph <= bh - 7, (title, ph, bh)
        p.drawOn(c, bx + 7, by + bh - 5 - ph)

    k = dict(L1='L1', R1='R1', L2='L2', R2='R2', C='Create', O='Options', T='세모', B='동그라미', X='네모', A='십자') if ds else \
        dict(L1='LB', R1='RB', L2='LT', R2='RT', C='View', O='Menu', T='Y', B='B', X='X', A='A')
    at = dict(L1=(296, 115), R1=(724, 115), L2=(300, 100), R2=(721, 100), C=(364, 142), O=(660, 142), T=(709, 166), B=(756, 214),
              X=(663, 215), A=(710, 262), D=(314, 215), L=(410, 305), R=(596, 305)) if ds else \
        dict(L1=(304, 70), R1=(720, 70), L2=(314, 52), R2=(717, 52), C=(456, 189), O=(570, 189), T=(712, 138), B=(765, 193),
             X=(660, 193), A=(712, 246), D=(416, 309), L=(334, 192), R=(611, 309))
    box(35, 425, 194, 60, k['L2'] + ' · 스크롤', k['L2'] + ' 누른 채 RS: 목록과 전투 지도 스크롤\n포인터를 쓸 때: 왼쪽 클릭', at['L2'], 'bottom')
    box(241, 425, 173, 60, k['C'] + ' · 장수 목록', '짧게: 장수 목록\n길게: 지금 화면의 패드 도움말', at['C'], 'bottom')
    box(426, 425, 173, 60, k['O'] + ' · 기능', '짧게: 기능\n길게: 명령 창 접기, 펴기', at['O'], 'bottom')
    box(611, 425, 196, 60, k['R2'] + ' · 낚아채기', '낚시: 낚아채기, 줄 감기\n포인터를 쓸 때: 오른쪽 클릭', at['R2'], 'bottom')
    box(35, 338, 174, 72, k['L1'] + ' · 외교 · 계략 · 특수', '누른 채  위: 외교\n왼쪽: 계략\n아래: 특수', at['L1'])
    d = ('디패드 · 포커스 이동', '도시, 명령, 목록 줄 사이 이동\n누르고 있으면 계속 이동'); l = ('LS · 포커스 이동', '디패드와 같습니다')
    if ds:
        box(35, 270, 174, 57, *d, at['D']); box(35, 210, 174, 48, *l, at['L'])
    else:
        box(35, 279, 174, 48, *l, at['L']); box(35, 210, 174, 57, *d, at['D'])
    box(35, 140, 174, 57, '마우스', '움직이면 바로 마우스 조작으로\n돌아갑니다. 함께 써도 됩니다.')
    box(633, 338, 174, 72, k['R1'] + ' · 군사 · 인사 · 내정 · 낚시', '누른 채  위: 군사\n오른쪽: 인사    아래: 내정\n왼쪽: 낚시, 한 번 더 상인', at['R1'], 'left')
    box(633, 286, 174, 46, k['T'] + ' · 정보', '목록에서는 [전환]', at['T'], 'left')
    box(633, 234, 174, 46, k['B'] + ' · 뒤로 / 도시로', '명령 창과 지도의 도시 오가기', at['B'], 'left')
    box(633, 182, 174, 46, k['X'] + ' · 이동 / 결정', '길게: 휴양. 창에서는 [결정]', at['X'], 'left')
    box(633, 130, 174, 46, k['A'] + ' · 선택', '포커스가 있는 것을 누름', at['A'], 'left')
    box(280, 77, 282, 58, 'RS · 마우스 포인터', '기울이면 포인터가 나옵니다. ' + k['L2'] + ' 왼쪽 클릭, ' + k['R2'] + ' 오른쪽 클릭\n디패드나 LS를 움직이면 포커스로 돌아옵니다', at['R'], 'top')
    c.setStrokeColor(HexColor('#d6e0e5')); c.line(35, 46, 807, 46)
    c.setFillColor(GRAY); c.setFont('Korean', 8)
    c.drawString(35, 31, m.name + ' ' + m.version + ' · Hanidayo'); c.drawRightString(807, 31, str(m.n))


m = Manual(sys.argv[1], '삼국지5 황금판 패드모드', VER)
m.page('삼국지5 황금판 패드모드', 'HANIDAYO / SAM5PAD')
m.para('삼국지 V 황금판 COMPLETE EDITION을 듀얼센스와 엑스박스 패드로 하는 모드입니다.')
m.table([['항목', '내용'],
         ['모드 판', VER + '  (' + DATE + ')'],
         ['맞춘 게임 판', '황금판 ' + GAME + '  ·  HD판과 클래식판 모두'],
         ['제작', 'Hanidayo'],
         ['게임 받는 곳', 'raw:' + link(BLOG)],
         ['모드 받는 곳', 'raw:' + link(REPO)],
         ['버그 제보', 'raw:' + link(BUG)]], [110, BW - 110])
m.heading('꼭 읽어 주세요')
m.note('이 패드모드는 황금판과 별개로 만든 모드입니다. 패드모드에 대한 문의와 버그는 황금판 제작자가 아니라 패드모드 제작자(Hanidayo)에게 보내 주세요. 위의 버그 제보 주소를 쓰시면 됩니다.')
m.note('황금판이 업데이트되면 패드모드가 일부 또는 전부 안 될 수 있습니다. 최대한 빨리 새 게임에 맞춰 업데이트하겠습니다. 그동안 게임은 마우스로 그대로 할 수 있고, 모드 때문에 게임이 안 켜지면 winmm.dll을 잠시 다른 곳으로 옮겨 주세요.')
m.note('자동 업데이트를 지원합니다. 게임을 켤 때 새 판이 있으면 받아 두고, 그다음 실행부터 새 판을 씁니다.')
m.heading('이 설명서의 순서')
m.para('설치 2쪽 · 듀얼센스 조작 3쪽 · 엑스박스 조작 4쪽 · 창과 목록 5쪽 · 전투 6쪽 · 낚시 7쪽 · 설정과 문제 해결 8쪽', True)
m.para('게임 안에서도 도움말을 볼 수 있습니다. Create / View 버튼을 0.5초쯤 누르고 있으면 지금 화면의 조작법이 나옵니다.', True)

m.page('설치, 업데이트, 제거', '01 / INSTALL')
m.table([['순서', '할 일'],
         ['1. 게임 준비', 'raw:황금판이 없으면 블로그에서 받습니다. 모드에는 게임이 들어 있지 않습니다.<br/>' + link(BLOG)],
         ['2. 모드 받기', 'raw:SAM5Pad.zip을 받아 압축을 풉니다.<br/>' + link(REPO + '/raw/main/SAM5Pad.zip')],
         ['3. 게임 끄기', '게임이 켜져 있으면 파일을 바꿀 수 없습니다.'],
         ['4. 파일 넣기', 'winmm.dll을 게임 폴더에 넣습니다. SAM5GOLD_CE_HD.exe가 있는 바로 그 폴더입니다.'],
         ['5. 시작', '게임을 켜고 패드의 아무 버튼이나 누릅니다. 단추 위에 패드 아이콘이 나오면 된 것입니다.']], [110, BW - 110])
m.para('HD판(SAM5GOLD_CE_HD.exe)과 클래식판(SAM5GOLD_CE_Classic.exe)은 같은 파일을 씁니다. 게임 파일은 하나도 바꾸지 않습니다.', True)
m.heading('업데이트')
m.para('인터넷에 연결되어 있으면 저절로 됩니다. 게임을 켤 때 새 판을 받아 두고, 다음에 켤 때부터 씁니다. 끄려면 게임 폴더의 SAM5Pad.ini에서 AutoUpdate=0으로 바꿉니다. 직접 하려면 새 winmm.dll로 덮어씁니다.')
m.heading('제거')
m.para('게임을 끄고 게임 폴더에서 winmm.dll과 SAM5Pad로 시작하는 파일을 지웁니다. 저장 파일은 그대로입니다.')
m.heading('패드 연결')
m.para('듀얼센스는 USB로 꽂으면 바로 됩니다. 엑스박스 패드는 Windows가 알아보는 방식이면 됩니다. 쓰는 패드에 맞춰 화면의 버튼 그림이 바뀝니다.')
m.note('Steam에서 실행한다면 Steam 입력이 듀얼센스를 엑스박스 패드로 바꿀 수 있습니다. 버튼이 두 번 눌리거나 그림이 다르면 게임 속성에서 Steam 입력을 꺼 보세요.')

controller_page(m, 'dualsense')
controller_page(m, 'xbox')

KEY = [128, 118, BW - 246]
m.page('창, 목록, 숫자, 이름', '04 / WINDOWS')
m.heading('메뉴와 창')
m.table([['듀얼센스', '엑스박스', '하는 일'],
         ['디패드 · LS', '디패드 · LS', '고르기'],
         ['십자', 'A', '포커스가 있는 단추 누르기'],
         ['동그라미', 'B', '[중지]나 [돌아가기]. 없으면 창 닫기'],
         ['네모', 'X', '창의 [결정]을 바로 누르기']], KEY)
m.heading('장수, 도시 목록')
m.table([['듀얼센스', '엑스박스', '하는 일'],
         ['L1 · R1', 'LB · RB', '여러 줄 한 번에 넘기기'],
         ['L2 누른 채 RS', 'LT 누른 채 RS', '상하좌우 스크롤'],
         ['Create', 'View', '왼쪽 위 도구 단추(▲ 상 + 능력 …)와 목록 오가기'],
         ['네모 · 세모', 'X · Y', '[결정] · [전환]']], KEY)
m.heading('숫자 입력')
m.table([['듀얼센스', '엑스박스', '하는 일'],
         ['L2 · R2', 'LT · RT', '줄이기 · 늘리기. 누르고 있으면 빨라짐'],
         ['L1 · R1', 'LB · RB', '최소 · 최대']], KEY)
m.heading('이름 입력')
m.table([['듀얼센스', '엑스박스', '하는 일'],
         ['네모 · 세모', 'X · Y', '지우기 · 쌍자음'],
         ['Options', 'Menu', '결정']], KEY)

m.page('전투', '05 / BATTLE')
m.table([['듀얼센스', '엑스박스', '하는 일'],
         ['디패드 · LS', '디패드 · LS', '칸 이동. 화면 끝으로 가면 지도가 따라옴'],
         ['십자', 'A', '부대 선택, 이동할 칸과 공격할 적 고르기'],
         ['L1 · R1', 'LB · RB', '우리 부대를 차례로. 부대를 고른 뒤에는 가까운 적부터'],
         ['네모', 'X', '지도와 명령 단추(방향, 진형, 척후) 오가기'],
         ['동그라미', 'B', '취소. 고른 부대가 없으면 전투 메뉴(명령종료 등)'],
         ['L2 누른 채 RS', 'LT 누른 채 RS', '지도 위아래로 밀기']], KEY)
m.heading('한 턴의 흐름')
m.table([['순서', '조작'],
         ['1. 부대 고르기', 'L1 · R1 / LB · RB로 우리 부대에 가서 십자 / A로 고릅니다.'],
         ['2. 이동', '디패드로 갈 칸을 짚고 십자 / A를 누릅니다.'],
         ['3. 공격', 'L1 · R1 / LB · RB로 가까운 적을 짚고 십자 / A를 누릅니다.'],
         ['4. 턴 마치기', '동그라미 / B로 전투 메뉴를 열어 명령종료를 고릅니다.']], [110, BW - 110])
m.para('포커스는 눌린 단추 색으로 보입니다. 눌린 모양이 따로 없는 도시나 전투 칸 같은 곳에는 작은 노란 점이 붙습니다.', True)

m.page('낚시', '06 / FISHING')
m.table([['듀얼센스', '엑스박스', '하는 일'],
         ['디패드 · LS', '디패드 · LS', '찌 던질 곳 고르기'],
         ['십자', 'A', '찌 던지기'],
         ['R2', 'RT', '찌가 잠기면 낚아채기. 줄 겨루기: 누르면 감기, 떼면 풀기'],
         ['L1', 'LB', '소지품과 물 오가기'],
         ['R1', 'RB', '잡은 물고기(어통)와 물 오가기'],
         ['네모 · 세모', 'X · Y', '어보 · 하사'],
         ['Create · Options', 'View · Menu', '보관 늘리기 · 장비 만들기'],
         ['동그라미', 'B', '물로 돌아가기. 물에 있을 때는 나가기']], KEY)
m.heading('낚는 순서')
m.table([['순서', '조작'],
         ['1. 들어가기', '본 화면에서 R1 / RB를 누른 채 왼쪽을 눌러 낚시에 포커스를 두고 십자 / A를 누릅니다.'],
         ['2. 던지기', '물 위에서 자리를 고르고 십자 / A를 누릅니다.'],
         ['3. 낚아채기', '찌가 잠기면 화면에 R2 / RT 그림이 나오고 패드가 떨립니다. 그때 누릅니다.'],
         ['4. 줄 겨루기', 'R2 / RT를 누르면 감고, 떼면 풉니다. 물고기가 몸부림치면(강한 진동) 놓아 줍니다.']], [110, BW - 110])
m.para('물고기를 낚은 직후에는 실수로 나가지 않도록 나가기 버튼이 잠깐(1.3초) 쉽니다.', True)

m.page('설정과 문제 해결', '07 / SETTINGS & HELP')
m.heading('SAM5Pad.ini')
m.para('모드를 넣고 게임을 처음 켜면 게임 폴더에 생깁니다. 메모장으로 고치고 게임을 다시 켜면 적용됩니다.', True)
m.table([['항목', '뜻'],
         ['Enabled=1', '0이면 패드모드를 끕니다.'],
         ['SwapAB=0', '1이면 결정과 취소 버튼을 서로 바꿉니다.'],
         ['Icons=1', '0이면 단추 위의 패드 아이콘을 숨깁니다.'],
         ['Rumble=100', '진동 세기입니다. 0이면 끕니다.'],
         ['PointerSpeed=100', '오른쪽 스틱 포인터 속도입니다. 20~400.'],
         ['AutoUpdate=1', '0이면 자동 업데이트를 끕니다.']], [130, BW - 130])
m.heading('잘 안 될 때')
m.table([['증상', '해 볼 일'],
         ['패드가 전혀 안 먹힘', 'winmm.dll이 exe와 같은 폴더에 있는지 봅니다. 게임을 끄고 패드를 연결한 뒤 다시 켜 봅니다.'],
         ['게임 업데이트 뒤에 안 됨', '게임을 두 번 껐다 켜면 새 판이 있을 때 자동으로 받아 적용합니다. 그래도 안 되면 새 판을 기다려 주세요.'],
         ['게임이 안 켜짐', 'winmm.dll을 다른 곳으로 옮기고 켜 봅니다. 켜지면 모드 문제이니 제보해 주세요.']], [130, BW - 130])
m.heading('버그 제보')
m.para(link(BUG), raw=True)
m.para('무엇을 하다가 어떻게 되었는지, 게임 판 번호, 쓰는 패드를 적어 주세요. 게임 폴더의 SAM5Pad.log를 함께 붙이면 원인을 훨씬 빨리 찾습니다. 제보에는 GitHub 계정이 필요합니다.', True)
m.note('패드모드 문의는 황금판 제작자가 아니라 위 주소로 보내 주세요. 이 모드는 비공식 팬 제작물이며 KOEI TECMO, Sony, Microsoft와 관련이 없습니다.')
m.c.save(); print(m.n, '쪽')
