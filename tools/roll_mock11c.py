"""V11 一卷 36 张外观第三轮（只出图，不进固件）：原厂信息自动隐藏后的纯净取景上，做工更细的三套外观。
取景背景用质感页的四张黑白样片。全部按 3 倍尺寸画再缩到 720×480（相机屏幕原像素），
只用相机 OSD 层真能做到的效果：带透明度的颜色 / 渐变 / 小图（显示硬件和取景混合），不对取景做模糊。
  一 取景器：四角亮线框 + 上下柔和压暗，左下胶片名（小桶 + 名称 + 品牌），右下竖向滚筒计数；
  二 片边：卷盒放在左下，片边从卷盒里拉出来横过底部（齿孔透出取景），片边印字式胶片名和帧号；
  三 计数窗：右上金属圈 + 玻璃高光的过片计数窗（刻度盘只露窗口里三格），左下胶囊信息条。
用法：.venv/bin/python -I tools/roll_mock11c.py   输出 work/v11/整卷外观第三轮.png
"""
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from retext import FONT, FACES

MONO = LAB.parent / 'GR1-LUT-Firmware-Study/visuals/v12-texture-artwork/monochrome-samples'
CAN = LAB / 'assets/named-cartridges/4.webp'   # 第 5 卷 Kodak Portra 400 = {编号 - 1}.webp（本项目自己的渲染）
OUT = LAB / 'work/v11/整卷外观第三轮.png'
OUT_GRAY = LAB / 'work/v11/片边灰色.png'
STRIP = 'amber'
W, H, S = 720, 480, 3
CREAM = (244, 239, 229)
GOLD = (233, 194, 122)
AMBER = (255, 168, 72)
RED = (238, 84, 62)
GREEN = (112, 222, 142)
HN = '/System/Library/Fonts/HelveticaNeue.ttc'
HNF = {'Regular': 0, 'UltraLight': 5, 'Light': 7, 'Medium': 10, 'Thin': 12, 'CondBold': 4}
DIN = '/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf'


def pf(size, face='Medium'):
    return ImageFont.truetype(FONT, int(size * S), index=FACES[face])


def hn(size, face='Light'):
    return ImageFont.truetype(HN, int(size * S), index=HNF[face])


def din(size):
    return ImageFont.truetype(DIN, int(size * S))


def P(*v):
    return tuple(int(round(x * S)) for x in v)


