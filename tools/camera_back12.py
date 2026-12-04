"""AWWW相机 标签页「当前胶卷」的机仓插画：打开后盖的胶片机机背（左卷仓、片门 + 导轨、输片齿轮、右收片轴）。
loaded = 胶片号 → 卷仓里放这一卷的卷盒（canister_art_v9 正立渲染，只取卷盒本体），片子拉过片门、绕到收片轴；
None = 空仓。3 倍画、缩回。只用于页面（design_cam12.py），不进片边素材。"""
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

import canister_art_v9 as CA9

S = 3
W, H = 420, 176


def P(*v):
    return [int(round(x * S)) for x in v]


def vgrad(w, h, stops):
    """竖直方向渐变（金属圆柱横放 / 导轨）：stops = [(位置 0..1, RGB)]"""
    y = np.linspace(0, 1, h)[:, None]
    out = np.zeros((h, w, 3))
    for (p0, c0), (p1, c1) in zip(stops, stops[1:]):
        m = (y >= p0) & (y <= p1)
        t = np.where(m, (y - p0) / max(p1 - p0, 1e-6), 0)
        out += m[..., None] * (np.array(c0) * (1 - t[..., None]) + np.array(c1) * t[..., None])
    return Image.fromarray(np.clip(out, 0, 255).astype(np.uint8)).convert('RGBA')


def hgrad(w, h, stops):
    return vgrad(h, w, stops).transpose(Image.Transpose.ROTATE_270).transpose(Image.Transpose.FLIP_LEFT_RIGHT)


def paste_round(base, img, box, r):
    m = Image.new('L', img.size, 0)
    ImageDraw.Draw(m).rounded_rectangle((0, 0, img.size[0] - 1, img.size[1] - 1), r, fill=255)
    base.paste(img, box[:2], m)


CYL = [(0, (40, 39, 37)), (.18, (120, 117, 112)), (.32, (190, 186, 178)), (.5, (96, 93, 88)), (.8, (46, 44, 41)), (1, (24, 23, 22))]


def render(loaded=None, count=12):
    img = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    # 机身（后盖打开的内侧）：深色磨砂，边上一圈亮边
    d.rounded_rectangle(P(0, 0, W, H), 14 * S, fill=(26, 25, 23, 255), outline=(70, 66, 60, 255), width=S)
    d.rounded_rectangle(P(6, 6, W - 6, H - 6), 10 * S, outline=(40, 38, 35, 255), width=S)
    # 左卷仓：凹下去的圆角槽，内壁上亮下暗
    ch = (16, 14, 112, H - 14)
    well = vgrad(int((ch[2] - ch[0]) * S), int((ch[3] - ch[1]) * S), [(0, (8, 8, 7)), (.08, (20, 19, 18)), (.9, (14, 13, 12)), (1, (34, 32, 30))])
    paste_round(img, well, P(*ch), 10 * S)
    d.rounded_rectangle(P(*ch), 10 * S, outline=(58, 55, 50, 255), width=S)
    # 回卷叉（卷仓上方）
    cx = (ch[0] + ch[2]) / 2
    d.rectangle(P(cx - 7, ch[1] + 2, cx + 7, ch[1] + 9), fill=(110, 106, 100, 255))
    d.rectangle(P(cx - 1.5, ch[1] + 9, cx + 1.5, ch[1] + 18), fill=(90, 86, 80, 255))
    # 片门区：上下两条亮导轨（内外两道），中间片门开口（3:2）
    gx0, gx1 = 122, 300
    for y0, y1 in ((22, 28), (H - 28, H - 22), (34, 37), (H - 37, H - 34)):
        rail = vgrad(int((gx1 - gx0) * S), int((y1 - y0) * S), [(0, (70, 67, 62)), (.4, (200, 196, 188)), (1, (60, 57, 53))])
        img.paste(rail, P(gx0, y0))
    gate = (gx0 + 22, 44, gx1 - 22, H - 44)
    d.rectangle(P(*gate), fill=(4, 4, 4, 255), outline=(96, 92, 86, 255), width=S)
    # 片门里一点点镜头那边透过来的光
    glow = Image.new('RGBA', img.size, (0, 0, 0, 0))
    ImageDraw.Draw(glow).ellipse(P(gate[0] + 30, gate[1] + 18, gate[2] - 30, gate[3] - 18), fill=(60, 52, 40, 110))
    img.alpha_composite(glow.filter(ImageFilter.GaussianBlur(14 * S)))
    d = ImageDraw.Draw(img)
    d.rectangle(P(*gate), outline=(96, 92, 86, 255), width=S)
    # 输片齿轮（片门右边，竖着的齿）
    sx = gx1 + 12
    sp = hgrad(int(16 * S), int((H - 40) * S), CYL)
    img.paste(sp, P(sx - 8, 20))
    d = ImageDraw.Draw(img)
    for y in list(np.arange(24, 40, 5)) + list(np.arange(H - 40, H - 22, 5)):
        d.rectangle(P(sx - 11, y, sx + 11, y + 2), fill=(150, 146, 138, 255))
    # 右收片轴：竖立的金属轴 + 开槽
    tx0, tx1 = 340, 400
    if loaded:
        film_layers = hgrad(int((tx1 - tx0 + 8) * S), int((H - 52) * S), [(0, (34, 22, 14)), (.3, (92, 60, 34)), (.5, (120, 80, 46)), (.8, (60, 38, 22)), (1, (28, 18, 10))])
        paste_round(img, film_layers, P(tx0 - 4, 26), 8 * S)
    spool = hgrad(int((tx1 - tx0) * S), int((H - 40) * S), CYL)
    paste_round(img, spool, P(tx0, 20), 6 * S)
    d = ImageDraw.Draw(img)
    for k in range(3):
        x = tx0 + 14 + k * 16
        d.rounded_rectangle(P(x, 40, x + 5, H - 40), 2 * S, fill=(16, 15, 14, 255))
    if loaded:
        film_across(img, d, ch, gx0, gx1, sx, tx0, loaded, count)
        can = canister(loaded, ch)
        img.alpha_composite(can)
    # 加一层整体柔光（上亮下暗）
    sh = vgrad(W * S, H * S, [(0, (255, 255, 255)), (1, (0, 0, 0))])
    shade = Image.new('RGBA', img.size, (0, 0, 0, 0))
    a = np.asarray(img)[..., 3].astype(float)
    lum = np.asarray(sh)[..., 0].astype(float) / 255
    over = np.zeros((H * S, W * S, 4), np.uint8)
    over[..., :3] = 255
    over[..., 3] = (a / 255 * (lum - .5).clip(0) * 26).astype(np.uint8)
    img.alpha_composite(Image.fromarray(over))
    return img.resize((W, H), Image.LANCZOS)


