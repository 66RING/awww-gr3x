# -*- coding: utf-8 -*-
"""V25 对照图：录像机内回放遮幅（只给机主看，样片是机主卡上的 R0004272.MOV 首帧缩略图 PXTH）。
屏 720x480；原厂回放录像：16:9 画面占满左右、上下黑边（按取景录像框同一套几何：y 38..442，src/v24_film.s mask_rects 第 8–15 项）。
V25：按录像里记下的画幅，在画面外再盖纯黑（和取景遮幅同一张位置表）。输出 work/v25/录像回放遮幅对照.jpg"""
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

LAB = Path(__file__).resolve().parent.parent
SRC = LAB / 'work/v25/_pxth_R0004272.png'
OUT = LAB / 'work/v25/录像回放遮幅对照.jpg'
W, H = 720, 480
FRAME = (0, 38, 720, 404)          # 16:9 画面在屏上的位置
RECTS = {'4:3': (90, 0, 540, 480), '1:1': (158, 0, 404, 480), '2.35:1': (0, 86, 720, 306),
         '4:5': (198, 0, 324, 480), '6:7': (186, 0, 346, 480), '65:24': (0, 106, 720, 266)}
FONT = '/System/Library/Fonts/Hiragino Sans GB.ttc'


def screen(aspect=None):
    s = Image.new('RGB', (W, H), (0, 0, 0))
    fr = Image.open(SRC).convert('RGB').resize((FRAME[2], FRAME[3]), Image.LANCZOS)
    s.paste(fr, FRAME[:2])
    if aspect:
        x, y, w, h = RECTS[aspect]
        d = ImageDraw.Draw(s)
        d.rectangle([0, 0, W - 1, y - 1], fill=(1, 1, 1)) if y else None
        d.rectangle([0, y + h, W - 1, H - 1], fill=(1, 1, 1)) if y + h < H else None
        d.rectangle([0, 0, x - 1, H - 1], fill=(1, 1, 1)) if x else None
        d.rectangle([x + w, 0, W - 1, H - 1], fill=(1, 1, 1)) if x + w < W else None
    return s


def main():
    panels = [('现在（V24）：回放是整幅 16:9', None), ('V25：6:7（这条录像）', '6:7'),
              ('V25：2.35:1', '2.35:1'), ('V25：4:5', '4:5')]
    pad, top = 40, 70
    sheet = Image.new('RGB', (pad + 2 * (W + pad), top + 2 * (H + top) + 20), (245, 245, 247))
    d = ImageDraw.Draw(sheet)
    f1 = ImageFont.truetype(FONT, 30)
    for k, (title, a) in enumerate(panels):
        x = pad + (k % 2) * (W + pad)
        y = top + (k // 2) * (H + top)
        d.text((x, y - 46), title, fill=(29, 29, 31), font=f1)
        sheet.paste(screen(a), (x, y))
        d.rectangle([x - 1, y - 1, x + W, y + H], outline=(160, 160, 165))
    sheet.save(OUT, quality=92)
    print(OUT)


if __name__ == '__main__':
    main()
