"""V12 回放胶片图标：和取景图标（tools/make_film_icons.py V8 版）同一个设计，按 64x64 重新渲染（机主 7.3："用我们做好的胶片小图标，放大一些"）。
胶片桶从这卷的胶片页裁（canister_art_v8.source），下半压暗写白色简称，圆角 + 灰框；透明度只有 0 / 255。
1 / 2 / 31（理光正片 / 负片 / 高反差黑白，原厂模式）取景用原厂图标；回放这里也按同一设计做，简称 POSI / NEGA / HCBW（暂定）。
输出：src/pb_icons12.bin（胶片 1..PB_FILMS 每卷 64x64 个 u16 RGB565，0 = 透明；没有的胶片整块 0），work/v12/回放图标/Lnn.png、总览.png
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
from make_film_icons import SHORT8, CANISTER, BORDER, FONT, LAB
from canister_art_v8 import source

W = 64
PB_FILMS = 52
SHORT = {**SHORT8, 1: 'POSI', 2: 'NEGA', 31: 'HCBW'}
OUT_BIN = LAB / 'src/pb_icons12.bin'
OUT_DIR = LAB / 'work/v12/回放图标'


def render(n):
    big = 8
    band = W // 2                                                  # V8：字条占一半高
    can = Image.open(source(n)).convert('RGB').crop(CANISTER)
    bg = Image.new('RGB', (W, W), (26, 24, 22))
    cw = round(W * 31 / 40)
    can = can.resize((cw, W), Image.LANCZOS).filter(ImageFilter.UnsharpMask(1, 60, 2))
    bg.paste(can, ((W - cw) // 2, -1))
    a = np.asarray(bg, float).copy()
    a[W - band:] = a[W - band:] * 0.25 + 10 * 0.75
    text = SHORT[n]
    im = Image.new('L', (W * big, band * big), 0)
    pad_x, pad_y = 8, 8
    for size in range(band + 2, 6, -1):
        f = ImageFont.truetype(FONT, size * big)
        l, t, r, b = f.getbbox(text)
        if r - l <= (W - pad_x) * big and b - t <= (band - pad_y) * big:
            break
    ImageDraw.Draw(im).text(((W * big - (r - l)) // 2 - l, (band * big - (b - t)) // 2 - t), text, font=f, fill=255)
    m = np.asarray(im.resize((W, band), Image.BOX), float)[..., None] / 255
    a[W - band:] = a[W - band:] * (1 - m) + 255 * m
    S = big
    rad = 8
    mask = Image.new('L', (W * S, W * S), 0)
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, W * S - 1, W * S - 1), rad * S, fill=255)
    ring = Image.new('L', (W * S, W * S), 0)
    ImageDraw.Draw(ring).rounded_rectangle((0, 0, W * S - 1, W * S - 1), rad * S, outline=255, width=2 * S)
    alpha = np.asarray(mask.resize((W, W), Image.BOX), float) / 255
    edge = np.asarray(ring.resize((W, W), Image.BOX), float)[..., None] / 255
    a = a * (1 - edge) + np.array(BORDER, float) * edge
    out = np.dstack([a.round().clip(0, 255), np.where(alpha >= 0.5, 255, 0)]).astype(np.uint8)
    out[out[..., 3] == 0, :3] = 0
    return out


def rgb565(a):
    r, g, b, al = (a[..., k].astype(np.uint32) for k in range(4))
    v = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
    v = np.where(v == 0, 1, v)                                     # 不透明的纯黑记成 1，0 留给透明
    return np.where(al > 0, v, 0).astype('<u2')


def expand(v):
    """固件里的 RGB565 → ARGB8888（和 src/v12_film.s pb_draw 同一算法），给仿真对照"""
    v = v.astype(np.uint32)
    r, g, b = (v >> 11) & 31, (v >> 5) & 63, v & 31
    r, g, b = (r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)
    return np.where(v != 0, 0xFF000000 | (r << 16) | (g << 8) | b, 0).astype(np.uint32)


def films():
    return [n for n in range(1, PB_FILMS + 1) if n in SHORT and source(n).exists()]


def build(write=True):
    blob = bytearray(PB_FILMS * W * W * 2)
    icons = {}
    for n in films():
        a = render(n)
        icons[n] = a
        o = (n - 1) * W * W * 2
        blob[o:o + W * W * 2] = rgb565(a).tobytes()
    if write:
        OUT_BIN.write_bytes(bytes(blob))
        OUT_DIR.mkdir(parents=True, exist_ok=True)
        for n, a in icons.items():
            Image.fromarray(a).save(OUT_DIR / f'L{n:02d}.png')
        cols = 9
        sheet = Image.new('RGBA', (cols * 140, -(-len(icons) // cols) * 150), (30, 30, 30, 255))
        d = ImageDraw.Draw(sheet)
        for k, (n, a) in enumerate(sorted(icons.items())):
            x, y = (k % cols) * 140 + 6, (k // cols) * 150 + 6
            sheet.alpha_composite(Image.fromarray(a).resize((128, 128), Image.NEAREST), (x, y))
            d.text((x, y + 130), f'{n:02d} {SHORT[n]}', fill=(200, 200, 200, 255))
        sheet.save(OUT_DIR / '总览.png')
    return bytes(blob), sorted(icons)


if __name__ == '__main__':
    b, ns = build()
    print(f'{len(ns)} 卷：{ns}；{len(b)} 字节 → {OUT_BIN}')
