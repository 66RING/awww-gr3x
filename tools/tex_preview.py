"""质感出图预览：用参考模型（tools/tex_model.py，和固件逐字节一致）在一张 6000x4000 的样片上出各档效果，拼成一张图。
样片：GR1 实拍 ZC000302 去掉右下角原有日期的部分（只读引用，不改原文件），放大到 6000x4000、转成 JPEG 编码前的 YCbCr 4:2:2。
输出：work/v8/质感出图预览.png（缩小的整张 + 1:1 局部）。只在本机看，不发出去。
用法：.venv/bin/python -I tools/tex_preview.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tex_model as TM
from build_awww import LAB
from retext import FONT, FACES

SRC = LAB.parent / 'GR1-LUT-Firmware-Study/wide-crop/real-camera-V10/ZC000302.JPG'
OUT = LAB / 'work/v8/质感出图预览.png'
W, H = 6000, 4000
T = (2026, 11, 27, 21, 7, 42, 315)


def to_ycc(rgb):
    r, g, b = [rgb[..., k].astype(np.float64) for k in range(3)]
    y = 0.299 * r + 0.587 * g + 0.114 * b
    cb = 128 - 0.168736 * r - 0.331264 * g + 0.5 * b
    cr = 128 + 0.5 * r - 0.418688 * g - 0.081312 * b
    Y = np.clip(np.rint(y), 0, 255).astype(np.uint8)
    C = np.empty((rgb.shape[0], rgb.shape[1]), np.uint8)
    C[:, 0::2] = np.clip(np.rint((cb[:, 0::2] + cb[:, 1::2]) / 2), 0, 255)
    C[:, 1::2] = np.clip(np.rint((cr[:, 0::2] + cr[:, 1::2]) / 2), 0, 255)
    return Y, C


def to_rgb(Y, C):
    y = Y.astype(np.float64)
    cb = np.repeat(C[:, 0::2].astype(np.float64), 2, 1) - 128
    cr = np.repeat(C[:, 1::2].astype(np.float64), 2, 1) - 128
    r = y + 1.402 * cr
    g = y - 0.344136 * cb - 0.714136 * cr
    b = y + 1.772 * cb
    return np.clip(np.rint(np.stack([r, g, b], -1)), 0, 255).astype(np.uint8)


def render(Y0, C0, lv, tabs):
    Y, C = Y0.copy(), C0.copy()
    TM.process(Y, C, 1, lv, T, 256, TM.seed_of(T), tabs)
    return to_rgb(Y, C)


def label(im, text, size=30):
    d = ImageDraw.Draw(im)
    f = ImageFont.truetype(FONT, size, index=FACES['Medium'])
    d.rectangle((0, 0, d.textlength(text, font=f) + 20, size + 14), fill=(0, 0, 0))
    d.text((10, 5), text, font=f, fill=(255, 255, 255))
    return im


def main():
    src = Image.open(SRC).convert('RGB').crop((0, 0, 4200, 2800)).resize((W, H), Image.LANCZOS)
    Y0, C0 = to_ycc(np.asarray(src))
    tabs = TM.load_tables()
    tiles = []
    small = lambda a: Image.fromarray(a).resize((900, 600), Image.LANCZOS)
    tiles.append(label(small(to_rgb(Y0, C0)), '原图（缩小）'))
    for k, name in ((1, '弱'), (2, '中'), (3, '强')):
        tiles.append(label(small(render(Y0, C0, (0, k, 0, 0), tabs)), f'HDF 柔光 {name}（缩小）'))
    # 颗粒：1:1 局部（暗部到中灰）
    box = (2600, 2350, 3500, 2950)
    tiles.append(label(Image.fromarray(to_rgb(Y0, C0)).crop(box), '颗粒 关（1:1 局部）'))
    for k, name in ((1, '弱'), (2, '中'), (3, '强')):
        tiles.append(label(Image.fromarray(render(Y0, C0, (k, 0, 0, 0), tabs)).crop(box), f'颗粒 {name}（1:1 局部）'))
    # 时间戳：右下角 1:2
    corner = (W - 1800, H - 1200, W, H)
    for k, name in ((1, '日期'), (2, '日期时间')):
        a = Image.fromarray(render(Y0, C0, (0, 0, k, 0), tabs)).crop(corner).resize((900, 600), Image.LANCZOS)
        tiles.append(label(a, f'时间戳 {name}（右下角 1:2）'))
    # 画幅：缩小的整张
    names = ['3:2', '4:3', '1:1', '2.35:1', '16:9', '4:5', '6:7', '65:24']
    for k in (1, 2, 3, 5, 7):
        tiles.append(label(small(render(Y0, C0, (0, 0, 0, k), tabs)), f'画幅 {names[k]}（缩小）'))
    tiles.append(label(small(render(Y0, C0, (2, 2, 2, 3), tabs)), '组合：颗粒中 + HDF 中 + 日期时间 + 2.35:1'))
    cols = 2
    rows = -(-len(tiles) // cols)
    sheet = Image.new('RGB', (cols * 910 + 10, rows * 610 + 10), (30, 30, 30))
    for i, t in enumerate(tiles):
        r, c = divmod(i, cols)
        sheet.paste(t, (10 + c * 910, 10 + r * 610))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT)
    print(f'{OUT.relative_to(LAB)}：{len(tiles)} 格')


if __name__ == '__main__':
    main()
