"""第 18 卷改回 GR1 V43 定下的 Kodak TRI-X 400（之前 IIIx 页面沿用了旧母版里的 Classic Mono）。

配方本来就是 TRI-X：IIIx 用的 L18.G2P（sha256 056d83ad…）和 GR1 V43–V47 对应表里"18 Kodak TRI-X 400，来源 trix400"是同一个文件，
所以只改页面、图标和名字，不用重新拟合。

页面来源：GR1 V43 TRI-X 卡素材的整页回读（`GR-2013-Color-Lab/deliverables/AWWW V43 Kodak TRI-X 400 完整SD素材/整页回读/30　Kodak TRI-X 400.png`），
它是 GR1 的索引色（134 色），背景渐变直接用会有色带。所以以全彩母版 R18A（Classic Mono，同一个渲染、同一个位置）为底，
只换两块：
  · 胶片桶：桶框内和回读相差大于 30 的像素（桶身由银变黑、标签、侧边竖字）取回读，边缘羽化 1 像素；
  · 右侧文字栏：整块取回读（底色是纯页面底色，文字是索引色也看不出）。
  · 黄标签：回读的调色板把它量化成了几块（左侧高光成了粉色 252,199,174，中间一块发绿），有明显色彩断层。
    重画：标签区内的亮度用平滑曲面（x 四次、y 二次）拟合，颜色按 V43 全彩胶片桶（电脑交互预览里嵌的 webp）
    标签上"亮度→颜色"的对应关系上色；深色字按覆盖率和字色混合，保留原来的字形。
页码区由 renumber.py 统一改。之后照常 relayout720 → tune_canister → renumber。
用法：.venv/bin/python -I tools/make_r18_trix.py <全彩母版 R18A.png> <回读 png> <输出 640 母版 R18A.png>
"""
import base64
import io
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

CANISTER = (118, 98, 290, 372)       # 640 母版坐标
TEXT = (395, 95, 632, 345)


SPRITE_HTML = Path(__file__).resolve().parents[2] / 'GR-2013-Color-Lab/deliverables/AWWW V43 Kodak TRI-X 400 完整SD素材/AWWW Kodak TRI-X 400 电脑交互预览.html'
LABEL = (128, 228, 275, 340)         # 黄标签所在范围（640 母版坐标）
TEXT_RGB = np.array([34, 32, 38], float)


def gold_curve():
    """V43 全彩胶片桶标签：亮度 → 颜色（每 1 级亮度一个颜色，两头外推成常数）"""
    t = SPRITE_HTML.read_text(encoding='utf-8')
    media = json.loads(t.partition('const media = ')[2].partition('\n')[0][:-1])
    im = Image.open(io.BytesIO(base64.b64decode(media['cartridges']['17'].split(',', 1)[1]))).convert('RGB')
    lab = np.asarray(im, float)[340:550, 345:585]
    m = (lab[..., 0] > 120) & (lab[..., 0] - lab[..., 2] > 50)
    L, c = lab.mean(2)[m], lab[m]
    bins = np.arange(int(L.min()) + 2, int(L.max()) - 1)
    keys, vals = [], []
    for b in bins:
        sel = np.abs(L - b) < 3
        if sel.sum() > 20:
            keys.append(b)
            vals.append(np.median(c[sel], 0))
    keys, vals = np.array(keys, float), np.array(vals)
    return lambda x: np.stack([np.interp(x, keys, vals[:, k]) for k in range(3)], -1)


def flood(mask, seed):
    """mask（布尔）里和 seed 连通的那一块"""
    from PIL import ImageDraw
    im = Image.fromarray(np.where(mask, 255, 0).astype(np.uint8)).copy()   # fromarray 是只读缓冲，floodfill 会悄悄不生效
    ImageDraw.floodfill(im, seed, 128)
    return np.asarray(im) == 128


def fill_holes(mask):
    """mask 里被围住的洞（标签上的字）填上：从边框泼水，泼不到的就是洞"""
    outside = flood(~np.pad(mask, 1), (0, 0))
    return ~outside[1:-1, 1:-1]


def redraw_label(o, r):
    x0, y0, x1, y1 = LABEL
    c = r[y0:y1, x0:x1]
    gold = (c[..., 0] > 120) & (c[..., 0] - c[..., 2] > 40)          # 回读里的标签色（含粉色高光、发绿那块）
    # 闭运算只用 3：标签左边和侧边条上的橙色标志只隔约 3 像素，用 5 会连成一块
    im = Image.fromarray(np.where(gold, 255, 0).astype(np.uint8)).filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.MinFilter(3))
    closed = np.asarray(im) > 0
    ys, xs = np.nonzero(closed)
    k = np.argmin(np.abs(xs - np.median(xs)) + np.abs(ys - np.median(ys)))
    area = fill_holes(flood(closed, (int(xs[k]), int(ys[k]))))      # 只要标签这一整块，不要侧边条上的橙色标志
    gold &= area
    area &= ~((c.max(2) - c.min(2) < 25) & (c.mean(2) > 150))      # 别把右边条码的白底吃进来
    L = c.mean(2)
    ys, xs = np.nonzero(gold)
    u, v = (xs - xs.mean()) / 50, (ys - ys.mean()) / 50
    A = np.stack([u ** i * v ** j for i in range(5) for j in range(3)], 1)
    coef, *_ = np.linalg.lstsq(A, L[gold], rcond=None)
    YY, XX = np.mgrid[0:c.shape[0], 0:c.shape[1]]
    U, V = (XX - xs.mean()) / 50, (YY - ys.mean()) / 50
    Lfit = sum(coef[k] * U ** i * V ** j for k, (i, j) in enumerate((i, j) for i in range(5) for j in range(3)))
    base = gold_curve()(Lfit)
    alpha = np.clip((Lfit - L) / np.maximum(Lfit - TEXT_RGB.mean(), 1), 0, 1)
    alpha[gold] = 0
    new = base * (1 - alpha[..., None]) + TEXT_RGB * alpha[..., None]
    feather = np.asarray(Image.fromarray(np.where(area, 255, 0).astype(np.uint8)).filter(ImageFilter.MinFilter(3))
                         .filter(ImageFilter.GaussianBlur(0.7)), float)[..., None] / 255
    o[y0:y1, x0:x1] = o[y0:y1, x0:x1] * (1 - feather) + new * feather
    return int(area.sum())


def main(master, readback, out):
    m = np.asarray(Image.open(master).convert('RGB')).astype(float)
    r = np.asarray(Image.open(readback).convert('RGB')).astype(float)
    assert m.shape == r.shape == (480, 640, 3)
    d = np.abs(r - m).max(2)
    mask = np.zeros((480, 640))
    x0, y0, x1, y1 = CANISTER
    mask[y0:y1, x0:x1] = d[y0:y1, x0:x1] > 30
    mimg = Image.fromarray((mask * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(1))
    a = np.asarray(mimg, float)[..., None] / 255
    o = m * (1 - a) + r * a
    x0, y0, x1, y1 = TEXT
    o[y0:y1, x0:x1] = r[y0:y1, x0:x1]
    print('黄标签重画', redraw_label(o, r), '像素')
    Image.fromarray(o.round().clip(0, 255).astype(np.uint8)).save(out)
    print(out, '桶框内换了', int(mask.sum()), '像素')


if __name__ == '__main__':
    main(*sys.argv[1:4])
