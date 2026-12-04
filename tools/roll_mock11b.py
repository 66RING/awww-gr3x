"""V11 一卷 36 张：原厂信息自动隐藏后，更像胶片机的几种外观（方案甲的变体：取景全屏；只出图，不进固件）。
显示的信息按机主定的：状态（待拍摄 / 待过片 / 拍满换卷）、胶片名 + 品牌、计数（已拍 / 36，前后帧）、胶片桶、ADJ 过片提示。
  A 旁轴亮框：取景器式亮线框 + 视野角落压暗，框下一行琥珀色数码管（状态灯、胶片名、帧号）；
  B 机械计数窗：右上圆形计数盘（像胶片机顶上的过片计数窗，数字转到窗口里），左下“胶片提醒窗”（卷盒端头那块纸）；
  C 顶部液晶屏：左上一块单色段码液晶（灰绿底、黑段、未亮的段淡淡可见），像 90 年代自动胶片机的顶屏；
  D 片边：底部半透明片边，齿孔 + 片边印字，拍满时片边写“36 / 36 已拍满 · 请换卷”。
用法：.venv/bin/python -I tools/roll_mock11b.py   输出 work/v11/整卷外观示意.png
"""
import math
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from retext import FONT, FACES
from roll_mock11 import live, canister, W, H

OUT = LAB / 'work/v11/整卷外观示意.png'
DIN = '/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf'
AMBER = (255, 176, 64)
SEG = {0: 'abcdef', 1: 'bc', 2: 'abged', 3: 'abgcd', 4: 'fgbc', 5: 'afgcd', 6: 'afgcde', 7: 'abc', 8: 'abcdefg', 9: 'abcdfg'}


def f(size, face='Medium'):
    return ImageFont.truetype(FONT, size, index=FACES[face])


def din(size):
    return ImageFont.truetype(DIN, size)


def seg7(d, x, y, h, ch, on, off=None, t=None):
    """七段数码（段间留缝、端头斜切），ch 是数字或 ' '；off 给未亮段的颜色（液晶那种淡影）"""
    w = h * 0.55
    t = t or max(2, h * 0.13)
    g = t * 0.35
    g = t * 0.18
    m = h / 2
    pts = {
        'a': ((x + g, y), (x + w - g, y)),
        'g': ((x + g, y + m), (x + w - g, y + m)),
        'd': ((x + g, y + h), (x + w - g, y + h)),
        'f': ((x, y + g), (x, y + m - g)),
        'b': ((x + w, y + g), (x + w, y + m - g)),
        'e': ((x, y + m + g), (x, y + h - g)),
        'c': ((x + w, y + m + g), (x + w, y + h - g)),
    }
    lit = SEG.get(ch, '') if ch != ' ' else ''
    for k, ((x0, y0), (x1, y1)) in pts.items():
        col = on if k in lit else off
        if col is None:
            continue
        if y0 == y1:
            poly = [(x0, y0), (x0 + t / 2, y0 - t / 2), (x1 - t / 2, y0 - t / 2), (x1, y0), (x1 - t / 2, y0 + t / 2), (x0 + t / 2, y0 + t / 2)]
        else:
            poly = [(x0, y0), (x0 + t / 2, y0 + t / 2), (x0 + t / 2, y1 - t / 2), (x0, y1), (x0 - t / 2, y1 - t / 2), (x0 - t / 2, y0 + t / 2)]
        d.polygon(poly, fill=col)
    return w


def seg_text(d, x, y, h, s, on, off=None, adv=1.0):
    for c in s:
        if c.isdigit() or c == ' ':
            seg7(d, x, y, h, int(c) if c != ' ' else ' ', on, off)
            x += h * 0.55 + h * 0.32 * adv
        else:
            x += h * 0.35
    return x


def glow(base, draw_fn, radius=4, strength=1.0):
    """先在透明层画，再叠一层模糊做发光"""
    lay = Image.new('RGBA', base.size, (0, 0, 0, 0))
    draw_fn(ImageDraw.Draw(lay))
    blur = lay.filter(ImageFilter.GaussianBlur(radius))
    if strength != 1.0:
        a = blur.getchannel('A').point(lambda v: int(min(255, v * strength)))
        blur.putalpha(a)
    base.alpha_composite(blur)
    base.alpha_composite(lay)


