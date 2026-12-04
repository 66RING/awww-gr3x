"""V10 颗粒候选对照（只出预览，不改固件表）：V8 / V9 / 两个“胶片感”候选，在同一张样片上比。
机主 2026-11-28（V9 真机）："颗粒现在的感觉太硬了，没有上一版柔和，应该按胶片本身那种质感去做颗粒的呈现。"
固件里的颗粒算法不变（256x256 纹理 + 按亮度查表的幅度），只换纹理和幅度曲线：
  · 纹理 = 细颗粒 + 团簇两层（不同模糊半径）按方差混合，再用 tanh 把尖峰压圆（没有孤立的亮 / 暗点）；
  · 幅度曲线：中间偏暗处最明显，亮部收得更快（负片冲印后高光干净）。
输出 work/v10/颗粒对照.png。用法：.venv/bin/python -I tools/grain_compare10.py
"""
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from tex_preview import SRC, W, H, to_ycc, to_rgb, label
from build_awww import LAB

OUT = LAB / 'work/v10/颗粒对照.png'
TILE_STD = 32


def blur_noise(rng, sigma):
    n = rng.standard_normal((256, 256))
    f = np.fft.fftfreq(256)
    g = np.exp(-2 * (math.pi * sigma) ** 2 * (f[:, None] ** 2 + f[None, :] ** 2))
    t = np.real(np.fft.ifft2(np.fft.fft2(n) * g))
    return t / t.std()


def tile_old(sigma):
    t = blur_noise(np.random.default_rng(20261127), sigma) * TILE_STD
    return np.clip(np.round(t), -127, 127)


def tile_film(fine, clump, w_clump, soft):
    rng = np.random.default_rng(20261128)
    a, b = blur_noise(rng, fine), blur_noise(rng, clump)
    t = math.sqrt(1 - w_clump) * a + math.sqrt(w_clump) * b
    t = np.tanh(t / soft) * soft            # 压圆尖峰
    t = t / t.std() * TILE_STD
    return np.clip(np.round(t), -127, 127)


def curve_old():
    u = np.arange(256) / 255
    return 0.3 + 2.8 * u * (1 - u)


def curve_film():
    """峰值在 u≈0.4，亮部收得快、暗部留一点"""
    u = np.arange(256) / 255
    c = np.exp(-((u - 0.40) / 0.28) ** 2)
    c = c * (1 - 0.6 * np.clip((u - 0.6) / 0.4, 0, 1))
    return 0.2 + 0.95 * c / c.max() * 1.2


def apply(Y, tile, curve, std):
    h, w = Y.shape
    rng = np.random.default_rng(1)
    t = np.zeros((h, w))
    for by in range(0, h, 128):
        for bx in range(0, w, 128):
            ox, oy = rng.integers(0, 256, 2)
            yy = (np.arange(by, min(by + 128, h)) + oy) & 255
            xx = (np.arange(bx, min(bx + 128, w)) + ox) & 255
            t[by:by + len(yy), bx:bx + len(xx)] = tile[np.ix_(yy, xx)]
    K = np.round(4096 * std * curve / TILE_STD)
    d = np.floor((t * K[Y] * 256 + (1 << 19)) / (1 << 20))
    return np.clip(Y + d, 0, 255).astype(np.uint8)


VARIANTS = [
    ('V8（σ0.9，4/7/11）', tile_old(0.9), curve_old(), (4, 7, 11)),
    ('V9（σ1.3，6/10/16）', tile_old(1.3), curve_old(), (6, 10, 16)),
    ('V10 候选 A：细颗粒 + 少量团簇（5/8/12）', tile_film(0.9, 1.6, 0.30, 2.4), curve_film(), (5, 8, 12)),
    ('V10 候选 B：再柔一点（5/8/13）', tile_film(1.05, 1.5, 0.25, 2.2), curve_film(), (5, 8, 13)),
]


def main():
    src = Image.open(SRC).convert('RGB').crop((0, 0, 4200, 2800)).resize((W, H), Image.LANCZOS)
    Y0, C0 = to_ycc(np.asarray(src))
    box = (2600, 2350, 3500, 2950)
    big = (1500, 1200, 4200, 3000)
    tiles = []
    for name, tile, curve, stds in VARIANTS:
        for lv, tag in ((1, '中'), (2, '强')):
            Y = apply(Y0, tile, curve, stds[lv])
            rgb = to_rgb(Y, C0)
            tiles.append(label(Image.fromarray(rgb).crop(box), f'{name} {tag}（1:1 局部）'))
            tiles.append(label(Image.fromarray(rgb).crop(big).resize((900, 600), Image.LANCZOS), f'{name} {tag}（1:3，像手机看整张）'))
    cols = 4
    rows = -(-len(tiles) // cols)
    sheet = Image.new('RGB', (cols * 910 + 10, rows * 610 + 10), (30, 30, 30))
    for i, t in enumerate(tiles):
        r, c = divmod(i, cols)
        sheet.paste(t, (10 + c * 910, 10 + r * 610))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT)
    print(OUT.relative_to(LAB), len(tiles), '格')


if __name__ == '__main__':
    main()
