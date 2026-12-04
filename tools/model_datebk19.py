"""V19 时间戳定稿模型（机主 2026-12-01「定这版」，预览 work/v19/理光日期_*.jpg）。
胶片机日期背模型（洗出来的照片上那种）：
红/橙 LED 透过七段字模，从片基一侧给底片加曝光 → 冲洗放大后：
  · 是"加光"：暗处一团亮橙、字芯被冲成黄白；亮处几乎看不出来（天空上日期会消失）
  · 光穿过片基会散开：字边糊、有一圈红橙光晕（halation）
  · 字在胶片里，带和画面一样的颗粒
  · 七段字略斜、段与段有缝、段头圆；年份前一个撇；月日不补零（'26 12 1）
"""
import sys, numpy as np
from PIL import Image, ImageDraw, ImageFilter
SEG7 = {0: 'abcdef', 1: 'bc', 2: 'abged', 3: 'abgcd', 4: 'fgbc', 5: 'afgcd', 6: 'afgedc', 7: 'abc', 8: 'abcdefg', 9: 'abcdfg'}

def glyph_mask(text, H, slant=0.14, ss=4):
    """H = 字高(px)。返回 float 掩膜（0..1）"""
    h = H * ss; w = h * .52; t = h * .13; gap = t * .32; adv = w + h * .30
    W = int(len(text) * adv + h); im = Image.new('L', (W, int(h * 1.4)), 0); d = ImageDraw.Draw(im)
    y0 = h * .2
    def seg(x0, y0_, x1, y1_):                          # 段：液晶字模的尖头六边形（两头 45° 尖）
        r = t / 2
        if y0_ == y1_:
            pts = [(x0, y0_), (x0 + r, y0_ - r), (x1 - r, y0_ - r), (x1, y0_), (x1 - r, y0_ + r), (x0 + r, y0_ + r)]
        elif x0 == x1:
            pts = [(x0, y0_), (x0 + r, y0_ + r), (x0 + r, y1_ - r), (x0, y1_), (x0 - r, y1_ - r), (x0 - r, y0_ + r)]
        else:
            d.line((x0, y0_, x1, y1_), fill=255, width=int(t)); return
        d.polygon(pts, fill=255)
    x = h * .3
    for ch in text:
        if ch == ' ': x += adv * .55; continue
        if ch == "'":
            seg(x + w * .2, y0 + t * .3, x + w * .1, y0 + h * .28); x += w * .55; continue
        L, R, T, M, B = x + t / 2, x + w - t / 2, y0 + t / 2, y0 + h / 2, y0 + h - t / 2
        P = {'a': (L + gap, T, R - gap, T), 'b': (R, T + gap, R, M - gap), 'c': (R, M + gap, R, B - gap),
             'd': (L + gap, B, R - gap, B), 'e': (L, M + gap, L, B - gap), 'f': (L, T + gap, L, M - gap), 'g': (L + gap, M, R - gap, M)}
        for s in SEG7[int(ch)]: seg(*P[s])
        x += adv
    im = im.crop((0, 0, int(x + h * .3), im.height))
    im = im.transform(im.size, Image.AFFINE, (1, slant, -slant * im.height * .5, 0, 1, 0), Image.BICUBIC)   # 斜体
    im = im.resize((max(1, im.width // ss), max(1, im.height // ss)), Image.LANCZOS)
    return np.asarray(im).astype(np.float32) / 255

def srgb2lin(a): return np.where(a <= .04045, a / 12.92, ((a + .055) / 1.055) ** 2.4)
def lin2srgb(a): return np.where(a <= .0031308, a * 12.92, 1.055 * np.clip(a, 0, None) ** (1 / 2.4) - .055)

def imprint(img, text, seed=1, bw=False):
    a = np.asarray(img.convert('RGB')).astype(np.float32) / 255; Hh, Ww = a.shape[:2]; S = min(Hh, Ww)
    H = int(S * .030)                                    # 字高 ≈ 短边 3%
    m = glyph_mask(text, H)
    x1 = int(Ww - S * .10); y1 = int(Hh - S * .075)      # 右下角，右距 / 下距按短边
    pad = H * 2; X0, Y0 = x1 - m.shape[1] - pad, y1 - m.shape[0] - pad
    box = np.zeros((m.shape[0] + 2 * pad, m.shape[1] + 2 * pad), np.float32); box[pad:pad + m.shape[0], pad:pad + m.shape[1]] = m
    def gb(x, s): return np.asarray(Image.fromarray(np.clip(x * 255, 0, 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(s))).astype(np.float32) / 255
    core = gb(box, H * .045)                             # 片基散射：字边糊
    halo = gb(box, H * .45)                              # 光晕
    rng = np.random.default_rng(seed)
    n = gb(np.clip(rng.normal(.5, .18, box.shape), 0, 1), .7) - .5
    core = core * (1 + n * 1.2); halo = halo * (1 + n * .6)
    if bw:   # 黑白片：灯光在底片上曝成黑点 → 洗出来是灰白色字，光晕是淡灰
        E = core[..., None] * np.array((1., 1., 1.)) * 1.6 + halo[..., None] * np.array((1., 1., 1.)) * .22
    else:    # 彩色负片：红橙灯 → 暗处亮橙、字芯冲成黄白、红橙光晕
        E = core[..., None] * np.array((1.0, .42, .06)) * 3.2 + halo[..., None] * np.array((1.0, .22, 0.02)) * .55      # 额外曝光（线性）
    reg = a[Y0:Y0 + box.shape[0], X0:X0 + box.shape[1]]
    lin = srgb2lin(reg)
    x = -np.log(np.clip(1 - lin * .985, 1e-4, 1))       # 画面"曝光量"（肩部曲线反推）
    out = 1 - np.exp(-(x + E))                           # 加光后再过肩部：暗处亮橙、字芯冲黄白、亮处几乎不变
    a[Y0:Y0 + box.shape[0], X0:X0 + box.shape[1]] = lin2srgb(out / .985)
    return Image.fromarray((np.clip(a, 0, 1) * 255).astype(np.uint8))

if __name__ == '__main__':
    src, out = sys.argv[1], sys.argv[2]
    im = imprint(Image.open(src), "'26 12 1", bw=len(sys.argv) > 3)
    im.resize((2000, int(2000 * im.height / im.width)), Image.LANCZOS).save(out, quality=92)
    print(out)
