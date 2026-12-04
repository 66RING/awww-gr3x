# -*- coding: utf-8 -*-
"""V26 对照图（只给机主看）：录像画幅在 电脑 / 以前的机内回放 / V26 机内回放 里各显示哪一块。
样片：机主 V25 录的 R0009919（2.35:1）、R0009922（6:7），只读副本 work/v25/真机录像_只读_勿外传。整幅画面用 AVFoundation encodedPixels 取（不按裁切），
电脑看到的用 cleanAperture 取（核对过：2.35 在整幅里从第 132 行起、6:7 从第 498 列起 = 居中）。
以前的机内回放：相机按 tkhd 宽高（1920x816 / 924x1080）配缓冲、照原 1920 宽的整幅数据读 → 2.35 只剩最上面 816 行（下面 264 行没了），
6:7 行宽对不上 → 横条（示意，按 924 宽重排同一块数据）。V26：tkhd 读成 1920x1080 整幅显示 + 按 mask_rects 第 8+画幅 项盖黑边。
屏 720x480，16:9 画面 y 38..442。输出 work/v26/录像回放裁切对照.jpg"""
import sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageFont

LAB = Path(__file__).resolve().parent.parent
GRAB = Path(sys.argv[1])          # avgrab 输出目录
OUT = LAB / 'work/v26/录像回放裁切对照.jpg'
W, H, FY, FH = 720, 480, 38, 404
RECTS = {3: (0, 86, 720, 306), 6: (186, 0, 346, 480)}
FONT = '/System/Library/Fonts/Hiragino Sans GB.ttc'


def screen_fit(img):
    """按原厂回放的放法：保持比例放进 720x404 的 16:9 区，居中"""
    s = Image.new('RGB', (W, H))
    iw, ih = img.size
    k = min(W / iw, FH / ih)
    r = img.resize((round(iw * k), round(ih * k)), Image.LANCZOS)
    s.paste(r, ((W - r.width) // 2, FY + (FH - r.height) // 2))
    return s


def v26(full, a):
    s = screen_fit(full)
    x, y, w, h = RECTS[a]
    d = ImageDraw.Draw(s)
    for box in ((0, 0, W, y), (0, y + h, W, H), (0, 0, x, H), (x + w, 0, W, H)):
        if box[2] > box[0] and box[3] > box[1]:
            d.rectangle([box[0], box[1], box[2] - 1, box[3] - 1], fill=(1, 1, 1))
    return s


def old(full, w, h):
    a = np.asarray(full)
    if w == 1920:
        return screen_fit(Image.fromarray(a[:h]))                     # 只取最上面 h 行
    flat = a.reshape(-1, 3)[:w * h]                                    # 行宽对不上：同一块数据按 w 宽读
    return screen_fit(Image.fromarray(flat.reshape(h, w, 3)))


def main():
    rows = []
    for no, a, (w, h), name in ((9919, 3, (1920, 816), '2.35:1'), (9922, 6, (924, 1080), '6:7')):
        full = Image.open(GRAB / f'av_Encod_R000{no}.MOV.png').convert('RGB')
        clean = Image.open(GRAB / f'av_Clean_R000{no}.MOV.png').convert('RGB')
        rows.append((name, [('电脑（成片，居中裁）', screen_fit(clean)), ('以前机内回放（示意）', old(full, w, h)),
                            ('V26 机内回放', v26(full, a))]))
    pad, top = 30, 60
    sheet = Image.new('RGB', (pad + 3 * (W + pad), top + 2 * (H + top) + 10), (245, 245, 247))
    d = ImageDraw.Draw(sheet)
    f = ImageFont.truetype(FONT, 28)
    for r, (name, panels) in enumerate(rows):
        for c, (t, im) in enumerate(panels):
            x, y = pad + c * (W + pad), top + r * (H + top)
            d.text((x, y - 42), f'{name}  {t}', fill=(29, 29, 31), font=f)
            sheet.paste(im, (x, y))
            d.rectangle([x - 1, y - 1, x + W, y + H], outline=(160, 160, 165))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT, quality=90)
    print(OUT)


if __name__ == '__main__':
    main()
