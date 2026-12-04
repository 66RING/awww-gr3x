"""V11 时间戳 / 暗角预览：拿一张样片走 tools/tex_model11.py 的整数模型（和固件逐位一致的那份），出 3:2 / 16:9 / 1:1 三张 + 时间戳放大，
旁边放机主给的参考图放大。只看效果，不进固件。
用法：.venv/bin/python -I tools/stamp_preview11.py   输出 work/v11/时间戳暗角预览.png
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tex_model11 as TM
from build_awww import LAB
from retext import FONT, FACES

SRC = LAB.parent / 'GRLife-GR1-Research/film-page/full-preview/texture-grain-street.jpg'
REF = LAB / 'work/v11/时间戳参考_放大.png'
OUT = LAB / 'work/v11/时间戳暗角预览.png'


def to_ycc(rgb):
    a = rgb.astype(np.float64)
    y = 0.299 * a[..., 0] + 0.587 * a[..., 1] + 0.114 * a[..., 2]
    cb = 128 + (a[..., 2] - y) / 1.772
    cr = 128 + (a[..., 0] - y) / 1.402
    Y = np.clip(np.round(y), 0, 255).astype(np.uint8)
    C = np.zeros((rgb.shape[0] // 2, rgb.shape[1]), np.uint8)
    C[:, 0::2] = np.clip(np.round(cb[0::2, 0::2]), 0, 255)
    C[:, 1::2] = np.clip(np.round(cr[0::2, 0::2]), 0, 255)
    return Y, C


def to_rgb(Y, C):
    cb = np.repeat(np.repeat(C[:, 0::2].astype(np.float64), 2, 0), 2, 1) - 128
    cr = np.repeat(np.repeat(C[:, 1::2].astype(np.float64), 2, 0), 2, 1) - 128
    y = Y.astype(np.float64)
    r = y + 1.402 * cr
    g = y - 0.344136 * cb - 0.714136 * cr
    b = y + 1.772 * cb
    return np.clip(np.stack([r, g, b], -1), 0, 255).astype(np.uint8)


def run(img, asp, st, vg):
    rgb = np.array(img.convert('RGB'))
    h, w = rgb.shape[:2]
    rgb = rgb[:h & ~1, :w & ~1]
    Y, C = to_ycc(rgb)
    info = {}
    TM.process(Y, C, 2, (0, 0, st, asp, vg), (2025, 5, 28, 18, 30, 0, 0), 256, 1, TM.load_tables(), info=info)
    return Image.fromarray(to_rgb(Y, C)), info


def main():
    TM.TABLES.write_bytes(TM.tables())
    src = Image.open(SRC).convert('RGB')
    src = src.resize((3000, 2000), Image.LANCZOS) if src.width != 3000 else src
    lf = ImageFont.truetype(FONT, 26, index=FACES['Medium'])
    tiles = []
    for asp, st, vg, name in ((0, 1, 2, '3:2 · 年月日 · 暗角中'), (4, 2, 1, '16:9 · 年月日+时间 · 暗角弱'), (2, 1, 3, '1:1 · 年月日 · 暗角强')):
        im, info = run(src, asp, st, vg)
        tiles.append((im, info, name))
    W = 1500
    rows = []
    for im, info, name in tiles:
        small = im.resize((W, W * im.height // im.width), Image.LANCZOS)
        bx0, by0, bx1, by1 = info['box']
        pad = 40
        z = im.crop((bx0 - pad, by0 - pad, bx1 + pad, by1 + pad))
        z = z.resize((W, W * z.height // z.width), Image.NEAREST if z.width > W else Image.LANCZOS)
        t = Image.new('RGB', (W, 50 + small.height + 10 + z.height), (16, 16, 16))
        ImageDraw.Draw(t).text((20, 25), name + f'   字高 {info["dh"]} 像素（短边 {min(info["rect"][2:])}）', font=lf, fill=(233, 194, 122), anchor='lm')
        t.paste(small, (0, 50))
        t.paste(z, (0, 60 + small.height))
        rows.append(t)
    ref = Image.open(REF).convert('RGB')
    ref = ref.resize((W, W * ref.height // ref.width), Image.LANCZOS)
    rt = Image.new('RGB', (W, 50 + ref.height), (16, 16, 16))
    ImageDraw.Draw(rt).text((20, 25), '参考：机主给的真胶片时间戳（放大）', font=lf, fill=(233, 194, 122), anchor='lm')
    rt.paste(ref, (0, 50))
    rows.insert(0, rt)
    sheet = Image.new('RGB', (W, sum(r.height + 16 for r in rows)), (8, 8, 8))
    y = 0
    for r in rows:
        sheet.paste(r, (0, y))
        y += r.height + 16
    sheet.save(OUT)
    print(OUT)


if __name__ == '__main__':
    main()