def live(name):
    with Image.open(MONO / f'{name}.png') as im:
        im = im.convert('RGB')
        w, h = im.size
        nh = int(w * 2 / 3)
        im = im.crop((0, (h - nh) // 2, w, (h - nh) // 2 + nh))
        return im.resize((W * S, H * S), Image.LANCZOS).convert('RGBA')


def vgrad(img, y0, y1, a0, a1, color=(0, 0, 0)):
    """竖向透明度渐变（取景上压暗）"""
    h = P(y1)[0] - P(y0)[0]
    t = np.linspace(0, 1, h)[:, None]
    t = t * t * (3 - 2 * t)
    a = (a0 + (a1 - a0) * t) * np.ones((1, img.width))
    lay = np.zeros((h, img.width, 4), np.uint8)
    lay[..., :3] = color
    lay[..., 3] = np.clip(a, 0, 255).astype(np.uint8)
    img.alpha_composite(Image.fromarray(lay), (0, P(y0)[0]))


def layer(img):
    return Image.new('RGBA', img.size, (0, 0, 0, 0))


def glow(img, lay, r=3, k=1.0):
    b = lay.filter(ImageFilter.GaussianBlur(r * S))
    if k != 1:
        b.putalpha(b.getchannel('A').point(lambda v: int(min(255, v * k))))
    img.alpha_composite(b)
    img.alpha_composite(lay)


def shadow(img, lay, r=4, dy=2, op=0.55):
    a = lay.getchannel('A').filter(ImageFilter.GaussianBlur(r * S)).point(lambda v: int(v * op))
    sh = Image.new('RGBA', img.size, (0, 0, 0, 255))
    sh.putalpha(a)
    img.alpha_composite(sh, (0, P(dy)[0]))
    img.alpha_composite(lay)


def text(d, xy, s, font, fill, anchor='la'):
    d.text(P(*xy), s, font=font, fill=fill, anchor=anchor)


def lamp(img, x, y, color, r=4.5):
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    d.ellipse(P(x - r, y - r, x + r, y + r), fill=color + (255,))
    d.ellipse(P(x - r * 0.45, y - r * 0.6, x + r * 0.15, y - r * 0.05), fill=(255, 255, 255, 150))
    halo = layer(img)
    ImageDraw.Draw(halo).ellipse(P(x - r * 2.6, y - r * 2.6, x + r * 2.6, y + r * 2.6), fill=color + (90,))
    img.alpha_composite(halo.filter(ImageFilter.GaussianBlur(3 * S)))
    img.alpha_composite(lay)


def can(h):
    with Image.open(CAN) as im:
        im = im.convert('RGBA')
        bb = im.getbbox()
        im = im.crop(bb)
        return im.resize((int(im.width * h * S / im.height), int(h * S)), Image.LANCZOS)


def status(img, x, y, color, label, hint=None):
    lamp(img, x, y, color)
    d = ImageDraw.Draw(img)
    text(d, (x + 12, y), label, pf(15), CREAM + (240,), 'lm')
    if hint:
        w = d.textlength(label, font=pf(15)) / S
        hx = x + 12 + w + 10
        d.rounded_rectangle(P(hx, y - 9, hx + 36, y + 9), radius=int(4 * S), outline=GOLD + (220,), width=max(1, S))
        text(d, (hx + 18, y + 0.5), 'ADJ', hn(10, 'Medium'), GOLD + (255,), 'mm')
        text(d, (hx + 44, y), hint, pf(13, 'Regular'), GOLD + (235,), 'lm')


# ---------------------------------------------------------------- 一 取景器
def finder(state='ready'):
    img = live('grain')
    vgrad(img, 0, 64, 120, 0)
    vgrad(img, 352, 480, 0, 190)
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    x0, y0, x1, y1, L = 40, 50, W - 40, H - 104, 30
    c = (255, 248, 232, 225)
    for ax, ay, sx, sy in ((x0, y0, 1, 1), (x1, y0, -1, 1), (x0, y1, 1, -1), (x1, y1, -1, -1)):
        d.line(P(ax, ay, ax + sx * L, ay), fill=c, width=int(1.5 * S))
        d.line(P(ax, ay, ax, ay + sy * L), fill=c, width=int(1.5 * S))
    cx, cy = W / 2, (y0 + y1) / 2
    d.line(P(cx - 7, cy, cx + 7, cy), fill=(255, 248, 232, 110), width=S)
    d.line(P(cx, cy - 7, cx, cy + 7), fill=(255, 248, 232, 110), width=S)
    glow(img, lay, 2.2, 1.3)
    if state == 'ready':
        status(img, 34, 22, GREEN, '待拍摄')
    else:
        status(img, 34, 22, RED, '待过片', '拨一下过片')
    # 左下：桶 + 名称 + 品牌
    cimg = can(46)
    sl = layer(img)
    sl.alpha_composite(cimg, P(30, 412))
    shadow(img, sl, 3, 2, 0.7)
    d = ImageDraw.Draw(img)
    text(d, (78, 427), 'Portra 400', pf(21, 'Semibold'), CREAM + (255,), 'lm')
    text(d, (79, 448), '柯达 KODAK  ·  ISO 400', pf(11.5, 'Regular'), GOLD + (235,), 'lm')
    # 右下：竖向滚筒
    rx, ry = W - 92, 436
    drum = layer(img)
    dd = ImageDraw.Draw(drum)
    dd.text(P(rx, ry), '08', font=hn(50, 'Thin'), fill=CREAM + (255,), anchor='mm')
    dd.text(P(rx, ry - 33), '07', font=hn(16, 'Light'), fill=CREAM + (85,), anchor='mm')
    dd.text(P(rx, ry + 31), '09', font=hn(16, 'Light'), fill=CREAM + (55,), anchor='mm')
    img.alpha_composite(drum)
    d = ImageDraw.Draw(img)
    d.polygon([P(rx - 38, ry - 4), P(rx - 38, ry + 4), P(rx - 32, ry)], fill=GOLD + (255,))
    text(d, (rx + 34, ry + 9), '/ 36', hn(15, 'Light'), GOLD + (255,), 'lm')
    text(d, (rx + 34, ry - 11), 'EXP', hn(9, 'Medium'), GOLD + (200,), 'lm')
    return img, '一 · 取景器（' + ('待拍摄' if state == 'ready' else '待过片') + '）'


# ---------------------------------------------------------------- 二 片边
def edge(state='wind'):
    img = live('grain' if STRIP == 'gray' else 'stamp')
    vgrad(img, 0, 64, 150, 0)
    top, bot = 410, 470
    # 片基：琥珀棕、带一点竖向光泽
    h = P(bot)[0] - P(top)[0]
    t = np.linspace(0, 1, h)[:, None]
    base = np.zeros((h, img.width, 4), np.float64)
    if STRIP == 'gray':                    # 灰色半透明片基（机主 2026-11-28）
        base[..., 0] = base[..., 1] = base[..., 2] = 70 - 16 * t
        base[..., 3] = 85                  # 再透明一些（机主：要能看到取景里的内容）
    else:                                  # 琥珀棕片基
        base[..., 0] = 92 - 30 * t
        base[..., 1] = 52 - 20 * t
        base[..., 2] = 22 - 8 * t
        base[..., 3] = 200
    sheen = np.exp(-((t - 0.22) / 0.08) ** 2) * 40
    base[..., :3] += sheen[:, :, None]
    strip = Image.fromarray(np.clip(base, 0, 255).astype(np.uint8))
    m = Image.new('L', strip.size, 255)
    md = ImageDraw.Draw(m)
    sx0 = 96
    for x in range(sx0, W + 20, 22):
        for yy in (top + 5, bot - 14):
            md.rounded_rectangle(P(x, yy - top, x + 12, yy - top + 9), radius=int(2.2 * S), fill=0)
    strip.putalpha(Image.fromarray(np.minimum(np.array(strip.getchannel('A')), np.array(m))))
    rim = layer(img)
    rd = ImageDraw.Draw(rim)
    rd.line(P(0, top, W, top), fill=(255, 200, 140, 70), width=S)
    rd.line(P(0, bot, W, bot), fill=(0, 0, 0, 120), width=S)
    full = layer(img)
    full.alpha_composite(strip, (0, P(top)[0]))
    full.alpha_composite(rim)
    if STRIP == 'gray':
        img.alpha_composite(full)          # 不加投影：投影会把片边底下的取景再压暗一层
    else:
        shadow(img, full, 4, 2, 0.5)
    # 卷盒：片从卷盒口拉出来
    cimg = can(92)
    cl = layer(img)
    cl.alpha_composite(cimg, P(18, 384))
    shadow(img, cl, 5, 3, 0.75)
    # 片边印字
    pr = layer(img)
    pd = ImageDraw.Draw(pr)
    cy = (top + bot) / 2 + 0.5
    pd.text(P(112, cy), 'KODAK  PORTRA 400', font=din(17), fill=AMBER + (235,), anchor='lm')
    if state == 'full':
        pd.text(P(W - 26, cy), '36 / 36   已拍满 · 请换卷', font=pf(14, 'Semibold'), fill=AMBER + (255,), anchor='rm')
    else:
        fx = 420
        pd.polygon([P(fx - 30, cy - 5), P(fx - 30, cy + 5), P(fx - 22, cy)], fill=AMBER + (235,))
        pd.text(P(fx, cy), '7', font=din(17), fill=AMBER + (130,), anchor='mm')
        pd.text(P(fx + 26, cy), '7A', font=din(13), fill=AMBER + (110,), anchor='mm')
        pd.text(P(fx + 68, cy), '8', font=din(26), fill=AMBER + (255,), anchor='mm')
        pd.text(P(fx + 96, cy), '8A', font=din(13), fill=AMBER + (160,), anchor='mm')
        pd.text(P(fx + 138, cy), '9', font=din(17), fill=AMBER + (130,), anchor='mm')
        pd.text(P(W - 22, cy), '36', font=din(13), fill=AMBER + (150,), anchor='rm')
    if STRIP == 'gray':                    # 片基透明后，亮背景上印字要一圈淡暗边托住
        a = pr.getchannel('A').filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(1.2 * S))
        dark = Image.new('RGBA', img.size, (0, 0, 0, 255))
        dark.putalpha(a.point(lambda v: int(v * 0.75)))
        img.alpha_composite(dark)
    glow(img, pr, 1.6, 0.9)
    if state == 'full':
        status(img, 30, 24, RED, '已拍满')
    else:
        status(img, 30, 24, RED, '待过片', '拨一下过片')
    return img, '二 · 片边（' + ('拍满' if state == 'full' else '待过片') + '）'


# ---------------------------------------------------------------- 三 计数窗
def dial_window(state='ready'):
    img = live('hdf')
    vgrad(img, 0, 60, 100, 0)
    vgrad(img, 390, 480, 0, 150)
    cx, cy, R = W - 70, 70, 46
    n = 8
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    # 外圈金属：径向明暗
    ring = np.zeros((P(2 * R + 12)[0], P(2 * R + 12)[0], 4), np.uint8)
    yy, xx = np.mgrid[0:ring.shape[0], 0:ring.shape[1]]
    c0 = ring.shape[0] / 2
    rr = np.hypot(xx - c0, yy - c0) / S
    ang = np.arctan2(yy - c0, xx - c0)
    shade = 150 + 70 * np.cos(ang + 2.2) + 12 * np.sin(rr * 3.1)
    inside = (rr <= R + 6) & (rr >= R - 2)
    ring[..., 0] = ring[..., 1] = ring[..., 2] = np.clip(shade, 0, 255).astype(np.uint8)
    ring[..., 3] = np.where(inside, 255, 0)
    lay.alpha_composite(Image.fromarray(ring), P(cx - R - 6, cy - R - 6))
    # 刻度盘（奶白）+ 一圈数字
    d.ellipse(P(cx - R + 2, cy - R + 2, cx + R - 2, cy + R - 2), fill=(236, 230, 216, 255))
    for k in range(-5, 6):
        v = n + k
        a = math.radians(-90 + k * 24)
        r1 = R - 15
        x, y = cx + r1 * math.cos(a), cy + r1 * math.sin(a)
        if 0 <= v <= 36:
            s = str(v) if v % 2 == 0 else '•'
            col = (196, 38, 30, 255) if k == 0 else (38, 36, 34, 255)
            d.text(P(x, y), s, font=hn(17 if k == 0 else 12, 'Medium'), fill=col, anchor='mm')
    for k in range(-40, 41):
        a = math.radians(-90 + k * 6)
        r0 = R - 5 if k % 4 else R - 8
        d.line(P(cx + r0 * math.cos(a), cy + r0 * math.sin(a), cx + (R - 2) * math.cos(a), cy + (R - 2) * math.sin(a)),
               fill=(70, 66, 60, 255), width=S)
    # 盖板：只露上方扇形窗口
    plate = layer(img)
    pdw = ImageDraw.Draw(plate)
    pdw.ellipse(P(cx - R + 2, cy - R + 2, cx + R - 2, cy + R - 2), fill=(22, 21, 20, 255))
    pdw.pieslice(P(cx - R + 2, cy - R + 2, cx + R - 2, cy + R - 2), -90 - 40, -90 + 40, fill=(0, 0, 0, 0))
    pdw.ellipse(P(cx - 15, cy - 15, cx + 15, cy + 15), fill=(22, 21, 20, 255))
    pdw.text(P(cx, cy + 20), 'EXP', font=hn(9, 'Medium'), fill=GOLD + (230,), anchor='mm')
    pdw.text(P(cx, cy + 31), '/ 36', font=hn(10, 'Light'), fill=CREAM + (220,), anchor='mm')
    a = np.array(plate)
    keep = a[..., 3] == 0
    base = np.array(lay)
    face_mask = keep & (base[..., 3] > 0)
    out = np.where(face_mask[..., None], base, a)
    # 外圈保持
    ringmask = np.zeros(keep.shape, bool)
    yy, xx = np.mgrid[0:keep.shape[0], 0:keep.shape[1]]
    rrr = np.hypot(xx - P(cx)[0], yy - P(cy)[0]) / S
    ringmask = (rrr >= R - 2) & (rrr <= R + 6)
    out = np.where(ringmask[..., None], base, out)
    comp = Image.fromarray(out.astype(np.uint8))
    gl = layer(img)
    gd = ImageDraw.Draw(gl)
    gd.arc(P(cx - R + 6, cy - R + 6, cx + R - 6, cy + R - 6), 200, 300, fill=(255, 255, 255, 90), width=int(2.5 * S))
    comp.alpha_composite(gl.filter(ImageFilter.GaussianBlur(0.8 * S)))
    tri = ImageDraw.Draw(comp)
    tri.polygon([P(cx, cy - R + 4), P(cx - 5, cy - R - 5), P(cx + 5, cy - R - 5)], fill=(214, 52, 40, 255))
    shadow(img, comp, 5, 3, 0.7)
    # 左下胶囊信息条
    cap = layer(img)
    cdw = ImageDraw.Draw(cap)
    bx, by, bw, bh = 18, H - 74, 262, 56
    cdw.rounded_rectangle(P(bx, by, bx + bw, by + bh), radius=int(bh / 2 * S), fill=(18, 16, 14, 185), outline=(255, 255, 255, 34), width=S)
    shadow(img, cap, 4, 2, 0.5)
    cimg = can(44)
    img.alpha_composite(cimg, P(bx + 14, by + 6))
    d2 = ImageDraw.Draw(img)
    text(d2, (bx + 58, by + 20), 'Portra 400', pf(18, 'Semibold'), CREAM + (255,), 'lm')
    text(d2, (bx + 59, by + 39), '柯达 KODAK · ISO 400', pf(11, 'Regular'), GOLD + (230,), 'lm')
    if state == 'ready':
        status(img, 30, 26, GREEN, '待拍摄')
    else:
        status(img, 30, 26, RED, '待过片', '拨一下过片')
    return img, '三 · 计数窗（待拍摄）'


def gray_edge():
    """片边改灰色半透明：待过片 / 拍满两张"""
    global STRIP
    STRIP = 'gray'
    tiles = [edge('wind'), edge('full')]
    STRIP = 'amber'
    lab_h, pad = 44, 18
    sheet = Image.new('RGB', (W * 2 + pad, H + lab_h), (10, 10, 10))
    lf = ImageFont.truetype(FONT, 19, index=FACES['Medium'])
    for i, (img, s) in enumerate(tiles):
        t = Image.new('RGB', (W, H + lab_h), (18, 18, 18))
        t.paste(img.resize((W, H), Image.LANCZOS).convert('RGB'), (0, lab_h))
        ImageDraw.Draw(t).text((W // 2, lab_h // 2), s.replace('片边', '片边 · 灰色半透明'), font=lf, fill=GOLD, anchor='mm')
        sheet.paste(t, (i * (W + pad), 0))
    sheet.save(OUT_GRAY)
    print(OUT_GRAY)


def main():
    tiles = [finder('ready'), edge('wind'), dial_window('ready'), edge('full')]
    lab_h, pad = 44, 18
    sheet = Image.new('RGB', (W * 2 + pad, (H + lab_h) * 2 + pad), (10, 10, 10))
    lf = ImageFont.truetype(FONT, 19, index=FACES['Medium'])
    for i, (img, s) in enumerate(tiles):
        t = Image.new('RGB', (W, H + lab_h), (18, 18, 18))
        t.paste(img.resize((W, H), Image.LANCZOS).convert('RGB'), (0, lab_h))
        ImageDraw.Draw(t).text((W // 2, lab_h // 2), s, font=lf, fill=GOLD, anchor='mm')
        sheet.paste(t, ((i % 2) * (W + pad), (i // 2) * (H + lab_h + pad)))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT)
    print(OUT)


if __name__ == '__main__':
    gray_edge() if 'gray' in sys.argv else main()
