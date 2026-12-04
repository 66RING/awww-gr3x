"""V9 胶片页左侧的桶图：直接用桶的原始渲染图（634x649 RGBA）按屏幕像素一次合成，不再从旧截图放大。

机主 2026-11-27（V8 真机）："胶片桶的框左下角右下角都显示不对，有杂色……背景底边也有一个不一样的色条……
桶的清晰度感觉都有点低……背景的卷分辨率更差，背景的卷也可以是原色，不用做黑白（UI 视觉效果是本固件的核心）。"
做法：
  · 背景：框里一块干净的暖灰渐变（左上亮、右下暗，带一点径向光），52 页同一个底，不再从旧页拟合；
  · 三只桶 = 本卷（主桶）+ 显示顺序里的下一卷、下下卷（近桶、远桶），**都用原色**，远处稍暗、稍淡、稍虚表示远近；
    摆放（大小、倾角、转轴点）沿用旧页的模板（canister_patch.SLOTS / FIXED_T），整体放大 S 倍、在框里居中；
  · 每只桶脚下一块柔和的接触阴影；
  · 先按 SS 倍画、再 Lanczos 缩回，边缘干净；整块不出框（片头也在框里，框外是页面底色）。
桶图来源：V49 新增卷 work/canister_v49/{V49 编号 - 1}.png；第 18 卷 work/canister_v49/17.png（金标 TRI-X）；
改过桶标的老卷 work/canister_new/{编号 - 1}.webp；其余 GR1 named-cartridges/{编号 - 1}.webp（都是本项目自己的渲染）。
输出：render(n) → 页面 FRAME 这块（RGB，含圆角外的页面底色），tools/design_v9.py 贴到 (FRAME[0], FRAME[1])。
用法（预览）：.venv/bin/python -I tools/canister_art_v9.py 输出.png 24 18 1 31
"""
import sys
from functools import lru_cache
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from film_order import V49, ORDER8
import canister_patch as C

PAGE_BG = (16, 15, 14)
FRAME = (24, 74, 380, 418)          # 框（含描边），页面坐标，左上含、右下含
RADIUS = 10
LINE = (58, 54, 49)                 # 框描边
SS = 3                              # 超采样倍数
S = 1.12                            # 桶群相对旧模板的放大
# 旧模板里桶群：上 113、下（脚）387、右 357 → 新框里上下居中、右边离框 14
TX = (FRAME[2] - 14) - S * 357
TY = (FRAME[1] + FRAME[3]) / 2 - S * (113 + 387) / 2 + 6
# 每个桶位：(亮度, 饱和度, 模糊像素)；主桶原样
LOOK = {0: (1.04, 1.0, 0.0), 1: (.70, .90, .35), 2: (.52, .82, .7)}
ART_V49 = LAB / 'work/canister_v49'
ART_NEW = LAB / 'work/canister_new'


HELV = '/System/Library/Fonts/HelveticaNeue.ttc'
LABEL_TEXT = (392, 374, 574, 430)        # 第 1 卷桶图上 POSITIVE 所在（桶图坐标）
SPINE_TEXT = (288, 146, 338, 258)        # 侧条竖字 POS


