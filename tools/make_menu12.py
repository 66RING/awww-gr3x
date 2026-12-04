"""V12 定稿：菜单里固件叠加的动态部分（reports/v11-plan.md 22.11.1）→ src/menu12_art.bin + src/menu12_gl.h。
AWWW相机「当前胶卷」（C2B）：张数大字、片条、状态灯 + 状态字；关机画面「选择画面」（G1A/B/C）：计数、框、箭头、位置点、名字、文件名、
已配置 / 未配置牌、原厂占位图、没有图时的提示；关机画面各页左栏第一行右侧的小字（「原厂」/「第 N 张」）。
动态部分都落在已知的纯色底上（面板底 / 选中行底），所以素材预先合成好底色、是不透明的块：固件只拷像素，不做混合。
菜单画布每像素 4 字节 R, G, B, A（和页面原色块一样，src/v12_film.s awww_draw），所以调色板也按 R, G, B, A 存。

格式 'MN12'：u32 块数，u32 偏移 × 块数；每块 u16 x, y, w, h, 色数, 0；色数 × 4 字节 R,G,B,A；逐行游程 (个数 1..255, 下标)。
块的 x, y 是默认位置（固件可以改 x / y，宽高不变）。
compose_cam / compose_sd：和 src/menu12.c 同一算法的 Python 参考（tools/emu_v12.py 逐像素核对）。
用法：.venv/bin/python -I tools/make_menu12.py   （--preview 出几张合成好的页面看效果）
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
from build_awww import LAB

OUT_BIN = LAB / 'src/menu12_art.bin'
OUT_GL = LAB / 'src/menu12_gl.h'
PX0, PX1 = D.PX0, D.PX1
PANEL, SEL = D.PANEL, D.SEL_FILL
RED, GREEN = (226, 84, 62), (60, 190, 110)
SHOT, UNSHOT = (232, 224, 210), (44, 41, 37)
# AWWW相机 C2B
COUNT_X, COUNT_Y = 465, 270
STRIP_X, STRIP_Y, CELL_W, CELL_H, CELL_GAP, GROUP_GAP = PX0 + 4, 322, 8, 16, 2, 5
LAMP_C = (PX0 + 9, 383)
STATUS_Y = 390
# 关机画面 G1
PW, PH = 300, 200
PCX = (PX0 + PX1) // 2
PIC_X, PIC_Y = PCX - PW // 2, 140
DOT_Y, DOT_PITCH, DOT_MAX = 360, 14, 21
NAME_Y = 396
PILL_Y0, PILL_Y1 = 376, 404
COUNT_RY = 122
LEFT_RX, LEFT_Y = 200, 76 + 36          # 左栏第一行右侧小字（右对齐 x = 200，基线 = 行顶 + 36）
FN_CHARS = ''.join(chr(c) for c in range(0x20, 0x7F))
FN_MAX = 40                              # 文件名最多画这么多字符（再长画到牌子前截断，末尾 "..."）


def din(size):
    return ImageFont.truetype(D.STAMP_FONT, size)


def text_block(s, font, fill, bg, base, top=None, bottom=None, w=None):
    """一段字：宽 = 前进宽度（取整），高从 base-top 到 base+bottom；底色 bg。返回 (RGB 数组, 相对基线的 y0)"""
    top = top if top is not None else int(font.size * 1.15)
    bottom = bottom if bottom is not None else int(font.size * 0.35) + 1
    w = w if w is not None else max(1, int(round(font.getlength(s))))
    im = Image.new('RGB', (w, top + bottom), bg)
    ImageDraw.Draw(im).text((0, top), s, font=font, fill=fill, anchor='ls')
    return np.asarray(im), base - top


def lamp_block(color):
    r, g = 6, 18
    im = Image.new('RGB', (2 * g + 1, 2 * g + 1), PANEL)
    im2 = im.convert('RGBA')
    gl = Image.new('RGBA', im.size, (0, 0, 0, 0))
    gd = ImageDraw.Draw(gl)
    c = g
    for k in range(6, 0, -1):
        gd.ellipse((c - r - k * 2, c - r - k * 2, c + r + k * 2, c + r + k * 2), fill=color + (int(14 * (7 - k)),))
    im = Image.alpha_composite(im2, gl).convert('RGB')
    d = ImageDraw.Draw(im)
    d.ellipse((c - r, c - r, c + r, c + r), fill=color)
    d.ellipse((c - r * .45, c - r * .55, c - r * .05, c - r * .15), fill=tuple(min(255, v + 90) for v in color))
    return np.asarray(im)


def frame_parts(on):
    """选择画面的图框（圆角 6、线宽 2）：拆成上 / 下 / 左 / 右四条，中间是图（不覆盖）"""
    x0, y0, x1, y1 = PIC_X - 4, PIC_Y - 4, PIC_X + PW + 4, PIC_Y + PH + 4
    im = Image.new('RGB', (x1 - x0 + 1, y1 - y0 + 1), PANEL)
    ImageDraw.Draw(im).rounded_rectangle((0, 0, x1 - x0, y1 - y0), 6, fill=(8, 8, 8), outline=D.GOLD if on else D.PANEL_LINE, width=2)
    a = np.asarray(im)
    t = PIC_Y - y0            # 4
    return [(x0, y0, a[:t]), (x0, PIC_Y + PH, a[t + PH:]), (x0, PIC_Y, a[t:t + PH, :t]), (PIC_X + PW, PIC_Y, a[t:t + PH, t + PW:])]


def factory_block():
    im = Image.new('RGB', (PW, PH), (8, 8, 8))
    d = ImageDraw.Draw(im)
    d.text((PW / 2, PH / 2 + 2), '原厂画面', font=D.font(24, 'Semibold'), fill=(150, 142, 132), anchor='ms')
    d.text((PW / 2, PH / 2 + 30), '关机时显示相机自带的画面', font=D.font(14, 'Medium'), fill=D.SUB, anchor='ms')
    return np.asarray(im)


def pill_block(on):
    pf = D.font(16, 'Semibold')
    lab = '已配置' if on else '未配置'
    lw = int(pf.getlength(lab) + (50 if on else 28))
    im = Image.new('RGB', (lw + 1, PILL_Y1 - PILL_Y0 + 1), PANEL)
    d = ImageDraw.Draw(im)
    box = (0, 0, lw, PILL_Y1 - PILL_Y0)
    if on:
        d.rounded_rectangle(box, 14, fill=SEL, outline=D.GOLD, width=2)
        d.line((13, 14, 17, 19, 25, 8), fill=D.GOLD, width=3, joint='curve')
        d.text((34, 20), lab, font=pf, fill=D.GOLD, anchor='ls')
    else:
        d.rounded_rectangle(box, 14, fill=(22, 21, 19), outline=D.PANEL_LINE, width=1)
        d.text((lw / 2, 20), lab, font=pf, fill=D.SUB, anchor='ms')
    return np.asarray(im)


def tri_block(left):
    im = Image.new('RGB', (17, 17), PANEL)
    D.tri(ImageDraw.Draw(im), 8, 8, left, D.GOLD, 8)
    return np.asarray(im)


def dot_block(on):
    r = 4 if on else 3
    im = Image.new('RGB', (9, 9), PANEL)
    ImageDraw.Draw(im).ellipse((4 - r, 4 - r, 4 + r, 4 + r), fill=D.GOLD if on else (90, 84, 76))
    return np.asarray(im)


def hint_block():
    f = D.font(14, 'Medium')
    parts = [('还没有导入的图：卡上 ', D.SUB), ('AWWW_SHUTDOWN', D.GOLD), (' 放 JPG 即可', D.SUB)]
    w = int(sum(f.getlength(t) for t, _ in parts)) + 1
    im = Image.new('RGB', (w, 22), PANEL)
    d = ImageDraw.Draw(im)
    x = 0
    for t, c in parts:
        d.text((x, 16), t, font=f, fill=c, anchor='ls')
        x += f.getlength(t)
    return np.asarray(im)


# ---------------------------------------------------------------- 块表
def pieces():
    """→ [(名字, x, y, RGB 数组)]；名字进 menu12_gl.h（MN_名字 = 编号），另外记前进宽度"""
    P = []

    def add(name, x, y, a):
        P.append((name, x, y, a))

    big, small = din(60), din(28)
    for v in range(10):
        a, y0 = text_block(str(v), big, D.INK, PANEL, COUNT_Y, top=64, bottom=4)
        add(f'BIG{v}', COUNT_X, y0, a)
    a, y0 = text_block('/ 36', small, D.SUB, PANEL, COUNT_Y, top=64, bottom=4)
    add('SLASH36', 0, y0, a)
    add('LAMP_G', LAMP_C[0] - 18, LAMP_C[1] - 18, lamp_block(GREEN))
    add('LAMP_R', LAMP_C[0] - 18, LAMP_C[1] - 18, lamp_block(RED))
    f18, f16 = D.font(18, 'Semibold'), D.font(16, 'Medium')
    for name, s in (('L_READY', '待拍摄'), ('L_WAIT', '待过片')):
        a, y0 = text_block(s, f18, D.INK, PANEL, STATUS_Y)
        add(name, PX0 + 24, y0, a)
    for name, s in (('H_WAIT', '右拨 ADJ 过片，再拍下一张'), ('H_NEXT_A', '下一张：第 '), ('H_NEXT_B', ' 张')):
        a, y0 = text_block(s, f16, D.GOLD, PANEL, STATUS_Y, top=19)
        add(name, 0, y0, a)
    for v in range(10):
        a, y0 = text_block(str(v), f16, D.GOLD, PANEL, STATUS_Y, top=19)
        add(f'HD{v}', 0, y0, a)
    # 关机画面
    f15 = D.font(15, 'Semibold')
    for pre, bg in (('LS', SEL), ('LU', PANEL)):
        for name, s in (('FAC', '原厂'), ('A', '第 '), ('B', ' 张')):
            a, y0 = text_block(s, f15, D.GOLD, bg, LEFT_Y, top=17, bottom=5)
            add(f'{pre}_{name}', 0, y0, a)
        for v in range(10):
            a, y0 = text_block(str(v), f15, D.GOLD, bg, LEFT_Y, top=17, bottom=5)
            add(f'{pre}_D{v}', 0, y0, a)
    nf, mf = D.font(18, 'Semibold'), D.font(18, 'Medium')
    a, y0 = text_block('原厂', nf, D.GOLD, PANEL, COUNT_RY)
    add('CT_FAC', 0, y0, a)
    for v in range(10):
        a, y0 = text_block(str(v), nf, D.GOLD, PANEL, COUNT_RY)
        add(f'CT_D{v}', 0, y0, a)
    for v in range(10):
        a, y0 = text_block(str(v), mf, D.SUB, PANEL, COUNT_RY)
        add(f'CT_S{v}', 0, y0, a)
    a, y0 = text_block(' / ', mf, D.SUB, PANEL, COUNT_RY)
    add('CT_SL', 0, y0, a)
    for on in (1, 0):
        for k, (x, y, a) in enumerate(frame_parts(on)):
            add(f'FR{on}_{k}', x, y, a)
    add('FACTORY', PIC_X, PIC_Y, factory_block())
    add('ARR_L', PIC_X - 22 - 8, PIC_Y + PH // 2 - 8, tri_block(True))
    add('ARR_R', PIC_X + PW + 22 - 8, PIC_Y + PH // 2 - 8, tri_block(False))
    add('DOT_ON', 0, DOT_Y - 4, dot_block(True))
    add('DOT_OFF', 0, DOT_Y - 4, dot_block(False))
    n19, s14 = D.font(19, 'Semibold'), D.font(14, 'Medium')
    for name, s in (('N_FAC', '原厂画面'), ('N_A', '第 '), ('N_B', ' 张')):
        a, y0 = text_block(s, n19, D.INK, PANEL, NAME_Y)
        add(name, PX0, y0, a)
    for v in range(10):
        a, y0 = text_block(str(v), n19, D.INK, PANEL, NAME_Y)
        add(f'N_D{v}', 0, y0, a)
    for name, s in (('S_FAC', '相机自带'), ('S_DIM', ' · 720 × 480'), ('S_DOTS', '...')):
        a, y0 = text_block(s, s14, D.SUB, PANEL, NAME_Y, top=17, bottom=5)
        add(name, 0, y0, a)
    for c in FN_CHARS:
        a, y0 = text_block(c, s14, D.SUB, PANEL, NAME_Y, top=17, bottom=5)
        add(f'FN{ord(c):02X}', 0, y0, a)
    add('PILL_ON', 0, PILL_Y0, pill_block(True))
    add('PILL_OFF', 0, PILL_Y0, pill_block(False))
    a = hint_block()
    add('HINT', PCX - a.shape[1] // 2, 350, a)
    return P


def encode(x, y, a):
    h, w = a.shape[:2]
    cols, idx = np.unique(a.reshape(-1, 3), axis=0, return_inverse=True)
    assert len(cols) <= 256, (x, y, len(cols))
    idx = idx.reshape(h, w)
    body = bytearray(struct.pack('<6H', x, y, w, h, len(cols), 0))
    body += b''.join(bytes((int(c[0]), int(c[1]), int(c[2]), 255)) for c in cols)
    for r in range(h):
        row = idx[r]
        c = 0
        while c < w:
            k = c
            while k < w and k - c < 255 and row[k] == row[c]:
                k += 1
            body += bytes([k - c, int(row[c])])
            c = k
    return bytes(body)


def quantize_pieces(P):
    """超过 256 色的块（灯的光晕、原厂占位图的字边）先压到 256 色"""
    out = []
    for name, x, y, a in P:
        if len(np.unique(a.reshape(-1, 3), axis=0)) > 256:
            q = Image.fromarray(a).quantize(256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE).convert('RGB')
            a = np.asarray(q)
        out.append((name, x, y, a))
    return out


def build(write=True):
    P = quantize_pieces(pieces())
    bodies = [encode(x, y, a) for _, x, y, a in P]
    head = 8 + 4 * len(bodies)
    offs, o = [], head
    for b in bodies:
        offs.append(o)
        o += (len(b) + 3) & ~3
    blob = bytearray(b'MN12' + struct.pack('<I', len(bodies)) + struct.pack(f'<{len(offs)}I', *offs))
    for b in bodies:
        blob += b + bytes(((len(b) + 3) & ~3) - len(b))
    ids = {name: k for k, (name, *_) in enumerate(P)}
    if write:
        OUT_BIN.write_bytes(bytes(blob))
        gl = ['/* tools/make_menu12.py 生成，别手改 */', f'#define MN_COUNT {len(P)}']
        gl += [f'#define MN_{n} {k}' for n, k in ids.items() if not n.startswith('FN') and not n[-1].isdigit() or n in ('BIG0', 'HD0', 'LS_D0', 'LU_D0', 'CT_D0', 'CT_S0', 'N_D0', 'FR1_0', 'FR0_0', 'SLASH36')]
        gl += [f'#define MN_FN0 {ids["FN20"]}   /* 文件名字形：MN_FN0 + (字符 - 0x20)，0x20..0x7E */']
        consts = dict(PX0=PX0, PX1=PX1, COUNT_X=COUNT_X, STRIP_X=STRIP_X, STRIP_Y=STRIP_Y, CELL_W=CELL_W, CELL_H=CELL_H,
                      CELL_GAP=CELL_GAP, GROUP_GAP=GROUP_GAP, PIC_X=PIC_X, PIC_Y=PIC_Y, PW=PW, PH=PH, PCX=PCX, DOT_PITCH=DOT_PITCH,
                      DOT_MAX=DOT_MAX, LEFT_RX=LEFT_RX, FN_MAX=FN_MAX, PILL_RX=PX1)
        gl += [f'#define M_{k} {v}' for k, v in consts.items()]
        rgba = lambda c: c[0] | (c[1] << 8) | (c[2] << 16) | (255 << 24)
        gl += [f'#define C_SHOT 0x{rgba(SHOT):08X}u', f'#define C_UNSHOT 0x{rgba(UNSHOT):08X}u', f'#define C_RED 0x{rgba(RED):08X}u',
               f'#define C_PANEL 0x{rgba(PANEL):08X}u']
        OUT_GL.write_text('\n'.join(gl) + '\n')
    return bytes(blob), ids, P


if __name__ == '__main__':
    blob, ids, P = build()
    print(len(P), '块', len(blob), '字节 →', OUT_BIN.relative_to(LAB))
