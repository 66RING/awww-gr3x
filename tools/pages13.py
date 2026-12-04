"""V12 定稿版卡上页面（reports/v11-plan.md 22.11 / 22.11.1）：六个标签 AWWW相机 · 收藏 · 胶片 · 质感 · 关机画面 · 关于。
  · 顶栏：所有页面换成六个标签（tools/design_cam13.py header，24 号字）；从 V11 / V12 照搬的胶片页 R、关于页 A 只重画顶栏左边（右边是页码）。
  · 质感：回到 V11 五行（S0x、S1x、S0RA）；录像画幅页 S24A–H 改五行；S0VA 照搬（固件不用，留着不影响）。
  · AWWW相机（C 开头，固件叠加动态部分）：
      C1A / C1B 开关 关 / 开；C1C 关开关作废确认；
      C2A 当前胶卷·没上卷；C2B 上着卷（底版：卷盒、片名、张数、片条、状态由固件画）；C2C 已拍满（卷盒、片名由固件画）；C2D 开关没开；
      C3A / C3B 怎么拍（左栏开关小字 关 / 开）；C4A / C4B 拍摄规则（同上）。
  · 关机画面（G 开头，左栏第一行右侧小字、选择画面里的图 / 计数 / 名字 / 状态由固件画）：
      G1A 选择画面（底栏有 OK）；G1B 选择画面（看的是已配置那张，底栏没 OK）；G1C 选择画面（机内没有图）；G2A 怎么导入；G3A 注意事项。
  · M01A（胶片页换卷提示）重画顶栏。
  · 每卷的卷盒 + 品牌 + 片名：KnnA.CAN（nn = 胶片号；原色块，固件在 C2B / C2C 上画），见 cans()；make_pages13.py 拷到卡上 AWWW\\。
  · 收藏页叠加的顶栏（OV_TAB_FAV）和收藏空页：src/awww13_overlay.bin / .inc（V10 那份不动，V10 / V11 要能原样重打）。
用法：.venv/bin/python -I tools/pages13.py   → work/pages720/v13（png + blocks.json）、CAN 文件、overlay；再跑 tools/make_pages13.py
"""
import json
import shutil
import struct
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import design_v9 as D9
import design_v11 as D11
import design_v12 as D12
import design_cam13 as C
from build_awww import LAB
from make_roll13 import EDGE

OUT = LAB / 'work/pages720/v13'
SRC11 = LAB / 'work/pages720/v11'
CARD = LAB / 'work/awww_card_v13/AWWW'
OLD2NEW = {0: 1, 1: 2, 2: 3, 3: 5}            # 旧标签号（收藏 / 胶片 / 质感 / 关于）→ 六标签里的位置
TAB_CAM, TAB_SD = 0, 4
_orig_header = D.header


def header6(d, active, counter=None):
    C.header(d, OLD2NEW[active], counter)


D.header = header6                             # design_v8 / v11 / v12 里所有页面函数画顶栏都走这里


def repaint_header(im, active6):
    """照搬的旧页：清掉顶栏左边（右边页码留着），画六个标签"""
    d = ImageDraw.Draw(im)
    d.rectangle((0, 0, C.TAB_CLEAR_X, D.HEAD - 1), fill=D.BG)
    C.header(d, active6)
    return im