def sprite31():
    """第 31 卷（理光高反差黑白）：第 1 卷（理光正片）的桶图改色——红桶身 → 黑，橙红齿纹 / 色条 → 浅灰，
    标签纸去黄，POSITIVE → HI-CON，侧条 POS → B&W（V7 起的 R31A 页面是同样的改法，那是改页面，这里改桶图）。"""
    from PIL import ImageDraw, ImageFont
    a = np.asarray(Image.open(C.GR1 / '0.webp').convert('RGBA'), float).copy()
    rgb = a[..., :3]
    r, g, b = rgb[..., 0], rgb[..., 1], rgb[..., 2]
    L = rgb @ np.array([.299, .587, .114])
    red = np.clip((r - np.maximum(g, b) - 4) / 14, 0, 1)                    # 红色程度（只在桶身，片头不动）
    red[:, :300] = 0
    light = np.clip((L - 95) / 50, 0, 1)                                       # 亮的红（齿纹、色条）→ 浅灰
    gray = (1 - light) * (L * .42 + 6) + light * np.minimum(255, L * 1.18 + 20)
    rgb = rgb * (1 - red[..., None]) + gray[..., None] * red[..., None]
    x0, y0, x1, y1 = LABEL_TEXT
    # 抹掉 POSITIVE：每一列用字框上下两行的纸色线性插值（保留纸面左亮右暗的明暗）
    top, bot = rgb[y0 - 3:y0, x0:x1].mean(0), rgb[y1:y1 + 3, x0:x1].mean(0)
    f = np.linspace(0, 1, y1 - y0)[:, None, None]
    rgb[y0:y1, x0:x1] = top * (1 - f) + bot * f
    lab = (rgb[300:470, 376:604] @ np.array([.299, .587, .114]))
    m = lab > 185
    rgb[300:470, 376:604][m] = (rgb[300:470, 376:604][m] @ np.array([.299, .587, .114]))[..., None].repeat(3, 1) + 4
    sx0, sy0, sx1, sy1 = SPINE_TEXT
    sp = rgb[sy0:sy1, sx0:sx1]
    dark = np.median(sp[(sp @ np.array([.299, .587, .114])) < 90], axis=0)
    rgb[sy0:sy1, sx0:sx1] = dark
    img = Image.fromarray(np.clip(rgb, 0, 255).round().astype(np.uint8))
    # HI-CON：黑字，按 POSITIVE 的字高，跟标签纸一样略微倾斜
    t = Image.new('L', (400, 120), 0)
    ImageDraw.Draw(t).text((10, 10), 'HI-CON', font=ImageFont.truetype(HELV, 46, index=1), fill=255)
    t = t.crop(t.getbbox()).rotate(2.2, resample=Image.Resampling.BICUBIC, expand=True)
    tw, th = t.size
    ink = Image.new('RGB', t.size, (24, 24, 24))
    img.paste(ink, ((x0 + x1 - tw) // 2, (y0 + y1 - th) // 2 + 1), t)
    # B&W：白字竖排（和 POS 一样从上往下读）
    t = Image.new('L', (300, 80), 0)
    ImageDraw.Draw(t).text((5, 5), 'B&W', font=ImageFont.truetype(HELV, 40, index=1), fill=255)
    t = t.crop(t.getbbox()).rotate(-90, expand=True)
    tw, th = t.size
    img.paste(Image.new('RGB', t.size, (236, 236, 232)), ((sx0 + sx1 - tw) // 2, sy0 + 6), t)
    out = np.asarray(img, float)
    return np.concatenate([out, a[..., 3:]], 2)


@lru_cache
def sprite(n):
    if n == 31:
        return sprite31()
    if n in V49:
        p = ART_V49 / f'{V49[n] - 1}.png'
    elif n == 18:
        p = ART_V49 / '17.png'
    elif (ART_NEW / f'{n - 1}.webp').exists():
        p = ART_NEW / f'{n - 1}.webp'
    else:
        p = C.GR1 / f'{n - 1}.webp'
    return np.asarray(Image.open(p).convert('RGBA'), float)


def neighbours(n):
    i = ORDER8.index(n)
    return ORDER8[(i + 1) % len(ORDER8)], ORDER8[(i + 2) % len(ORDER8)]


def look(a, slot):
    light, sat, _ = LOOK[slot]
    rgb = a[..., :3]
    y = (rgb @ np.array([.2126, .7152, .0722]))[..., None]
    rgb = np.clip((y + (rgb - y) * sat) * light, 0, 255)
    al = a[..., 3:] / 255
    return np.concatenate([rgb * al, al], 2)          # 预乘


def place(pm, slot):
    """预乘 RGBA 桶图 → 框区画布（SS 倍）。返回 (画布, 转轴点在画布上的位置)"""
    h, tilt, _, _ = C.SLOTS[slot]
    s = h * C.CQW / 650 * S * SS
    T0 = C.FIXED_T[slot]
    T = ((S * T0[0] + TX - FRAME[0]) * SS, (S * T0[1] + TY - FRAME[1]) * SS)
    th = np.radians(tilt)
    c, si = np.cos(th), np.sin(th)
    piv = np.array([.5 * pm.shape[1], .94 * pm.shape[0]])
    W, H = (FRAME[2] - FRAME[0] + 1) * SS, (FRAME[3] - FRAME[1] + 1) * SS
    # 画布像素中心 q → 桶图 p = piv + R(-tilt)(q - T)/s
    a, b, d, e = c / s, si / s, -si / s, c / s
    qx0, qy0 = .5 - T[0], .5 - T[1]
    cx = piv[0] + (c * qx0 + si * qy0) / s
    cy = piv[1] + (-si * qx0 + c * qy0) / s
    out = [np.asarray(Image.fromarray(pm[..., k].astype(np.float32)).transform(
        (W, H), Image.Transform.AFFINE, (a, b, cx, d, e, cy), resample=Image.Resampling.BICUBIC), float) for k in range(4)]
    o = np.stack(out, 2)
    blur = LOOK[slot][2] * SS
    if blur:
        o = gblur(o, blur)
    return o, T, s * pm.shape[1]


def gblur(a, sigma):
    """可分离高斯模糊（numpy，边缘补 0；预乘图补 0 = 透明）"""
    r = int(3 * sigma + 1)
    k = np.exp(-np.arange(-r, r + 1) ** 2 / (2 * sigma * sigma))
    k /= k.sum()
    for ax in (0, 1):
        pad = [(0, 0)] * a.ndim
        pad[ax] = (r, r)
        p = np.pad(a, pad)
        n = a.shape[ax]
        a = sum(k[i] * np.take(p, np.arange(i, i + n), axis=ax) for i in range(2 * r + 1))
    return a


def rr_mask(h, w, box, r):
    x0, y0, x1, y1 = box
    yy, xx = np.mgrid[0:h, 0:w] + .5
    cx = np.clip(xx, x0 + r, x1 - r)
    cy = np.clip(yy, y0 + r, y1 - r)
    d = np.sqrt((xx - cx) ** 2 + (yy - cy) ** 2)
    return np.clip(r - d + .5, 0, 1) * ((xx >= x0) & (xx <= x1) & (yy >= y0) & (yy <= y1))


@lru_cache
def background():
    W, H = (FRAME[2] - FRAME[0] + 1) * SS, (FRAME[3] - FRAME[1] + 1) * SS
    yy, xx = (np.mgrid[0:H, 0:W] + .5) / SS
    u, v = xx / (W / SS), yy / (H / SS)
    lin = 1 - .55 * (.55 * u + .45 * v)                                  # 左上亮、右下暗
    rad = np.exp(-(((u - .28) / .55) ** 2 + ((v - .22) / .5) ** 2))     # 左上一团柔光
    k = np.clip(.62 * lin + .38 * rad, 0, 1)[..., None]
    lo, hi = np.array([30, 28, 26], float), np.array([92, 86, 78], float)
    bg = lo + (hi - lo) * k
    # 地面：下 30% 略暗一点，过渡很柔
    floor = np.clip((v - .66) / .25, 0, 1)[..., None]
    return bg * (1 - .18 * floor)


def shadow(T, width):
    """转轴点（桶脚中心）下的一块椭圆接触阴影（SS 倍画布上的不透明度）"""
    W, H = (FRAME[2] - FRAME[0] + 1) * SS, (FRAME[3] - FRAME[1] + 1) * SS
    yy, xx = np.mgrid[0:H, 0:W] + .5
    rx, ry = width * .46, width * .10
    d = ((xx - T[0]) / rx) ** 2 + ((yy - T[1] - ry * .2) / ry) ** 2
    return .55 * np.exp(-d * 1.6)


def render(n):
    near, far = neighbours(n)
    bg = background().copy()
    for slot, film in ((2, far), (1, near), (0, n)):
        pm = look(sprite(film), slot)
        o, T, wpx = place(pm, slot)
        sh = shadow(T, wpx * .55)[..., None] * (1 - .35 * slot)
        bg = bg * (1 - sh)
        a = np.clip(o[..., 3:], 0, 1)
        bg = o[..., :3] + bg * (1 - a)
    H, W = bg.shape[:2]
    small = np.stack([np.asarray(Image.fromarray(bg[..., k].astype(np.float32)).resize(
        (W // SS, H // SS), Image.Resampling.LANCZOS), float) for k in range(3)], 2)
    h, w = small.shape[:2]
    outer = rr_mask(h, w, (0, 0, w, h), RADIUS)[..., None]
    inner = rr_mask(h, w, (1, 1, w - 1, h - 1), RADIUS - 1)[..., None]
    out = small * inner + np.array(LINE, float) * (outer - inner) + np.array(PAGE_BG, float) * (1 - outer)
    return Image.fromarray(np.clip(out, 0, 255).round().astype(np.uint8))


if __name__ == '__main__':
    dst = Path(sys.argv[1])
    films = [int(x) for x in sys.argv[2:]] or [24, 18, 1, 31]
    tiles = [render(n) for n in films]
    w, h = tiles[0].size
    sheet = Image.new('RGB', (len(tiles) * (w + 8) + 8, h + 16), PAGE_BG)
    for i, t in enumerate(tiles):
        sheet.paste(t, (8 + i * (w + 8), 8))
    sheet.save(dst)
