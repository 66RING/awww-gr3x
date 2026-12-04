"""V11 一卷 36 张：方案甲（取景全屏）三种版式的示意（只出图，不进固件）。
取景用 GR IIIx 真机样片代替；"原厂信息"是示意的白字（真机上是原厂的模式、快门、光圈、ISO、电量、剩余张数、对焦框）。
  甲-1：半透明面板压在四周，原厂信息照常显示（会和面板打架）；
  甲-2：进整卷模式时把原厂显示切到“只有取景”的那一档（原厂 DISP 本来就有），面板半透明；
  甲-3：同样隐藏原厂信息，底部一条半透明“片边”（齿孔 + 片边印字式帧号），左上只留状态灯。
用法：.venv/bin/python -I tools/roll_mock11.py   输出 work/v11/整卷方案甲示意.png
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from retext import FONT, FACES

SRC = LAB.parent / 'GR1-LUT-Firmware-Study/wide-crop/real-camera-V10/ZC000302.JPG'
GR1 = LAB.parent / 'GRLife-GR1-Research/film-page/AWWW赛博胶片机-36张GR1绘制预览/待拍摄.png'
OUT = LAB / 'work/v11/整卷方案甲示意.png'
W, H = 720, 480
GOLD = (236, 196, 120)
DIN = '/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf'


def f(size, face='Medium'):
    return ImageFont.truetype(FONT, size, index=FACES[face])


def din(size):
    return ImageFont.truetype(DIN, size)


def live():
    with Image.open(SRC) as im:
        im = im.convert('RGB')
        r = W / H
        w, h = im.size
        if w / h > r:
            nw = int(h * r); im = im.crop(((w - nw) // 2, 0, (w - nw) // 2 + nw, h))
        else:
            nh = int(w / r); im = im.crop((0, (h - nh) // 2, w, (h - nh) // 2 + nh))
        w, h = im.size
        im = im.crop((0, 0, int(w * 0.86), int(h * 0.86)))      # 去掉样片右下角自带的日期
        return im.resize((W, H), Image.LANCZOS).convert('RGBA')


def canister():
    with Image.open(GR1) as im:
        return im.convert('RGBA').crop((512, 112, 596, 256)).resize((70, 120), Image.LANCZOS)


def stock_info(d):
    """原厂取景信息示意（白字 + 细阴影）"""
    def t(x, y, s, size=20, anchor='la'):
        d.text((x + 1, y + 1), s, font=din(size), fill=(0, 0, 0, 160), anchor=anchor)
        d.text((x, y), s, font=din(size), fill=(255, 255, 255, 255), anchor=anchor)
    t(14, 10, 'P', 30)
    t(60, 14, 'AF-S   3:2   L   JPEG')
    t(W - 70, 14, '[ 999 ]', anchor='ra')
    d.rectangle((W - 56, 16, W - 22, 32), outline=(255, 255, 255, 255), width=2)
    d.rectangle((W - 52, 20, W - 34, 28), fill=(255, 255, 255, 255))
    d.rectangle((W - 21, 21, W - 18, 27), fill=(255, 255, 255, 255))
    t(20, H - 34, '1/250    F2.8    ±0.0    ISO 200', 24)
    t(W - 14, H - 34, 'WB AUTO', 20, anchor='ra')
    d.rectangle((W // 2 - 34, H // 2 - 26, W // 2 + 34, H // 2 + 26), outline=(255, 255, 255, 230), width=2)


def panel(base, box, alpha=150, radius=12):
    ov = Image.new('RGBA', base.size, (0, 0, 0, 0))
    ImageDraw.Draw(ov).rounded_rectangle(box, radius, fill=(16, 14, 12, alpha), outline=(255, 255, 255, 40))
    base.alpha_composite(ov)


def lamp(d, x, y, color):
    d.ellipse((x - 9, y - 9, x + 9, y + 9), fill=color + (90,))
    d.ellipse((x - 6, y - 6, x + 6, y + 6), fill=color + (255,))


def counter(d, cx, top):
    d.text((cx, top), '已拍 / 36', font=f(16), fill=(230, 230, 230), anchor='ma')
    d.text((cx - 38, top + 52), '07', font=din(20), fill=(150, 150, 150), anchor='mm')
    d.text((cx, top + 50), '08', font=din(46), fill=(248, 244, 236), anchor='mm')
    d.text((cx + 38, top + 52), '09', font=din(20), fill=(150, 150, 150), anchor='mm')
    d.polygon([(cx - 5, top + 22), (cx + 5, top + 22), (cx, top + 28)], fill=GOLD)


def side_panels(img, info):
    d = ImageDraw.Draw(img)
    if info:
        stock_info(d)
    panel(img, (12, 12, 150, 50))
    d = ImageDraw.Draw(img)
    lamp(d, 32, 31, (70, 220, 110))
    d.text((48, 31), '待拍摄', font=f(18), fill=(240, 240, 240), anchor='lm')
    panel(img, (W - 112, 96, W - 12, 372))
    img.alpha_composite(canister(), (W - 97, 110))
    d = ImageDraw.Draw(img)
    counter(d, W - 62, 246)
    panel(img, (12, H - 54, 300, H - 12))
    d = ImageDraw.Draw(img)
    d.rectangle((26, H - 42, 29, H - 24), fill=(230, 120, 160))
    d.text((40, H - 33), 'Portra 400', font=f(20, 'Semibold'), fill=(250, 250, 250), anchor='lm')
    d.text((288, H - 33), '柯达 Kodak', font=f(15), fill=(200, 200, 200), anchor='rm')
    return img


def film_edge(img):
    d = ImageDraw.Draw(img)
    panel(img, (12, 12, 132, 48), 140)
    d = ImageDraw.Draw(img)
    lamp(d, 32, 30, (70, 220, 110))
    d.text((48, 30), '待拍摄', font=f(17), fill=(240, 240, 240), anchor='lm')
    ov = Image.new('RGBA', img.size, (0, 0, 0, 0))
    o = ImageDraw.Draw(ov)
    y0 = H - 58
    o.rectangle((0, y0, W, H), fill=(40, 22, 8, 165))
    for x in range(8, W, 26):
        o.rounded_rectangle((x, y0 + 6, x + 14, y0 + 16), 3, fill=(0, 0, 0, 0))
        o.rounded_rectangle((x, H - 16, x + 14, H - 6), 3, fill=(0, 0, 0, 0))
    img.alpha_composite(ov)
    d = ImageDraw.Draw(img)
    orange = (255, 160, 60)
    d.text((24, y0 + 29), 'KODAK PORTRA 400', font=din(22), fill=orange, anchor='lm')
    cx = W // 2 + 20
    d.polygon([(cx - 92, y0 + 21), (cx - 92, y0 + 37), (cx - 80, y0 + 29)], fill=orange)
    d.text((cx - 50, y0 + 30), '07', font=din(22), fill=(190, 120, 50), anchor='mm')
    d.text((cx, y0 + 30), '08', font=din(32), fill=orange, anchor='mm')
    d.text((cx + 50, y0 + 30), '09', font=din(22), fill=(190, 120, 50), anchor='mm')
    d.text((W - 24, y0 + 29), '08 / 36', font=din(22), fill=orange, anchor='rm')
    return img


def label(img, s):
    d = ImageDraw.Draw(img)
    d.rectangle((0, 0, W, 40), fill=(20, 20, 20))
    d.text((W // 2, 20), s, font=f(20), fill=GOLD, anchor='mm')


def main():
    tiles = []
    a = side_panels(live(), info=True)
    b = side_panels(live(), info=False)
    c = film_edge(live())
    for img, s in ((a, '甲-1：半透明面板 + 原厂信息照常（会打架）'), (b, '甲-2：自动切原厂“只看取景”档 + 半透明面板'),
                   (c, '甲-3：隐藏原厂信息 + 底部半透明“片边”')):
        t = Image.new('RGB', (W, H + 40), (20, 20, 20))
        t.paste(img.convert('RGB'), (0, 40))
        label(t, s)
        tiles.append(t)
    pad = 16
    sheet = Image.new('RGB', (W, (H + 40) * 3 + pad * 2), (12, 12, 12))
    for i, t in enumerate(tiles):
        sheet.paste(t, (0, i * (H + 40 + pad)))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT)
    print(OUT)


if __name__ == '__main__':
    main()
