"""V11 一卷 36 张 · 片边方案（机主定：灰色、更透明）的信息视觉优化（只出图，不进固件）。
在 tools/roll_mock11c.py 片边基础上：
  · 片边印字照真胶片：KODAK PORTRA 400 + DX 条码细竖线 + ▶ 帧号 / 半帧号（7 7A 8 8A 9），当前帧最亮、下面一道细刻线；
    帧与帧之间有细分隔刻线；右端 “/ 36 EXP” 说明一卷多少张；
  · 卷盒口那截片头保持原色、不透明；
  · 左上状态：灯 + 状态字放进一条极淡的胶囊里；待过片时右边一个小的“ADJ 拨轮”图示 + “拨一下过片”；
  · 拍满：片边中间换成“已拍满 · 请换卷”，大号 36 / 36；
三种状态：待拍摄 / 待过片 / 拍满。
用法：.venv/bin/python -I tools/roll_mock11d.py   输出 work/v11/片边信息优化.png
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
import roll_mock11c as M
from roll_mock11c import P, S, W, H, CREAM, GOLD, AMBER, RED, GREEN, pf, hn, din, layer, live, vgrad, lamp
from build_awww import LAB
from retext import FONT, FACES

OUT = LAB / 'work/v11/片边信息优化.png'
TOP, BOT = 410, 470


def gray_can(h):
    """桶图原样：卷盒口出来的那截片头保持原色、不透明（机主定）"""
    return M.can(h)


def strip(img):
    h = P(BOT)[0] - P(TOP)[0]
    t = np.linspace(0, 1, h)[:, None]
    base = np.zeros((h, img.width, 4), np.float64)
    base[..., 0] = base[..., 1] = base[..., 2] = (70 - 16 * t)
    base[..., 3] = 85
    sheen = np.exp(-((t - 0.2) / 0.07) ** 2) * 30
    base[..., :3] += sheen[:, :, None]
    st = Image.fromarray(np.clip(base, 0, 255).astype(np.uint8))
    m = Image.new('L', st.size, 255)
    md = ImageDraw.Draw(m)
    for x in range(96, W + 20, 22):
        for yy in (TOP + 5, BOT - 14):
            md.rounded_rectangle(P(x, yy - TOP, x + 12, yy - TOP + 9), radius=int(2.2 * S), fill=0)
    st.putalpha(Image.fromarray(np.minimum(np.array(st.getchannel('A')), np.array(m))))
    lay = layer(img)
    lay.alpha_composite(st, (0, P(TOP)[0]))
    d = ImageDraw.Draw(lay)
    d.line(P(0, TOP, W, TOP), fill=(255, 255, 255, 60), width=S)
    d.line(P(0, BOT, W, BOT), fill=(0, 0, 0, 90), width=S)
    img.alpha_composite(lay)


def print_layer(img, draw_fn):
    pr = layer(img)
    draw_fn(ImageDraw.Draw(pr))
    a = pr.getchannel('A').filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(1.2 * S))
    dark = Image.new('RGBA', img.size, (0, 0, 0, 255))
    dark.putalpha(a.point(lambda v: int(v * 0.9)))
    img.alpha_composite(dark)
    M.glow(img, pr, 1.4, 0.8)


PHI = 0.618
L_TXT, R_TXT = 112, W - 22            # 片边印字区（卷盒右边到右端）
CY = (TOP + 14 + BOT - 14) / 2        # 上下两排齿孔之间的中线
CUR = (255, 246, 226)                 # 当前帧：暖白，和琥珀色印字区分


def put(d, x, text, font, fill, anchor='l'):
    """按大写字 / 数字的字身高度居中到中线 CY 上，所有字号共用一条光学中线"""
    t, btm = font.getbbox('8', anchor='ls')[1], 0
    base = CY * S - t / 2                         # t 为负：字顶到基线的距离
    xa = {'l': 'ls', 'm': 'ms', 'r': 'rs'}[anchor]
    d.text((x * S, base), text, font=font, fill=fill, anchor=xa)


def adj_icon(img, cx, cy):
    """照 GR IIIx 机背的 ADJ. 拨杆画：机身黑底上一根横向小拨杆，两端防滑纹，右侧金色双箭头（只右拨过片）"""
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    d.rounded_rectangle(P(cx - 15, cy - 7, cx + 15, cy + 7), radius=int(7 * S), fill=(22, 22, 22, 255),
                        outline=(255, 255, 255, 40), width=S)
    d.rounded_rectangle(P(cx - 11, cy - 4, cx + 11, cy + 4), radius=int(4 * S), fill=(58, 58, 58, 255))
    d.rounded_rectangle(P(cx - 11, cy - 4, cx + 11, cy - 1), radius=int(2 * S), fill=(110, 110, 110, 255))
    for k in (-9, -7, -5, 5, 7, 9):
        d.line(P(cx + k, cy - 3, cx + k, cy + 3), fill=(20, 20, 20, 255), width=S)
    d.ellipse(P(cx - 2, cy - 2, cx + 2, cy + 2), fill=(150, 150, 150, 255))
    for k, al in ((19, 255), (25, 150)):          # 只朝右：右拨 ADJ 过片
        d.polygon([P(cx + k, cy - 4), P(cx + k, cy + 4), P(cx + k + 5, cy)], fill=GOLD + (al,))
    img.alpha_composite(lay)


def status_pill(img, color, label, hint=False):
    """右上角：灯 + 状态字；待过片时加 ADJ 拨杆图示 + 「拨一下过片」"""
    d0 = ImageDraw.Draw(img)
    f1, f2 = pf(15), pf(13, 'Regular')
    w1 = d0.textlength(label, font=f1) / S
    w2 = d0.textlength('右拨过片', font=f2) / S if hint else 0
    hgt, pad = 30, 14
    inner = 8 + 10 + w1 + ((14 + 1 + 14 + 45 + 8 + w2) if hint else 0)
    x1, y0 = W - 16, 14
    x0 = x1 - inner - 2 * pad
    cy = y0 + hgt / 2
    pill = layer(img)
    ImageDraw.Draw(pill).rounded_rectangle(P(x0, y0, x1, y0 + hgt), radius=int(hgt / 2 * S), fill=(10, 10, 10, 110),
                                           outline=(255, 255, 255, 28), width=S)
    img.alpha_composite(pill)
    x = x0 + pad
    lamp(img, x + 4, cy, color, 4.2)
    d = ImageDraw.Draw(img)
    x += 18
    d.text(P(x, cy), label, font=f1, fill=CREAM + (245,), anchor='lm')
    if hint:
        x += w1 + 14
        d.line(P(x, cy - 8, x, cy + 8), fill=(255, 255, 255, 50), width=S)
        x += 15
        adj_icon(img, x + 15, cy)
        x += 45 + 8
        d.text(P(x, cy), '右拨过片', font=f2, fill=GOLD + (240,), anchor='lm')


def frame_print(n):
    """片边印字：左 KODAK + DX 条码；当前帧落在印字区的黄金分割点（0.618）；右端 / 36 EXP；
    所有字共用一条光学中线"""
    def f(d):
        put(d, L_TXT, 'KODAK  PORTRA 400', din(16), AMBER + (235,))
        x = 232
        for k, wbar in enumerate([1, 2, 1, 1, 2, 1, 2, 2, 1, 1, 2, 1]):
            if k % 3 != 2:
                d.rectangle(P(x, CY - 6, x + wbar * 0.8, CY + 6), fill=AMBER + (150,))
            x += 3.2
        gx = L_TXT + (R_TXT - L_TXT) * PHI
        step = 92
        for j, v in enumerate((n - 1, n, n + 1)):
            if v < 1 or v > 36:
                continue
            x = gx + (j - 1) * step
            cur = v == n
            if cur:
                put(d, x, str(v), din(32), CUR + (255,), 'm')
                put(d, x + 32, f'{v}A', din(12), AMBER + (170,), 'm')
                d.polygon([P(x - 30, CY - 6), P(x - 30, CY + 6), P(x - 21, CY)], fill=CUR + (255,))
                d.line(P(x - 11, CY + 17, x + 11, CY + 17), fill=CUR + (220,), width=S)
            else:
                put(d, x, str(v), din(16), AMBER + (185,), 'm')
                put(d, x + 26, f'{v}A', din(12), AMBER + (140,), 'm')
            if j < 2:
                sx = x + step / 2 + 6
                d.line(P(sx, CY - 7, sx, CY + 7), fill=AMBER + (60,), width=S)
        put(d, R_TXT, '/ 36 EXP', din(14), AMBER + (170,), 'r')
    return f


def full_print(d):
    put(d, L_TXT, 'KODAK  PORTRA 400', din(16), AMBER + (235,))
    gx = L_TXT + (R_TXT - L_TXT) * PHI
    put(d, gx + 4, '36', din(32), CUR + (255,), 'r')
    put(d, gx + 10, '/ 36', din(16), AMBER + (170,))
    put(d, R_TXT, '已拍满 · 请换卷', pf(14, 'Semibold'), AMBER + (255,), 'r')


def scene(state):
    img = live('grain')
    vgrad(img, 0, 70, 120, 0)
    strip(img)
    cl = layer(img)
    cl.alpha_composite(gray_can(92), P(18, 384))
    M.shadow(img, cl, 5, 3, 0.7)
    if state == 'full':
        print_layer(img, full_print)
        status_pill(img, RED, '已拍满')
    else:
        print_layer(img, frame_print(8))
        if state == 'ready':
            status_pill(img, GREEN, '待拍摄')
        else:
            status_pill(img, RED, '待过片', hint=True)
    return img


def main():
    names = {'ready': '待拍摄', 'wind': '待过片', 'full': '拍满'}
    lab_h, pad = 44, 18
    sheet = Image.new('RGB', (W, (H + lab_h) * 3 + pad * 2), (10, 10, 10))
    lf = ImageFont.truetype(FONT, 19, index=FACES['Medium'])
    for i, st in enumerate(('ready', 'wind', 'full')):
        img = scene(st)
        t = Image.new('RGB', (W, H + lab_h), (18, 18, 18))
        t.paste(img.resize((W, H), Image.LANCZOS).convert('RGB'), (0, lab_h))
        ImageDraw.Draw(t).text((W // 2, lab_h // 2), '片边 · ' + names[st], font=lf, fill=GOLD, anchor='mm')
        sheet.paste(t, (0, i * (H + lab_h + pad)))
    sheet.save(OUT)
    print(OUT)


if __name__ == '__main__':
    main()
