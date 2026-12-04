"""V8 胶片页左侧的桶图：在原来调好的胶片页（work/pages720/tuned/RnnA.png，新卷是 work/pages720/v8_src/RnnA.png）上
把桶群放大、背景压平，重新画框。机主 2026-11-27：桶图右下角发黑，桶稍微放大一些。

做法：
  1. 背景模型：旧框里的背景是一块平滑渐变（左上亮、右下暗）。用 4 次二元多项式稳健拟合（反复去掉偏离大的像素：
     桶、片头、影子），得到"没有桶时的背景"M；框外是页面底色。
  2. 前景权重 F：像素和 M 差得越多越接近 1（桶身、片头），差一点的（影子）是 0..1 之间；旧框描边那一圈不算前景，
     只有片头压在描边上的地方按邻近取值。
  3. 新背景 T：M 的亮度压缩（暗处抬起：L' = Lmax·(K + (1-K)·L/Lmax)），右下角不再发黑，渐变方向不变。
     影子按原来的明暗比例乘在新背景上（背景处比例 = 1）。
  4. 放大：新坐标 = S·旧坐标 + (TX, TY)；桶群在新框里上下居中、右边离框 12。片头照旧伸出框外，左端被屏幕边裁掉一点。
  5. 新框 FRAME（左右贴齐页边距 24，上下离分隔线 14），圆角 10，描边颜色取旧框上沿。框外 = 新页面底色 + 片头。
输出：render(n) → 页面 y 61..432、x 0..384 这块（RGB），tools/design_v8.py 贴到 (0, 61)。
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

TUNED = LAB / 'work/pages720/tuned'
V8_SRC = LAB / 'work/pages720/v8_src'           # 新卷（36 起）的底图，tools/make_v49_films.py 生成
OLD_BG = np.array([16, 16, 15], float)          # 旧页面底色
NEW_BG = np.array([16, 15, 14], float)          # 新页面底色（design_v8.BG）
OLD_FRAME = (36, 76, 372, 397)                  # 旧框（含描边）
FRAME = (24, 74, 380, 418)                      # 新框（含描边）
RADIUS = 10
S, K = 1.12, 0.5
# 桶群在旧页里：上 113、下（影子）387、右 357 → 新：上下在框里居中、右边离框 12
TX = (FRAME[2] - 12) - S * 357
TY = (FRAME[1] + FRAME[3]) / 2 - S * (113 + 387) / 2
OUT = (0, 61, 384, 432)                         # 输出范围（页面坐标；y=60 是顶栏分隔线，不盖）


def rr_mask(h, w, box, r):
    x0, y0, x1, y1 = box
    yy, xx = np.mgrid[0:h, 0:w]
    cx = np.clip(xx, x0 + r, x1 - r)
    cy = np.clip(yy, y0 + r, y1 - r)
    return ((xx - cx) ** 2 + (yy - cy) ** 2 <= r * r) & (xx >= x0) & (xx <= x1) & (yy >= y0) & (yy <= y1)


def shrink(box, d):
    return (box[0] + d, box[1] + d, box[2] - d, box[3] - d)


def bg_model(a, inner, deg=4):
    h, w = a.shape[:2]
    yy, xx = np.mgrid[0:h, 0:w]
    X, Y = (xx - 200) / 200., (yy - 240) / 200.
    B = np.stack([X ** i * Y ** j for i in range(deg + 1) for j in range(deg + 1 - i)], -1)
    Bf, af = B.reshape(-1, B.shape[-1]), a.reshape(-1, 3)
    sel = inner.copy()
    for it in range(6):
        idx = np.flatnonzero(sel.ravel())[::3]
        coef = np.linalg.lstsq(Bf[idx], af[idx], rcond=None)[0]
        M = B @ coef
        sel = inner & (np.abs(a - M).max(-1) < (14 if it < 2 else 7))
    return M


def source(n):
    p = V8_SRC / f'R{n:02d}A.png'
    return p if p.exists() else TUNED / f'R{n:02d}A.png'


def model_page(n):
    """拟合背景用哪一页。新卷（36 起）的底图是在 R18A / R04A 原页上换桶（tools/make_v49_films.py），背景和那一页
    逐像素相同（框外差 0），直接用那一页拟合：新卷的浅灰桶标和背景太接近，自己拟合会把桶身当背景，
    拟出一圈圈波纹（V8 第一版 43 / 45 / 50 / 51 背景里的暗弧）。"""
    from make_v49_films import V49, base_of
    return TUNED / f'R{base_of(n):02d}A.png' if n in V49 else source(n)


def load(path):
    a = np.asarray(Image.open(path).convert('RGB'), float).copy()
    ring = np.concatenate([a[82:110, 336], a[82:110, 368]])            # 抹掉旧星标（框内右上角）
    a[84:108, 340:364] = np.median(ring, axis=0)
    return a


def render(n):
    a = load(source(n))
    h, w = a.shape[:2]
    frame = rr_mask(h, w, OLD_FRAME, RADIUS)
    inner = rr_mask(h, w, shrink(OLD_FRAME, 3), RADIUS - 3)
    ringm = (frame & ~inner) | (rr_mask(h, w, shrink(OLD_FRAME, -2), RADIUS + 2) & ~frame)
    window = np.zeros((h, w), bool)
    window[62:405, :383] = True                                        # 只看桶区，不碰旧页的文字和左下角页码
    Mp = bg_model(load(model_page(n)), inner)
    M = np.where(frame[..., None], Mp, OLD_BG)
    F = np.clip((np.abs(a - M).max(-1) - 5) / 10, 0, 1) * window
    F[ringm] = 0
    near = np.asarray(Image.fromarray((F * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(7)), float) / 255
    F = np.where(ringm, near, F)
    lum = Mp @ np.array([.299, .587, .114])
    lmax = np.percentile(lum[inner], 97)
    T = Mp * (lmax * (K + (1 - K) * np.clip(lum / lmax, 0, 1.2)) / np.maximum(lum, 1))[..., None]
    ratio = np.where(inner[..., None], np.clip(a / np.maximum(M, 1), 0, 1.5), 1.0)
    shade = T * ratio

    inv = (1 / S, 0, -TX / S, 0, 1 / S, -TY / S)                      # 新坐标 → 旧坐标

    def warp(img):
        return np.stack([np.asarray(Image.fromarray(img[..., c].astype(np.float32))
                                    .transform((w, h), Image.AFFINE, inv, resample=Image.BICUBIC))
                         for c in range(img.shape[2])], -1)
    W = warp(np.dstack([a, shade, F]))
    aw, sw, Fw = W[..., :3], W[..., 3:6], np.clip(W[..., 6:7], 0, 1)
    nframe = rr_mask(h, w, FRAME, RADIUS)
    out = np.where(nframe[..., None], Fw * aw + (1 - Fw) * sw, Fw * aw + (1 - Fw) * NEW_BG)
    line = np.median(a[OLD_FRAME[1], 120:300], axis=0)
    edge = nframe & ~rr_mask(h, w, shrink(FRAME, 1), RADIUS - 1)
    out[edge] = line * (1 - Fw[edge]) + out[edge] * Fw[edge]
    img = Image.fromarray(np.clip(out, 0, 255).round().astype(np.uint8))
    img = img.filter(ImageFilter.UnsharpMask(1.2, 40, 2))              # 放大 1.12 倍后补一点锐度
    return img.crop(OUT)


if __name__ == '__main__':
    # 预览：.venv/bin/python -I tools/canister_art_v8.py 输出.png 24 18 1 31
    dst = Path(sys.argv[1])
    films = [int(x) for x in sys.argv[2:]] or [24, 18, 1, 31]
    tiles = [render(n) for n in films]
    sheet = Image.new('RGB', (len(tiles) * 392, 372), tuple(int(v) for v in NEW_BG))
    for i, t in enumerate(tiles):
        sheet.paste(t, (i * 392, 0))
    sheet.save(dst)
