"""V12「AWWW相机」标签页（机主 2026-11-29：一卷 36 张不属于质感，是独立于原厂的相机程序 → 单独标签，名字叫 AWWW相机；
"一卷 36 张"放进说明里）。预览阶段：只出图，不进卡、不进固件。

标签顺序（待机主定，先按建议）：AWWW相机 收藏 胶片 质感 关于。
版式同「关于」页：左边一列条目，右边大面板随条目变。
  0 相机开关：AWWW 相机 ◀ 关 / 开 ▶ + 介绍
  1 当前胶卷：卷盒 + 胶片名 + 已拍 N / 36 + 36 格片条 + 状态（未上卷 / 待拍摄 / 待过片 / 已拍满）
  2 怎么拍：四步
  3 拍摄规则
用法：.venv/bin/python -I tools/design_cam13.py   → work/v13/AWWW相机/标签页预览.png（和各张单页）
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import canister_art_v9 as CA9
from build_awww import LAB
from make_roll13 import EDGE

OUT = LAB / 'work/v13/AWWW相机'
TABS = ['AWWW相机', '收藏', '胶片', '质感', '关机', '关于']   # 机主：关机画面单独一个标签，放质感后面、关于前面；2026-11-29 标签名缩成「关机」
ITEMS = ['相机开关', '当前胶卷', '怎么拍', '拍摄规则']   # 机主：取景片边那一栏不要
PANEL = D.PANEL_BOX                     # (228, 76, 696, 416)
PX0, PX1 = D.PX0, D.PX1
RED, GREEN, AMBER = (226, 84, 62), (60, 190, 110), (214, 150, 70)
DARK = (22, 21, 19)


TAB_FONT, TAB_GAP = 24, 22      # 六个标签：28 号会排到 x≈666 压住胶片页右上角页码（约 100 宽），改 24 号、间距 22（排到 x≈555）
TAB_CLEAR_X = 580               # 重画旧页面顶栏时只清这块左边（右边是页码）


def header(d, active, counter=None):
    x = D.M
    f = D.font(TAB_FONT, 'Semibold')
    for k, name in enumerate(TABS):
        w = f.getlength(name)
        d.text((x, 39), name, font=f, fill=D.INK if k == active else D.DIM, anchor='ls')
        if k == active:
            d.rectangle((x, 52, x + w - 1, 54), fill=D.GOLD)
        x += w + TAB_GAP
    d.line((0, D.HEAD, D.W, D.HEAD), fill=D.LINE)
    if counter is not None:
        D.draw_counter(d, *counter)


def left_rows(d, sel, on):
    for j, name in enumerate(ITEMS):
        y = 76 + j * 64
        box = (D.M, y, 208, y + 56)
        if j == 0:
            D.row(d, box, name, sel == 0)
            # 开关状态小字（行内右侧）
            d.text((200, y + 36), '开' if on else '关', font=D.font(17, 'Semibold'),
                   fill=D.GOLD if on else D.SUB, anchor='rs')
        else:
            D.row(d, box, name, sel == j)


def panel(d):
    d.rounded_rectangle(PANEL, 10, fill=D.PANEL, outline=D.PANEL_LINE)


def title(d, y, text, sub=None):
    tf = D.font(28, 'Semibold')
    d.text((PX0, y), text, font=tf, fill=D.INK, anchor='ls')
    if sub:
        d.text((PX0 + tf.getlength(text) + 12, y), sub, font=D.font(17, 'Semibold'), fill=D.GOLD, anchor='ls')


def lamp(im, cx, cy, color, r=6):
    g = Image.new('RGBA', im.size, (0, 0, 0, 0))
    gd = ImageDraw.Draw(g)
    for k in range(6, 0, -1):
        gd.ellipse((cx - r - k * 2, cy - r - k * 2, cx + r + k * 2, cy + r + k * 2), fill=color + (int(14 * (7 - k)),))
    im.paste(Image.alpha_composite(im.convert('RGBA'), g).convert('RGB'))
    d = ImageDraw.Draw(im)
    d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=color)
    d.ellipse((cx - r * .45, cy - r * .55, cx - r * .05, cy - r * .15), fill=tuple(min(255, v + 90) for v in color))


def toggle(d, x, y, on, labels=('关', '开')):
    """大号开关：圆角胶囊，左右两档（默认「关」「开」），当前那一边亮"""
    w, h = 200, 46
    d.rounded_rectangle((x, y, x + w, y + h), 23, fill=DARK, outline=D.PANEL_LINE, width=2)
    half = (x + 4, y + 4, x + w / 2 - 2, y + h - 4) if not on else (x + w / 2 + 2, y + 4, x + w - 4, y + h - 4)
    d.rounded_rectangle(half, 19, fill=D.SEL_FILL, outline=D.GOLD, width=2)
    f = D.font(20, 'Semibold')
    d.text((x + w / 4, y + h / 2 + 7), labels[0], font=f, fill=D.SUB if on else D.GOLD, anchor='ms')
    d.text((x + 3 * w / 4, y + h / 2 + 7), labels[1], font=f, fill=D.GOLD if on else D.SUB, anchor='ms')
    D.tri(d, x - 14, y + h / 2, True, D.GOLD, 6)
    D.tri(d, x + w + 14, y + h / 2, False, D.GOLD, 6)


def bullets(d, y, lines, size=17, lh=30, x=None, color=None):
    x = PX0 if x is None else x
    f = D.font(size, 'Medium')
    for line in lines:
        segs = line if isinstance(line, list) else [(line, color or D.TEXT2)]
        d.ellipse((x, y - 9, x + 6, y - 3), fill=D.GOLD)
        xx = x + 16
        for t, c in segs:
            d.text((xx, y), t, font=f, fill=c, anchor='ls')
            xx += f.getlength(t)
        y += lh
    return y


def can_img(n, h):
    a = CA9.sprite(n)
    im = Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), 'RGBA')
    im = im.crop(im.getchannel('A').point(lambda v: 255 if v > 8 else 0).getbbox())
    return im.resize((int(im.width * h / im.height), h), Image.LANCZOS)


def strip36(d, x, y, shot, wait):
    """36 格小片条：已拍 = 暖白格，当前待过片那格 = 红框，没拍 = 暗格；每 6 格一组"""
    cw, ch, gap = 8, 16, 2
    xx = x
    for k in range(36):
        if k and k % 6 == 0:
            xx += 5
        box = (xx, y, xx + cw, y + ch)
        if k < shot:
            d.rectangle(box, fill=(232, 224, 210))
        else:
            d.rectangle(box, fill=(44, 41, 37))
        if wait and k == shot - 1:
            d.rectangle((box[0] - 1, box[1] - 1, box[2] + 1, box[3] + 1), outline=RED, width=2)
        xx += cw + gap
    return xx


def p_switch(im, d, on):
    title(d, 122, 'AWWW 相机')
    d.text((PX0, 164), '把 GR 变成一台胶片机。', font=D.font(20, 'Semibold'), fill=D.GOLD, anchor='ls')
    D.paragraphs(d, 178, [
        '选一卷胶片装进相机，一卷 36 张。每拍一张都要过片，拍满一整卷才能回看照片。',
        '没有删除，也没有回看——按下快门之前，多想一秒。',
    ], size=17, lh=27, gap=10)
    d.line((PX0, 300, PX1, 300), fill=D.PANEL_LINE)
    toggle(d, (PX0 + PX1) / 2 - 100, 330, on)          # 机主：开关旁不加注释（不开也能用胶片 / 质感，写在规则里）
    return [('↑↓', '选条目'), ('←→', '开 / 关'), ('ADJ', '切页'), ('DISP', '返回')]


def empty_can(d, x, y, h):
    """空卷位：一个虚线描出来的卷盒轮廓（盖子 + 卷身），暗灰，表示这里该放一卷"""
    w = h * .52
    col = (78, 73, 66)

    def dash_rect(x0, y0, x1, y1, r):
        for xx in np.arange(x0 + r, x1 - r, 9):
            d.line((xx, y0, min(xx + 5, x1 - r), y0), fill=col, width=2)
            d.line((xx, y1, min(xx + 5, x1 - r), y1), fill=col, width=2)
        for yy in np.arange(y0 + r, y1 - r, 9):
            d.line((x0, yy, x0, min(yy + 5, y1 - r)), fill=col, width=2)
            d.line((x1, yy, x1, min(yy + 5, y1 - r)), fill=col, width=2)
        for cx, cy, a0 in ((x0 + r, y0 + r, 180), (x1 - r, y0 + r, 270), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90)):
            d.arc((cx - r, cy - r, cx + r, cy + r), a0, a0 + 90, fill=col, width=2)
    cx = x + w / 2
    dash_rect(cx - w * .16, y, cx + w * .16, y + h * .08, 3)              # 轴头
    dash_rect(x, y + h * .08, x + w, y + h, 10)                            # 卷身
    d.text((cx, y + h * .58), '36', font=D.font(22, 'Semibold'), fill=col, anchor='ms')
    d.text((cx, y + h * .58 + 22), 'EXP', font=D.font(12, 'Semibold'), fill=col, anchor='ms')


def p_roll(im, d, state, film=5, shot=12):
    """state: none / ready / wait / full。左：卷盒（空 = 虚线卷位）；右：品牌、胶片名、已拍 N / 36；下：36 格片条 + 状态一行"""
    from PIL import ImageFont
    n = 0 if state == 'none' else 36 if state == 'full' else shot
    big, small = ImageFont.truetype(D.STAMP_FONT, 60), ImageFont.truetype(D.STAMP_FONT, 28)
    x = PX0 + 148
    if state == 'none':
        empty_can(d, PX0 + 22, 104, 188)
        d.text((x, 136), '还没有上卷', font=D.font(26, 'Semibold'), fill=D.INK, anchor='ls')
        f16 = D.font(16, 'Medium')
        for yy, segs in ((176, [('在', D.TEXT2), ('胶片', D.GOLD), ('或', D.TEXT2), ('收藏', D.GOLD), ('页选一卷，', D.TEXT2)]),
                         (202, [('按 ', D.TEXT2), ('OK', D.GOLD), (' 上卷，从第 1 张开始拍。', D.TEXT2)])):
            xx = x
            for t, c in segs:
                d.text((xx, yy), t, font=f16, fill=c, anchor='ls')
                xx += f16.getlength(t)
        d.text((x, 270), '0', font=big, fill=(78, 73, 66), anchor='ls')
        d.text((x + big.getlength('0') + 8, 270), '/ 36', font=small, fill=(78, 73, 66), anchor='ls')
    else:
        c = can_img(film, 196)
        im.paste(c, (PX0 + 4 + (128 - c.width) // 2 if c.width < 128 else PX0 + 4, 98), c)
        x = max(x, PX0 + c.width + 22)
        brand, name = EDGE[film].split('  ', 1)
        d.text((x, 120), brand, font=D.font(15, 'Semibold'), fill=D.SUB, anchor='ls')
        d.text((x, 152), name, font=D.font(25, 'Semibold'), fill=D.INK, anchor='ls')
        d.text((x, 206), '已拍', font=D.font(14, 'Medium'), fill=D.SUB, anchor='ls')
        d.text((x, 270), str(n), font=big, fill=D.INK, anchor='ls')
        d.text((x + big.getlength(str(n)) + 8, 270), '/ 36', font=small, fill=D.SUB, anchor='ls')
    strip36(d, PX0 + 4, 322, n, state == 'wait')
    label, color, hint = {'none': ('未上卷', (110, 103, 95), '相机是空的，等你装一卷'),
                          'ready': ('待拍摄', GREEN, f'下一张：第 {n + 1} 张'),
                          'wait': ('待过片', RED, '右拨 ADJ 过片，再拍下一张'),
                          'full': ('已拍满', RED, '可以回放看片了；再选一卷按 OK 上卷')}[state]
    lamp(im, PX0 + 9, 383, color, 6)
    d = ImageDraw.Draw(im)
    f = D.font(18, 'Semibold')
    d.text((PX0 + 24, 390), label, font=f, fill=D.INK, anchor='ls')
    d.text((PX0 + 24 + f.getlength(label) + 14, 390), hint, font=D.font(16, 'Medium'),
           fill=D.SUB if state == 'none' else D.GOLD, anchor='ls')
    foot = [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')]
    if state in ('none', 'full'):
        foot.insert(1, ('OK', '去胶片页上卷' if state == 'none' else '去胶片页换卷'))
    return foot


def p_howto(im, d):
    title(d, 122, '怎么拍')
    steps = [('1', '打开开关', '本页第一项，←→ 切到「开」'),
             ('2', '上卷', '在胶片页或收藏页选一卷，按 OK 选「装」，从第 1 张开始'),
             ('3', '拍一张，过一张', '按下快门后，右拨 ADJ 过片'),
             ('4', '拍满 36 张', '这一卷完成：回放看片，再上下一卷')]
    y = 160
    for k, (num, head, body) in enumerate(steps):
        d.ellipse((PX0, y - 20, PX0 + 28, y + 8), outline=D.GOLD, width=2)
        d.text((PX0 + 14, y + 1), num, font=D.font(17, 'Semibold'), fill=D.GOLD, anchor='ms')
        d.text((PX0 + 42, y), head, font=D.font(19, 'Semibold'), fill=D.INK, anchor='ls')
        d.text((PX0 + 42, y + 26), body, font=D.font(15, 'Medium'), fill=D.TEXT2, anchor='ls')
        if k < 3:
            d.line((PX0 + 14, y + 12, PX0 + 14, y + 40), fill=(80, 74, 66), width=2)
        y += 60
    return [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')]


def p_rules(im, d):
    title(d, 122, '拍摄规则')
    y = 162
    for head, lines in (('拍满之前', [
            [('不能回放', D.GOLD), ('，也进不了原厂菜单；AWWW 菜单照常用', D.TEXT2)],
            [('不能换卷', D.GOLD), ('；中途关掉开关，这一卷作废（会先问你）', D.TEXT2)],
            '待过片时只能右拨 ADJ 过片，或按 OK 开菜单']),
            ('另外', [
            [('一次一张', D.GOLD), ('：连拍、自拍定时会关掉；不能录像', D.TEXT2)],
            'U1–U3 档不能拍，请用 P / Av / Tv / M',
            '关机进度保留，开机提示「继续拍摄 · N / 36」',
            [('不开启 AWWW 相机，', D.TEXT2), ('胶片与质感也可配合原相机使用', D.GOLD)]])):
        d.text((PX0, y), head, font=D.font(15, 'Semibold'), fill=D.SUB, anchor='ls')
        y = bullets(d, y + 27, lines, size=16, lh=27) + 6
    return [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')]


def page(sel, on=True, roll='ready'):
    im, d = D.new_page()
    header(d, 0)
    left_rows(d, sel, on)
    panel(d)
    if sel == 0:
        foot = p_switch(im, d, on)
    elif sel == 1:
        foot = p_roll(im, d, roll)
    elif sel == 2:
        foot = p_howto(im, d)
    else:
        foot = p_rules(im, d)
    d = ImageDraw.Draw(im)
    D.footer(d, foot)
    return im


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    pages = [('开关·关', page(0, False)), ('开关·开', page(0, True)), ('当前胶卷·未上卷', page(1, True, 'none')),
             ('当前胶卷·待拍摄', page(1, True, 'ready')), ('当前胶卷·待过片', page(1, True, 'wait')),
             ('当前胶卷·已拍满', page(1, True, 'full')), ('怎么拍', page(2)), ('拍摄规则', page(3))]
    cols, lab_h = 2, 40
    sheet = Image.new('RGB', (D.W * cols, (D.H + lab_h) * ((len(pages) + 1) // cols)), (10, 10, 10))
    sd = ImageDraw.Draw(sheet)
    for k, (name, im) in enumerate(pages):
        if im is None:
            continue
        x, y = (k % cols) * D.W, (k // cols) * (D.H + lab_h)
        sd.text((x + D.W / 2, y + 28), name, font=D.font(20, 'Medium'), fill=(220, 210, 190), anchor='ms')
        sheet.paste(im, (x, y + lab_h))
        im.save(OUT / f'{k + 1:02d}_{name}.png')
    sheet.save(OUT / '标签页预览.png')
    print(OUT / '标签页预览.png')


if __name__ == '__main__':
    main()


# ---------------------------------------------------------------- 「关机画面」标签（机主 2026-11-29：单独标签，质感后面、关于前面，和 AWWW相机 一样有详细介绍）
import design_v11 as D11
import design_v9 as D9

SD_TAB = TABS.index('关机')
SD_ITEMS = ['选择画面', '怎么导入', '注意事项']   # 机主 2026-11-29：卡上单独文件夹、多张导入、本页左右选 + OK 配置
SD_DIR = 'AWWW_SHUTDOWN'
SD_PICS = ['hdf', 'grain', 'aspect', 'stamp']


def sd_photo(key, w, h):
    return Image.fromarray(D9.src_img(key, (w * 2, h * 2))).resize((w, h), Image.LANCZOS)


def sd_left(d, sel, cur_label):
    for j, name in enumerate(SD_ITEMS):
        y = 76 + j * 64
        box = (D.M, y, 208, y + 56)
        D.row(d, box, name, sel == j)
        if j == 0:
            d.text((200, y + 36), cur_label, font=D.font(15, 'Semibold'), fill=D.GOLD, anchor='rs')


def sd_pick(im, d, idx, total, conf):
    """idx 0 = 原厂，1..total-1 = 导入的图；conf = 已配置的那一项"""
    title(d, 122, '选择画面')
    nf = D.font(18, 'Semibold')
    if idx == 0:                                   # 计数只数导入的图；原厂那一项显示「原厂」
        d.text((PX1, 122), '原厂', font=nf, fill=D.GOLD, anchor='rs')
    else:
        w_tot = D.font(18, 'Medium').getlength(f' / {total - 1}')
        d.text((PX1, 122), f' / {total - 1}', font=D.font(18, 'Medium'), fill=D.SUB, anchor='rs')
        d.text((PX1 - w_tot, 122), f'{idx}', font=nf, fill=D.GOLD, anchor='rs')
    pw, ph = 300, 200
    cx = (PX0 + PX1) // 2
    x0, y0 = cx - pw // 2, 140
    on = idx == conf
    d.rounded_rectangle((x0 - 4, y0 - 4, x0 + pw + 4, y0 + ph + 4), 6, fill=(8, 8, 8),
                        outline=D.GOLD if on else D.PANEL_LINE, width=2)
    if idx == 0:
        d.text((cx, y0 + ph / 2 + 2), '原厂画面', font=D.font(24, 'Semibold'), fill=(150, 142, 132), anchor='ms')
        d.text((cx, y0 + ph / 2 + 30), '关机时显示相机自带的画面', font=D.font(14, 'Medium'), fill=D.SUB, anchor='ms')
    else:
        im.paste(sd_photo(SD_PICS[idx % len(SD_PICS)], pw, ph), (x0, y0))
        d = ImageDraw.Draw(im)
    if total > 1:
        D.tri(d, x0 - 22, y0 + ph / 2, True, D.GOLD, 8)
        D.tri(d, x0 + pw + 22, y0 + ph / 2, False, D.GOLD, 8)
    # 位置点
    n = min(total, 21)
    sx = cx - (n - 1) * 7
    for k in range(n):
        r = 3 if k != idx else 4
        col = D.GOLD if k == idx else (90, 84, 76)
        d.ellipse((sx + k * 14 - r, 360 - r, sx + k * 14 + r, 360 + r), fill=col)
    # 名字 + 状态
    name = '原厂画面' if idx == 0 else f'第 {idx} 张'
    sub = '相机自带' if idx == 0 else f'R00{1230 + idx * 7}.JPG · 720 × 480'
    nf2 = D.font(19, 'Semibold')
    d.text((PX0, 396), name, font=nf2, fill=D.INK, anchor='ls')
    d.text((PX0 + nf2.getlength(name) + 12, 396), sub, font=D.font(14, 'Medium'), fill=D.SUB, anchor='ls')
    pf = D.font(16, 'Semibold')
    lab = '已配置' if on else '未配置'
    lw = pf.getlength(lab) + (50 if on else 28)
    box = (PX1 - lw, 376, PX1, 404)
    if on:
        d.rounded_rectangle(box, 14, fill=D.SEL_FILL, outline=D.GOLD, width=2)
        cx0 = box[0] + 13
        d.line((cx0, 390, cx0 + 4, 395, cx0 + 12, 384), fill=D.GOLD, width=3, joint='curve')
        d.text((box[0] + 34, 396), lab, font=pf, fill=D.GOLD, anchor='ls')
    else:
        d.rounded_rectangle(box, 14, fill=DARK, outline=D.PANEL_LINE, width=1)
        d.text(((box[0] + box[2]) / 2, 396), lab, font=pf, fill=D.SUB, anchor='ms')
    if total == 1:
        d.text((cx, 360 + 6), '', font=pf)
    foot = [('↑↓', '选条目')]
    if total > 1:
        foot.append(('←→', '选图'))
    if not on:
        foot.append(('OK', '设为关机画面'))
    foot.append(('DISP', '返回'))
    return foot


def sd_page(sel, idx=3, total=11, conf=3):
    im, d = D.new_page()
    header(d, SD_TAB)
    sd_left(d, sel, '原厂' if conf == 0 else f'第 {conf} 张')
    panel(d)
    foot = [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')]
    if sel == 0:
        foot = sd_pick(im, d, idx, total, conf)
        if total == 1:
            d = ImageDraw.Draw(im)
            d.rectangle((PX0, 350, PX1, 372), fill=D.PANEL)
            f = D.font(14, 'Medium')
            t1, t2, t3 = '还没有导入的图：卡上 ', SD_DIR, ' 放 JPG 即可'
            x = (PX0 + PX1) / 2 - (f.getlength(t1 + t2 + t3)) / 2
            for t, c in ((t1, D.SUB), (t2, D.GOLD), (t3, D.SUB)):
                d.text((x, 366), t, font=f, fill=c, anchor='ls')
                x += f.getlength(t)
    elif sel == 1:
        title(d, 122, '怎么导入')
        d.text((PX0, 160), '关机那一下，留给你自己的照片。', font=D.font(19, 'Semibold'), fill=D.GOLD, anchor='ls')
        steps = [('1', '放进文件夹（不用改名）', [('卡根目录建 ', D.TEXT2), (SD_DIR, D.GOLD), (' 文件夹，JPG 放进去', D.TEXT2)]),
                 ('2', '打开 AWWW 菜单', [('自动扫描：新图导入机内，卡上删掉的机内也删', D.TEXT2)]),
                 ('3', '选一张，按 OK', [('「选择画面」里 ←→ 挑，OK 设为关机画面', D.TEXT2)])]
        y = 214
        bf = D.font(15, 'Medium')
        for k, (num, head, body) in enumerate(steps):
            d.ellipse((PX0, y - 20, PX0 + 28, y + 8), outline=D.GOLD, width=2)
            d.text((PX0 + 14, y + 1), num, font=D.font(17, 'Semibold'), fill=D.GOLD, anchor='ms')
            d.text((PX0 + 42, y), head, font=D.font(19, 'Semibold'), fill=D.INK, anchor='ls')
            xx = PX0 + 42
            for t, c in body:
                d.text((xx, y + 26), t, font=bf, fill=c, anchor='ls')
                xx += bf.getlength(t)
            if k < len(steps) - 1:
                d.line((PX0 + 14, y + 12, PX0 + 14, y + 52), fill=(80, 74, 66), width=2)
            y += 64
        d.text((PX0, 404), '图存在机内：格式化卡、拔卡，关机画面照常。', font=D.font(15, 'Medium'), fill=D.SUB, anchor='ls')
    else:
        title(d, 122, '注意事项')
        bullets(d, 166, [
            [('建议 ', D.TEXT2), ('3:2 横图、720 × 480、单张 400 KB 以内', D.GOLD)],
            '这台 GR IIIx 拍的照片原样放进去就行',
            '机内最多存 20 张，按文件名排序',
            [('卡上', D.TEXT2), ('没有这个文件夹', D.GOLD), ('时，机内的图不动', D.TEXT2)],
            '配置的图被删掉或读不出来，关机照原厂显示',
            '只换关机那一下的画面，不影响拍照和其他功能',
        ], size=16, lh=36)
    d = ImageDraw.Draw(im)
    D.footer(d, foot)
    return im



def tex_page5(item, level):
    """质感页回到五项（关机图搬去单独标签），只是标签栏多了一个"""
    im = D11.tex_page(item, level)
    d = ImageDraw.Draw(im)
    d.rectangle((0, 0, D.W, D.HEAD - 1), fill=D.BG)
    header(d, 3)
    return im


def sheet_all():
    pages = [('AWWW相机 · 开关', page(0, True)), ('AWWW相机 · 当前胶卷', page(1, True, 'ready')),
             ('AWWW相机 · 怎么拍', page(2)), ('AWWW相机 · 拍摄规则', page(3)),
             ('质感（五项）', tex_page5(0, 1)),
             ('关机画面 · 选择（已配置）', sd_page(0, 3, 11, 3)), ('关机画面 · 选择（未配置）', sd_page(0, 5, 11, 3)),
             ('关机画面 · 选择（原厂）', sd_page(0, 0, 11, 3)), ('关机画面 · 选择（机内没有图）', sd_page(0, 0, 1, 0)),
             ('关机画面 · 怎么导入', sd_page(1)), ('关机画面 · 注意事项', sd_page(2))]
    cols, lab_h = 2, 40
    rows = (len(pages) + 1) // cols
    sheet = Image.new('RGB', (D.W * cols, (D.H + lab_h) * rows), (10, 10, 10))
    sd = ImageDraw.Draw(sheet)
    for k, (name, im) in enumerate(pages):
        x, y = (k % cols) * D.W, (k // cols) * (D.H + lab_h)
        sd.text((x + D.W / 2, y + 28), name, font=D.font(20, 'Medium'), fill=(220, 210, 190), anchor='ms')
        sheet.paste(im, (x, y + lab_h))
        im.save(OUT / f'S{k + 1:02d}_{name.replace(" · ", "_")}.png')
    sheet.save(OUT / '整体预览_AWWW相机与关机画面.png')
    print(OUT / '整体预览_AWWW相机与关机画面.png')


if __name__ == '__main__' and '--all' in sys.argv:
    sheet_all()
