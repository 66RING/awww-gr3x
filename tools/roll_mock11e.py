"""V11 一卷 36 张 · 取景器方案细化（只出图，不进固件）。
布局完全按上一版（tools/roll_mock11c.py finder）：左上状态、四角亮线框 + 中心十字、左下 小桶 + 胶片名 + 品牌、
右下竖向滚筒计数（上一帧 / 当前帧 / 下一帧）+ EXP / 36。只做细节，用片边定稿的视觉语言：
  · 左上状态放进极淡胶囊；待过片 = GR IIIx ADJ 拨杆图示 + 「右拨过片」；取景框上沿下移，状态不再压框角；
  · 当前帧换暖白（和片边一致）、字重加一点；▶ 同为暖白；EXP / 36 对齐到当前帧的字身中线；
  · 左下胶片名块和右下滚筒共用一条中线；桶实心原色；
  · 框线、文字下垫暗描边，白墙上也读得清；
  · 加「拍满」：滚筒 35 / 36，胶囊「已拍满 · 请换卷」。
用法：.venv/bin/python -I tools/roll_mock11e.py   输出 work/v11/取景器优化.png
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
import roll_mock11c as M
import roll_mock11d as D
from roll_mock11c import P, S, W, H, CREAM, GOLD, AMBER, RED, GREEN, pf, hn, din, layer, live, vgrad, lamp
from build_awww import LAB
from retext import FONT, FACES

OUT = LAB / 'work/v11/取景器优化.png'
CUR = D.CUR
X0, Y0, X1, Y1 = 40, 58, W - 40, H - 104      # 上一版 40,50 → 上沿下移到 58 给状态胶囊让位
ROW = 434                                     # 底部一行（胶片名块 / 滚筒当前帧）共用中线


def halo_draw(img, fn, k=0.8, glow=True):
    pr = layer(img)
    fn(ImageDraw.Draw(pr))
    a = pr.getchannel('A').filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(1.3 * S))
    dark = Image.new('RGBA', img.size, (0, 0, 0, 255))
    dark.putalpha(a.point(lambda v: int(v * k)))
    img.alpha_composite(dark)
    if glow:
        M.glow(img, pr, 1.6, 0.9)
    else:
        img.alpha_composite(pr)


def pill(img, color, label, hint=False):
    """左上状态胶囊（上一版位置），样式同片边定稿"""
    d0 = ImageDraw.Draw(img)
    f1, f2 = pf(15), pf(13, 'Regular')
    w1 = d0.textlength(label, font=f1) / S
    w2 = d0.textlength('右拨过片', font=f2) / S if hint else 0
    hgt, pad = 30, 14
    inner = 18 + w1 + ((14 + 1 + 14 + 45 + 8 + w2) if hint else 0)
    x0, y0 = 22, 14
    x1 = x0 + inner + 2 * pad
    cy = y0 + hgt / 2
    lay = layer(img)
    ImageDraw.Draw(lay).rounded_rectangle(P(x0, y0, x1, y0 + hgt), radius=int(hgt / 2 * S), fill=(10, 10, 10, 110),
                                          outline=(255, 255, 255, 28), width=S)
    img.alpha_composite(lay)
    x = x0 + pad
    lamp(img, x + 4, cy, color, 4.2)
    d = ImageDraw.Draw(img)
    x += 18
    d.text(P(x, cy), label, font=f1, fill=CREAM + (245,), anchor='lm')
    if hint:
        x += w1 + 14
        d.line(P(x, cy - 8, x, cy + 8), fill=(255, 255, 255, 50), width=S)
        x += 15
        D.adj_icon(img, x + 15, cy)
        x += 45 + 8
        d.text(P(x, cy), '右拨过片', font=f2, fill=GOLD + (240,), anchor='lm')


def frame_lines(d):
    c, L, w = (255, 248, 232, 225), 30, int(1.5 * S)
    for ax, ay, sx, sy in ((X0, Y0, 1, 1), (X1, Y0, -1, 1), (X0, Y1, 1, -1), (X1, Y1, -1, -1)):
        d.line(P(ax, ay, ax + sx * L, ay), fill=c, width=w)
        d.line(P(ax, ay, ax, ay + sy * L), fill=c, width=w)
    cx, cy = W / 2, (Y0 + Y1) / 2
    d.line(P(cx - 7, cy, cx + 7, cy), fill=c[:3] + (110,), width=S)
    d.line(P(cx, cy - 7, cx, cy + 7), fill=c[:3] + (110,), width=S)


def film_info(d):
    d.text(P(78, ROW - 2), 'Portra 400', font=pf(21, 'Semibold'), fill=CREAM + (255,), anchor='ls')
    d.text(P(79, ROW + 15), '柯达 KODAK  ·  ISO 400', font=pf(11.5, 'Regular'), fill=GOLD + (235,), anchor='ls')


def drum(n):
    """竖向滚筒：当前帧在中线上，上一帧 / 下一帧小号淡出；EXP / 36 对齐当前帧字身"""
    def f(d):
        rx = W - 92
        big = hn(50, 'Light')
        t = big.getbbox('8', anchor='ls')[1] / S          # 负数：字顶到基线
        base = ROW - t / 2
        d.text(P(rx, base), f'{n:02d}', font=big, fill=CUR + (255,), anchor='ms')
        sm = hn(16, 'Light')
        ts = sm.getbbox('8', anchor='ls')[1] / S
        if n > 1:
            d.text(P(rx, ROW - 33 - ts / 2), f'{n - 1:02d}', font=sm, fill=CREAM + (95,), anchor='ms')
        if n < 36:
            d.text(P(rx, ROW + 31 - ts / 2), f'{n + 1:02d}', font=sm, fill=CREAM + (60,), anchor='ms')
        w = d.textlength(f'{n:02d}', font=big) / S
        tx = rx - w / 2 - 10
        d.polygon([P(tx - 7, ROW - 5), P(tx - 7, ROW + 5), P(tx + 1, ROW)], fill=CUR + (255,))
        ex = rx + w / 2 + 9
        d.text(P(ex, ROW - t / 2), '/ 36', font=hn(15, 'Regular'), fill=GOLD + (255,), anchor='ls')
        d.text(P(ex + 1, ROW + t / 2 + 1), 'EXP', font=hn(9, 'Medium'), fill=GOLD + (200,), anchor='lt')
    return f


def scene(state):
    n = 36 if state == 'full' else 8
    img = live('grain')
    vgrad(img, 0, 64, 120, 0)
    vgrad(img, 352, 480, 0, 190)
    halo_draw(img, frame_lines, 0.65)
    cl = layer(img)
    cl.alpha_composite(M.can(46), P(30, ROW - 22))
    M.shadow(img, cl, 3, 2, 0.7)
    halo_draw(img, film_info, 0.75, glow=False)
    halo_draw(img, drum(n), 0.75)
    if state == 'full':
        pill(img, RED, '已拍满 · 请换卷')
    elif state == 'ready':
        pill(img, GREEN, '待拍摄')
    else:
        pill(img, RED, '待过片', hint=True)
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
        ImageDraw.Draw(t).text((W // 2, lab_h // 2), '取景器 · ' + names[st], font=lf, fill=GOLD, anchor='mm')
        sheet.paste(t, (0, i * (H + lab_h + pad)))
    sheet.save(OUT)
    print(OUT)


if __name__ == '__main__':
    main()