# ---------------------------------------------------------------- 质感（五行）
def movie_tex_page5(level):
    """录像画幅页（V12 S24x）的五行版：只有画幅一行能调"""
    im, d = D.new_page()
    D.header(d, 2)
    for k, (name, levels, *_) in enumerate(D11.TEX_ITEMS):
        y = D11.ROW_Y0 + k * D11.ROW_PITCH
        box = (D.M, y, 304, y + D11.ROW_H)
        if k == D11.ASPECT:
            D11.small_row(d, box, name, True, levels[level])
        else:
            D11.grey_row(d, box, name)
    box, dims = D12.movie_sample(level)
    im.paste(box, D9.SAMPLE_XY)
    d.rectangle((331, 75, 696, 318), outline=D.PANEL_LINE)
    cap = f'录像 {dims[0]}×{dims[1]}' if dims else '录像 1920×1080（不裁）'
    d.text((514, 310), cap, font=D.font(14, 'Medium'), fill=D.TEXT2, anchor='ms')
    for k, line in enumerate(D12.NOTES):
        d.text((D.M, 360 + k * 28), line, font=D.font(D11.NOTE_FONT if k == 0 else D11.NOTE2_FONT, 'Medium'),
               fill=D.GOLD if k == 0 else D.TEXT2, anchor='ls')
    D.footer(d, [('←→', '换档'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


# ---------------------------------------------------------------- AWWW相机
CAN_XY = (C.PX0 + 4, 98)                        # 卷盒原色块左上角（宽 191 高 196，52 卷一样大）
CAN_H = 196
NAME_BOX = (465, 100, C.PX1, 160)              # 品牌 + 片名原色块
COUNT_X, COUNT_Y = 465, 270                     # 张数大字基线
STRIP_XY = (C.PX0 + 4, 322)
STATUS_Y = 390


def cam_base(sel, on):
    im, d = D.new_page()
    C.header(d, TAB_CAM)
    C.left_rows(d, sel, on)
    C.panel(d)
    return im, d


def cam_page(sel, on, body):
    im, d = cam_base(sel, on)
    foot = body(im, d)
    d = ImageDraw.Draw(im)
    D.footer(d, foot)
    return im


def roll_template(state):
    """C2B（state='ready'）/ C2C（'full'）：照预览画，再把每卷不同的块（卷盒、品牌片名）和固件画的动态部分盖成面板底色"""
    im = cam_page(1, True, lambda im, d: C.p_roll(im, d, state))
    d = ImageDraw.Draw(im)
    d.rectangle((CAN_XY[0], CAN_XY[1], CAN_XY[0] + 191 - 1, CAN_XY[1] + CAN_H - 1), fill=D.PANEL)
    d.rectangle(NAME_BOX, fill=D.PANEL)
    if state != 'full':                          # 张数、片条、状态行由固件画
        d.rectangle((COUNT_X, 214, C.PX1, 282), fill=D.PANEL)
        d.rectangle((STRIP_XY[0] - 2, STRIP_XY[1] - 2, C.PX1, STRIP_XY[1] + 18), fill=D.PANEL)
        d.rectangle((C.PX0 - 14, 362, C.PX1, 406), fill=D.PANEL)      # 状态灯的光晕往左出去十几像素
        d.text((COUNT_X, 206), '已拍', font=D.font(14, 'Medium'), fill=D.SUB, anchor='ls')
    return im


def can_block(film):
    """每卷的卷盒（已经合成到面板底色上）+ 品牌片名：两个原色块"""
    can = C.can_img(film, CAN_H)
    a = Image.new('RGB', (191, CAN_H), D.PANEL)
    a.paste(can, (0, 0), can)
    n = Image.new('RGB', (NAME_BOX[2] - NAME_BOX[0], NAME_BOX[3] - NAME_BOX[1]), D.PANEL)
    nd = ImageDraw.Draw(n)
    brand, name = EDGE[film].split('  ', 1)
    nd.text((0, 120 - NAME_BOX[1]), brand, font=D.font(15, 'Semibold'), fill=D.SUB, anchor='ls')
    nd.text((0, 152 - NAME_BOX[1]), name, font=D.font(25, 'Semibold'), fill=D.INK, anchor='ls')
    return [(CAN_XY[0], CAN_XY[1], a), (NAME_BOX[0], NAME_BOX[1], n)]


def can_file(film):
    """KnnA.CAN：'AWC1'，再若干块 u16 x, y, w, h + RGB，w = 0 结束"""
    out = bytearray(b'AWC1')
    for x, y, im in can_block(film):
        a = np.asarray(im.convert('RGB'))
        out += struct.pack('<4H', x, y, a.shape[1], a.shape[0]) + a.tobytes()
    out += bytes(8)
    return bytes(out)


def off_roll(im, d):
    C.title(d, 122, '当前胶卷')
    d.text(((C.PX0 + C.PX1) / 2, 236), 'AWWW 相机没有打开', font=D.font(24, 'Semibold'), fill=(150, 142, 132), anchor='ms')
    f = D.font(16, 'Medium')
    segs = [('在第一项「相机开关」切到「', D.SUB), ('开', D.GOLD), ('」，再上卷', D.SUB)]
    x = (C.PX0 + C.PX1) / 2 - sum(f.getlength(t) for t, _ in segs) / 2
    for t, c in segs:
        d.text((x, 272), t, font=f, fill=c, anchor='ls')
        x += f.getlength(t)
    return [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')]


def confirm_off(im, d):
    box = (C.PX0 - 8, 100, C.PX1 + 8, 330)
    d.rounded_rectangle(box, 10, fill=(30, 22, 18), outline=(150, 70, 52), width=2)
    cx = (C.PX0 + C.PX1) / 2
    d.text((cx, 160), '关闭 AWWW 相机？', font=D.font(26, 'Semibold'), fill=D.INK, anchor='ms')
    d.text((cx, 206), '这一卷还没拍完', font=D.font(18, 'Medium'), fill=D.TEXT2, anchor='ms')
    d.text((cx, 236), '关闭后本卷进度将作废', font=D.font(18, 'Semibold'), fill=(236, 120, 96), anchor='ms')
    d.text((cx, 294), 'OK 确认关闭 · 其他键取消', font=D.font(16, 'Medium'), fill=D.GOLD, anchor='ms')
    return [('OK', '确认关闭'), ('←→', '取消'), ('DISP', '返回')]


def load_dialog(active, sel):
    """V13 装卷确认页 D0<1 胶片 / 2 收藏><A 选中「装」/ B 选中「不装」>：卷盒和品牌片名位置留面板底色（固件盖 KnnA.CAN，和「当前胶卷」页同位）"""
    im, d = D.new_page()
    C.header(d, active)
    D.row(d, (D.M, 76, 208, 132), '装卷', True)
    C.panel(d)
    x = NAME_BOX[0]
    d.text((x, 206), '是否装入这一卷？', font=D.font(22, 'Semibold'), fill=D.INK, anchor='ls')
    d.text((x, 236), '一卷 36 张，从第 1 张开始', font=D.font(15, 'Medium'), fill=D.TEXT2, anchor='ls')
    for k, (label, bx) in enumerate((('装', x), ('不装', x + 110))):
        box = (bx, 256, bx + 96, 300)
        if k == sel:
            d.rounded_rectangle(box, 8, fill=D.GOLD)
            col = (24, 20, 16)
        else:
            d.rounded_rectangle(box, 8, outline=(110, 103, 95), width=2)
            col = D.TEXT2
        d.text(((box[0] + box[2]) / 2, 286), label, font=D.font(20, 'Semibold'), fill=col, anchor='ms')
    f = D.font(15, 'Medium')
    d.text((C.PX0 + 4, 346), '装上以后要拍满 36 张才能回看、换卷；', font=f, fill=D.SUB, anchor='ls')
    d.text((C.PX0 + 4, 372), '中途关掉 AWWW 相机，这一卷作废。', font=f, fill=D.SUB, anchor='ls')
    D.footer(d, [('←→', '装 / 不装'), ('OK', '确定'), ('DISP', '不装')])
    return im


def dialog_pages():
    return {f'D0{t}{chr(65 + sel)}': load_dialog(active, sel)
            for t, active in ((1, OLD2NEW[1]), (2, OLD2NEW[0])) for sel in (0, 1)}


def cam_pages():
    return {
        'C01A': cam_page(0, False, lambda im, d: C.p_switch(im, d, False)),
        'C01B': cam_page(0, True, lambda im, d: C.p_switch(im, d, True)),
        'C01C': cam_page(0, True, confirm_off),
        'C02A': cam_page(1, True, lambda im, d: C.p_roll(im, d, 'none')),
        'C02B': roll_template('ready'),
        'C02C': roll_template('full'),
        'C02D': cam_page(1, False, off_roll),
        'C03A': cam_page(2, False, C.p_howto),
        'C03B': cam_page(2, True, C.p_howto),
        'C04A': cam_page(3, False, C.p_rules),
        'C04B': cam_page(3, True, C.p_rules),
    }


# ---------------------------------------------------------------- 关机画面
def sd_template(sel, variant='ok'):
    """左栏第一行右侧小字由固件画（先画成空）。sel = 0：选择画面底版，图 / 计数 / 点 / 名字 / 状态全部固件画"""
    im, d = D.new_page()
    C.header(d, TAB_SD)
    for j, name in enumerate(C.SD_ITEMS):
        y = 76 + j * 64
        D.row(d, (D.M, y, 208, y + 56), name, sel == j)
    C.panel(d)
    if sel == 0:
        C.title(d, 122, '选择画面')
        foot = {'ok': [('↑↓', '选条目'), ('←→', '选图'), ('OK', '设为关机画面'), ('DISP', '返回')],
                'cur': [('↑↓', '选条目'), ('←→', '选图'), ('DISP', '返回')],
                'none': [('↑↓', '选条目'), ('DISP', '返回')]}[variant]
        D.footer(d, foot)
        return im
    full = C.sd_page(sel)                     # 怎么导入 / 注意事项：右边面板照预览
    im.paste(full.crop((C.PANEL[0], C.PANEL[1], C.PANEL[2] + 1, C.PANEL[3] + 1)), (C.PANEL[0], C.PANEL[1]))
    im.paste(full.crop((0, D.FOOT, D.W, D.H)), (0, D.FOOT))
    return im


def sd_pages():
    return {'G01A': sd_template(0, 'ok'), 'G01B': sd_template(0, 'cur'), 'G01C': sd_template(0, 'none'),
            'G02A': sd_template(1), 'G03A': sd_template(2)}


# ---------------------------------------------------------------- 收藏顶栏叠加（V10 overlay 照做一份）
def overlays12():
    import design_v10 as D10
    with tempfile.TemporaryDirectory() as td:
        (Path(td) / 'src').mkdir()
        lab0 = D10.LAB
        D10.LAB = Path(td)
        try:
            D10.overlays()
        finally:
            D10.LAB = lab0
        blob = (Path(td) / 'src/awww10_overlay.bin').read_bytes()
        inc = (Path(td) / 'src/awww10_overlay.inc').read_text()
    (LAB / 'src/awww13_overlay.bin').write_bytes(blob)
    (LAB / 'src/awww13_overlay.inc').write_text(inc.replace('tools/design_v10.py 生成', 'tools/pages13.py 生成（design_v10.overlays + 六标签顶栏）'))
    return len(blob)


def card_pages():
    OUT.mkdir(parents=True, exist_ok=True)
    for f in OUT.glob('*.png'):
        f.unlink()
    pages, blocks = {}, {}
    old = json.loads((SRC11 / 'blocks.json').read_text())
    for name, bl in old.items():
        if name[0] in 'RA':
            pages[name] = repaint_header(Image.open(SRC11 / f'{name}.png').convert('RGB'), 2 if name[0] == 'R' else 5)
            blocks[name] = bl
    sample = [list(D9.SAMPLE_BOX)]
    for i, (_, levels, *_) in enumerate(D11.TEX_ITEMS):
        for lv in range(len(levels)):
            pages[f'S0{i + 1}{chr(65 + lv)}'] = D11.tex_page(i, lv)
            blocks[f'S0{i + 1}{chr(65 + lv)}'] = sample
        for lv in range(1 if i == D11.ASPECT else len(levels)):
            pages[f'S1{i + 1}{chr(65 + lv)}'] = D11.tex_page(i, lv, cam32=False)
            blocks[f'S1{i + 1}{chr(65 + lv)}'] = [] if i == D11.ASPECT else sample
    pages['S0VA'] = D11.movie_page()
    blocks['S0VA'] = []
    pages['S0RA'] = D11.raw_page()
    blocks['S0RA'] = []
    for lv in range(8):
        pages[f'S24{chr(65 + lv)}'] = movie_tex_page5(lv)
        blocks[f'S24{chr(65 + lv)}'] = sample
    pages['M01A'] = D12.roll_busy_page()
    blocks['M01A'] = []
    for name, im in {**cam_pages(), **sd_pages(), **dialog_pages()}.items():
        pages[name] = im
        blocks[name] = []
    for name, im in pages.items():
        im.save(OUT / f'{name}.png')
    (OUT / 'blocks.json').write_text(json.dumps(blocks, indent=0))
    return pages


def cans():
    sizes = []
    for film in sorted(EDGE):
        data = can_file(film)
        (OUT / f'K{film:02d}A.CAN').write_bytes(data)
        sizes.append(len(data))
    return len(sizes), max(sizes)


def preview(pages):
    names = [n for n in pages if n[0] in 'CGM'] + ['R05A', 'A01A', 'S01B', 'S24C', 'S0RA']
    cols = 3
    sheet = Image.new('RGB', (D.W * cols, (D.H + 36) * -(-len(names) // cols)), (10, 10, 10))
    sd = ImageDraw.Draw(sheet)
    for k, n in enumerate(names):
        x, y = (k % cols) * D.W, (k // cols) * (D.H + 36)
        sd.text((x + D.W / 2, y + 26), n, font=D.font(20, 'Medium'), fill=(220, 210, 190), anchor='ms')
        sheet.paste(pages[n], (x, y + 36))
    p = LAB / 'work/v13/AWWW相机/卡上页面_六标签.png'
    sheet.save(p)
    return p


if __name__ == '__main__':
    pages = card_pages()
    print(len(pages), '页 →', OUT)
    print('卷盒文件', cans())
    print('收藏叠加', overlays12(), '字节')
    print(preview(pages))