def film_across(img, d, ch, gx0, gx1, sx, tx0, n, count):
    """片子：从卷盒口拉出，盖过片门，经过输片齿轮绕上收片轴（琥珀棕片基、上下两排齿孔、帧线）"""
    y0, y1 = 30, H - 30
    x0, x1 = ch[2] - 6, tx0 + 6
    base = vgrad(int((x1 - x0) * S), int((y1 - y0) * S), [(0, (70, 44, 24)), (.5, (128, 84, 46)), (1, (66, 42, 22))])
    base.putalpha(236)
    img.alpha_composite(base, tuple(P(x0, y0)))
    d = ImageDraw.Draw(img)
    for x in np.arange(x0 + 4, x1 - 6, 8.5):
        for yy in (y0 + 3, y1 - 9):
            d.rounded_rectangle(P(x, yy, x + 4.4, yy + 6), int(1.2 * S), fill=(10, 8, 6, 255))
    # 帧线（片门里那一帧 + 两边）
    for fx in (gx0 + 22, gx1 - 22, gx0 - 120 + 22):
        if x0 < fx < x1:
            d.line(P(fx, y0 + 12, fx, y1 - 12), fill=(40, 26, 14, 255), width=int(1.5 * S))
    # 片子上印的字（片边印字）
    from make_roll12 import din, EDGE
    c = max(1, min(36, count))
    d.text(P(gx0 + 26, y1 - 17), f'{EDGE[n]}   {c}   {c}A', font=din(9), fill=(230, 160, 80, 230), anchor='ls')


def canister(n, ch):
    a = CA9.sprite(n)
    im = Image.fromarray(np.clip(a, 0, 255).astype(np.uint8))
    # 正立渲染左边是拉出来的片头：机仓里片子另画（从卷盒后面拉向片门），这里只要卷盒本体（片头和本体分界约在 x 282，所有卷同一套渲染）
    im = im.crop((282, 0, im.width, im.height))
    im = im.crop(im.getchannel('A').point(lambda v: 255 if v > 8 else 0).getbbox())
    h = int((H - 22) * S)
    im = im.resize((int(im.width * h / im.height), h), Image.LANCZOS)
    out = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0))
    # 卷盒本体放进卷仓（片头往右伸出去，压在片子上）
    cx = (ch[0] + ch[2]) / 2 * S
    out.alpha_composite(im, (int(cx - im.width / 2), int(11 * S)))
    return out