def corner_vignette(img, s=0.55):
    """取景器视野边缘压暗"""
    ov = Image.new('L', (W, H), 0)
    px = ov.load()
    for y in range(0, H, 2):
        for x in range(0, W, 2):
            dx, dy = (x - W / 2) / (W / 2), (y - H / 2) / (H / 2)
            r = math.sqrt(dx * dx * 0.85 + dy * dy)
            v = int(255 * s * min(1, max(0, (r - 0.75) / 0.6)) ** 1.6)
            px[x, y] = v
            if x + 1 < W: px[x + 1, y] = v
            if y + 1 < H: px[x, y + 1] = v; px[min(x + 1, W - 1), y + 1] = v
    black = Image.new('RGBA', (W, H), (0, 0, 0, 255))
    black.putalpha(ov)
    img.alpha_composite(black)


# ---------------------------------------------------------------- 乙-1 旁轴亮框
def rangefinder():
    img = live()
    corner_vignette(img, 0.6)
    ov = Image.new('RGBA', img.size, (0, 0, 0, 0))
    o = ImageDraw.Draw(ov)
    o.rectangle((0, H - 46, W, H), fill=(0, 0, 0, 200))
    img.alpha_composite(ov)

    def frame(d):
        x0, y0, x1, y1, L = 40, 30, W - 40, H - 70, 46
        c = (255, 250, 235, 235)
        for (ax, ay, sx, sy) in ((x0, y0, 1, 1), (x1, y0, -1, 1), (x0, y1, 1, -1), (x1, y1, -1, -1)):
            d.line((ax, ay, ax + sx * L, ay), fill=c, width=2)
            d.line((ax, ay, ax, ay + sy * L), fill=c, width=2)
        d.line((W / 2 - 10, H / 2 - 20, W / 2 + 10, H / 2 - 20), fill=(255, 250, 235, 120), width=1)
    glow(img, frame, 3, 1.4)

    def strip(d):
        y = H - 34
        d.ellipse((22, y + 4, 34, y + 16), fill=(90, 255, 120, 255))
        d.text((44, y + 10), 'READY', font=din(20), fill=AMBER + (255,), anchor='lm')
        d.text((W / 2, y + 10), 'PORTRA 400', font=din(20), fill=AMBER + (255,), anchor='mm')
        seg_text(d, W - 112, y + 1, 20, '08', AMBER + (255,), (70, 45, 15, 255))
        d.text((W - 58, y + 10), '/36', font=din(20), fill=(200, 140, 60, 255), anchor='lm')
    glow(img, strip, 3, 1.2)
    return img, '外观 A · 旁轴亮框（待拍摄）'


# ---------------------------------------------------------------- 乙-2 机械计数窗
def dial():
    img = live()
    cx, cy, R = W - 74, 74, 56
    ov = Image.new('RGBA', img.size, (0, 0, 0, 0))
    o = ImageDraw.Draw(ov)
    o.ellipse((cx - R - 6, cy - R - 6, cx + R + 6, cy + R + 6), fill=(18, 18, 18, 235))
    o.ellipse((cx - R, cy - R, cx + R, cy + R), fill=(236, 230, 214, 255))
    for k in range(-3, 4):
        n = 8 + k
        a = math.radians(-90 + k * 26)
        rr = R - 20
        x, y = cx + rr * math.cos(a), cy + rr * math.sin(a)
        s = str(n) if n % 2 == 0 or k == 0 else '·'
        size = 30 if k == 0 else 18
        o.text((x, y), s, font=din(size), fill=(200, 40, 30, 255) if k == 0 else (40, 40, 40, 255), anchor='mm')
    for k in range(-20, 21):
        a = math.radians(-90 + k * 13)
        o.line((cx + (R - 5) * math.cos(a), cy + (R - 5) * math.sin(a), cx + R * math.cos(a), cy + R * math.sin(a)), fill=(60, 60, 60, 255), width=1)
    o.polygon([(cx, cy - R - 8), (cx - 7, cy - R - 18), (cx + 7, cy - R - 18)], fill=(230, 60, 40, 255))
    o.ellipse((cx - 10, cy + 6, cx + 10, cy + 26), fill=(40, 40, 40, 255))
    o.text((cx, cy + 40), '/ 36', font=din(16), fill=(80, 80, 80, 255), anchor='mm')
    # 胶片提醒窗
    bx, by, bw, bh = 16, H - 112, 214, 96
    o.rounded_rectangle((bx, by, bx + bw, by + bh), 10, fill=(14, 14, 14, 230), outline=(120, 120, 120, 160), width=2)
    img.alpha_composite(ov)
    img.alpha_composite(canister().resize((48, 82), Image.LANCZOS), (bx + 10, by + 7))
    d = ImageDraw.Draw(img)
    d.text((bx + 70, by + 26), 'Portra 400', font=f(20, 'Semibold'), fill=(250, 250, 250), anchor='lm')
    d.text((bx + 70, by + 52), '柯达 Kodak · 36 EXP', font=f(14), fill=(190, 190, 190), anchor='lm')
    d.ellipse((bx + 70, by + 70, bx + 82, by + 82), fill=(240, 70, 60))
    d.text((bx + 90, by + 76), '待过片 · 拨 ADJ', font=f(15), fill=(255, 210, 150), anchor='lm')
    return img, '外观 B · 机械计数窗 + 胶片提醒窗（待过片）'


