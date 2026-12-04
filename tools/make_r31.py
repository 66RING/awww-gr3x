"""第 31 卷"高反差黑白"页面：以理光正片 R01A 为底，按同一套画风改出来。

桶身：红色桶身 → 黑色，橙红色齿纹和标签色条 → 浅灰白，标签纸去黄变白；
      标签字 POSITIVE → HI-CON，侧边竖字 POS → B&W；RICOH、GR / 2013、FILM EFFECT、侧边标志不动。
右侧文字：标题、副标题、说明、适合四行按原字体字号重写（retext 拟合的参数）。
页角计数不在这里改，由 renumber.py 统一改成新顺序。

用法：.venv/bin/python -I tools/make_r31.py work/pages720/orig/R01A.png work/pages720/orig/R31A.png
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
from colorlab import to_lab, to_rgb
from retext import font, replace

PAGE_BG = np.array([16, 16, 15.])
BODY = (155, 105, 276, 366)          # 桶身范围（侧边条在 x<155，后面那只桶的标签色相不同，不受影响）
LABEL = (171, 238, 268, 296)         # 白色标签
LABEL_TEXT = (176, 254, 256, 283)    # POSITIVE 所在（标签纸是斜的平行四边形，这个框在纸面内部）
SPINE_TEXT = (130, 174, 153, 220)    # 侧边竖字 POS
HELV = '/System/Library/Fonts/HelveticaNeue.ttc'


def smooth(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0, 1)
    return t * t * (3 - 2 * t)


def recolor_body(a):
    x0, y0, x1, y1 = BODY
    lab = to_lab(a[y0:y1, x0:x1])
    L, A, B = lab[..., 0], lab[..., 1], lab[..., 2]
    C = np.hypot(A, B)
    hue = np.degrees(np.arctan2(B, A))
    w = smooth(5, 12, C) * (1 - smooth(55, 65, hue)) * smooth(-30, -15, hue)
    dark, light = .55 * L, np.minimum(1.22 * L, 94)
    L2 = dark + (light - dark) * smooth(42, 56, L)
    out = np.stack([L + w * (L2 - L), A * (1 - w), B * (1 - w)], -1)
    a = a.copy()
    a[y0:y1, x0:x1] = to_rgb(out)
    return a


def whiten_label(a):
    """标签纸去黄、略提亮，变成更干净的白（只动亮的纸面，不动边缘阴影）"""
    x0, y0, x1, y1 = LABEL
    lab = to_lab(a[y0:y1, x0:x1])
    L = lab[..., 0]
    w = smooth(60, 75, L)
    lab[..., 1] *= 1 - w
    lab[..., 2] *= 1 - w
    lab[..., 0] = L + w * (np.minimum(L * 1.04, 97) - L)
    a = a.copy()
    a[y0:y1, x0:x1] = to_rgb(lab)
    return a


def erase_rows(a, box, is_mark):
    """box 里 is_mark 为真的像素，用同一行左右最近的非字像素线性插值补上（桶身是竖直圆柱，横向渐变）。
    is_mark 可以是函数（按区域像素判断）或现成的布尔遮罩。"""
    x0, y0, x1, y1 = box
    a = a.copy()
    reg = a[y0:y1, x0:x1].astype(float)
    m = is_mark(reg) if callable(is_mark) else is_mark.copy()
    m = m | np.roll(m, 1, 0) | np.roll(m, -1, 0) | np.roll(m, 1, 1) | np.roll(m, -1, 1)
    xs = np.arange(x1 - x0)
    for r in range(y1 - y0):
        bad = m[r]
        if bad.any() and (~bad).sum() >= 2:
            for c in range(3):
                reg[r, bad, c] = np.interp(xs[bad], xs[~bad], reg[r, ~bad, c])
    a[y0:y1, x0:x1] = reg.round().astype(np.uint8)
    return a


def erase_cols(a, box, is_mark):
    """同上，按列插值（侧边条是竖直的深色条，纵向基本不变）"""
    t = erase_rows(a.transpose(1, 0, 2).copy(), (box[1], box[0], box[3], box[2]),
                   lambda reg: is_mark(reg.transpose(1, 0, 2)).T)
    return t.transpose(1, 0, 2).copy()


def stamp(a, text, size, center, angle, color, face=1, vertical=False):
    """在 center 处盖一行字：4 倍大渲染 → 旋转 → 缩回，抗锯齿和原图接近"""
    f = ImageFont.truetype(HELV, size * 4, index=face)
    l, t, r, b = f.getbbox(text)
    im = Image.new('L', (r - l + 40, b - t + 40), 0)
    ImageDraw.Draw(im).text((20 - l, 20 - t), text, font=f, fill=255)
    if vertical:
        im = im.rotate(-90, expand=True)
    im = im.rotate(angle, resample=Image.BICUBIC, expand=True)
    im = im.resize((max(1, im.width // 4), max(1, im.height // 4)), Image.LANCZOS)
    m = np.asarray(im).astype(float)[..., None] / 255
    h, w = m.shape[:2]
    x, y = int(round(center[0] - w / 2)), int(round(center[1] - h / 2))
    a = a.copy()
    reg = a[y:y + h, x:x + w].astype(float)
    a[y:y + h, x:x + w] = np.clip(reg * (1 - m) + np.array(color, float) * m, 0, 255).round().astype(np.uint8)
    return a


def text_color(a, box):
    x0, y0, x1, y1 = box
    reg = a[y0:y1, x0:x1].reshape(-1, 3).astype(float)
    d = np.abs(reg - PAGE_BG).max(1)
    return reg[d >= np.percentile(d, 99)].mean(0)


def line(a, erase, face, size, left, top, color, bold, text):
    f = font(size, face)
    p = dict(size=size, face=face, x=left - f.getbbox('理')[0], y=top - f.getbbox('理')[1],
             color=np.array(color, float), bg=PAGE_BG, bold=bold)
    return replace(a, p, erase, text)


def ink_top_left(a, box):
    x0, y0, x1, y1 = box
    reg = a[y0:y1, x0:x1].astype(float)
    ys, xs = np.nonzero(np.abs(reg - PAGE_BG).max(2) > 60)
    return x0 + xs.min(), y0 + ys.min()


def label_letters(a):
    """原图上标签字的遮罩：纸面低彩度，POSITIVE 是暗红色，按彩度分开（纸面左亮右暗，不能按亮度分）"""
    x0, y0, x1, y1 = LABEL_TEXT
    lab = to_lab(a[y0:y1, x0:x1])
    L, C = lab[..., 0], np.hypot(lab[..., 1], lab[..., 2])
    paper = np.percentile(L, 90, axis=0)          # 每一列的纸面亮度（右半边在阴影里更暗）
    return (C > 9) | (L < paper - 6)


def make(a):
    letters = label_letters(a)
    a = recolor_body(a)
    a = whiten_label(a)
    a = erase_rows(a, LABEL_TEXT, letters)
    a = stamp(a, 'HI-CON', 18, (217, 268), 6.5, (28, 28, 28), face=1)
    a = erase_cols(a, SPINE_TEXT, lambda reg: reg.mean(2) > 110)
    a = stamp(a, 'B&W', 15, (141.5, 197), 0, (238, 238, 236), face=1, vertical=True)

    # 右侧文字：位置、颜色取原文
    rows = {
        'title': ((488, 164, 660, 206), 'Semibold', 29, .25, '高反差黑白'),
        'sub': ((488, 206, 705, 232), 'Regular', 15, .15, '机内效果  ·  Hi-Contrast B&W'),
        'desc': ((488, 250, 705, 278), 'Semibold', 16, .25, '理光本身的高反差黑白效果。'),
        'suit': ((528, 282, 705, 308), 'Medium', 15, .2, '街头光影、硬朗的黑白'),
    }
    for box, face, size, bold, text in rows.values():
        left, top = ink_top_left(a, box)
        a = line(a, box, face, size, left, top, text_color(a, box), bold, text)
    return a


if __name__ == '__main__':
    src, dst = sys.argv[1], sys.argv[2]
    a = np.asarray(Image.open(src).convert('RGB'))
    Image.fromarray(make(a)).save(dst)
    print('写出', dst)