# ---------------------------------------------------------------- 乙-3 顶部液晶屏
def lcd():
    img = live()
    x0, y0, w, h = 14, 14, 250, 92
    ov = Image.new('RGBA', img.size, (0, 0, 0, 0))
    o = ImageDraw.Draw(ov)
    o.rounded_rectangle((x0 - 4, y0 - 4, x0 + w + 4, y0 + h + 4), 10, fill=(20, 20, 20, 240))
    o.rounded_rectangle((x0, y0, x0 + w, y0 + h), 7, fill=(168, 178, 150, 245))
    img.alpha_composite(ov)
    d = ImageDraw.Draw(img)
    ink, ghost = (28, 34, 26), (150, 160, 132)
    seg_text(d, x0 + 150, y0 + 14, 54, '08', ink, ghost, 0.9)
    d.text((x0 + 14, y0 + 20), 'PORTRA 400', font=din(22), fill=ink, anchor='lm')
    d.text((x0 + 14, y0 + 44), 'KODAK  ISO 400', font=din(16), fill=ink, anchor='lm')
    # 胶片盒小图标 + 走片箭头
    d.rectangle((x0 + 14, y0 + 62, x0 + 34, y0 + 80), outline=ink, width=2)
    d.rectangle((x0 + 34, y0 + 66, x0 + 70, y0 + 76), outline=ink, width=2)
    for k in range(3):
        d.polygon([(x0 + 80 + k * 14, y0 + 64), (x0 + 80 + k * 14, y0 + 78), (x0 + 90 + k * 14, y0 + 71)],
                  fill=ink if k < 2 else ghost)
    d.text((x0 + 228, y0 + 80), '/36', font=din(16), fill=ink, anchor='rm')
    d.text((x0 + 14, y0 + 86), '', font=din(14), fill=ink, anchor='lm')
    return img, '外观 C · 顶部液晶屏（待拍摄）'


# ---------------------------------------------------------------- 乙-4 片边（拍满）
def edge_full():
    img = live()
    ov = Image.new('RGBA', img.size, (0, 0, 0, 0))
    o = ImageDraw.Draw(ov)
    y0 = H - 60
    o.rectangle((0, y0, W, H), fill=(52, 28, 10, 190))
    for x in range(10, W, 28):
        o.rounded_rectangle((x, y0 + 6, x + 15, y0 + 17), 3, fill=(0, 0, 0, 0))
        o.rounded_rectangle((x, H - 17, x + 15, H - 6), 3, fill=(0, 0, 0, 0))
    img.alpha_composite(ov)
    orange = (255, 160, 60, 255)

    def txt(d):
        d.text((24, y0 + 30), 'KODAK PORTRA 400', font=din(22), fill=orange, anchor='lm')
        d.text((W / 2 + 30, y0 + 30), '36 / 36  已拍满 · 请换卷', font=f(18, 'Semibold'), fill=orange, anchor='mm')
        d.text((W - 24, y0 + 30), '36A', font=din(22), fill=orange, anchor='rm')
    glow(img, txt, 2, 0.8)
    d = ImageDraw.Draw(img)
    d.ellipse((20, 20, 34, 34), fill=(240, 70, 60))
    d.text((42, 27), 'FULL', font=din(20), fill=(255, 230, 220), anchor='lm')
    return img, '外观 D · 片边（拍满，提示换卷）'


def main():
    tiles = [rangefinder(), dial(), lcd(), edge_full()]
    lab_h, pad = 40, 16
    sheet = Image.new('RGB', (W * 2 + pad, (H + lab_h) * 2 + pad), (12, 12, 12))
    for i, (img, s) in enumerate(tiles):
        t = Image.new('RGB', (W, H + lab_h), (20, 20, 20))
        t.paste(img.convert('RGB'), (0, lab_h))
        ImageDraw.Draw(t).text((W // 2, lab_h // 2), s, font=f(20), fill=(236, 196, 120), anchor='mm')
        sheet.paste(t, ((i % 2) * (W + pad), (i // 2) * (H + lab_h + pad)))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT)
    print(OUT)


if __name__ == '__main__':
    main()
