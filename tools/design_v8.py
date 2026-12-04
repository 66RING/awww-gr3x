"""V8 重新排版：卡上 59 张整页 + 固件里的叠加图，一个脚本全部生成（2026-11-27）。

机主的要求：字太小、页码位置不和谐、按设计思路重排，看着舒服，每个信息都醒目。
版式：
  · 720x480，左右边距 24；顶栏 0..60（标签 + 右侧页码），底栏 432..480（按键提示，两端对齐）；
  · 字号按 √φ ≈ 1.27 递进：17 / 22 / 28 / 36，隔一级正好是黄金比例（22 → 36）；
  · 胶片页：左边胶片图（原图 1:1，不放大不糊），右边文字栏 404..696；文字块在胶片框高度里居中；
    页码在顶栏右侧；星标固定在文字栏右上角；"已装卷 / 未装卷"标签贴在胶片框右上角；
  · 质感页：左边四个选项和右边样片上下对齐（都是 76..318），样片下面是图注和说明；漏光去掉，只剩四项；
  · 关于页：左边三个条目，右边信息框；免责协议按 V8 方案改写。
素材：胶片图和质感样片从 work/pages720/tuned 里原样裁出来（不重画），文字来自 tools/film_text.py。
输出：work/pages720/v8/*.png（整页），src/awww8_overlay.bin / .inc（叠加图），work/v8/版式预览.png。
用法：.venv/bin/python -I tools/design_v8.py
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageOps

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from retext import FONT, FACES
from film_order import ORDER8 as ORDER, FILMS8 as FILMS       # V8：52 卷（含 V49 新增）
import canister_art_v8
from film_text import TEXT

W, H = 720, 480
OLD = LAB / 'work/pages720/tuned'
OUT = LAB / 'work/pages720/v8'
PREV = LAB / 'work/v8'

BG = (16, 15, 14)
INK = (248, 244, 236)
TEXT2 = (226, 220, 210)
SUB = (164, 156, 145)
DIM = (110, 103, 95)
GOLD = (240, 198, 128)
LINE = (46, 43, 39)
PANEL = (27, 25, 22)
PANEL_LINE = (54, 50, 45)
SEL_FILL = (54, 43, 28)
GREEN = (44, 156, 90)
GREY_TAG = (60, 57, 53)

M = 24
HEAD, FOOT = 60, 432
COL0, COL1 = 404, 696                   # 胶片页文字栏
FRAME_IN = tuple(v + d for v, d in zip(canister_art_v8.FRAME, (1, 1, -1, -1)))   # 胶片框内沿（框 x 24..380、y 74..418）
BADGE = (FRAME_IN[2] - 84, FRAME_IN[1], FRAME_IN[2], FRAME_IN[1] + 30)          # 装卷标签：贴框内右上角
V49_TEX = LAB.parent / 'GR1-LUT-Firmware-Study/visuals/v12-texture-artwork/monochrome-samples'   # V49 质感页的四张固定样片
SAMPLE = (364, 242)                     # 质感页样片尺寸（页面 x 332..696、y 76..318）
STAR = (670, 78, 696, 104)              # 星标：文字栏右上角
DIG_W, DIG_Y0, DIG_Y1 = 13, 16, 46      # 页码数字格
DIG_X = [619, 632, 671, 684]            # 两位当前 + 两位总数；斜杠在中间
LOGO_BOX = (372, 429, 643, 701)         # 原页里圆形标志（y0, y1, x0, x1）
TITLE_FONT = '/System/Library/Fonts/HelveticaNeue.ttc'

TABS = ['收藏', '胶片', '质感', '关于']
TEX_ITEMS = [
    # 样片用 GR1 V49 质感页的四张固定样片（机主 2026-11-27），各档效果在这里按档位画出来示意
    ('胶片颗粒', ['关', '弱', '中', '强'], 'grain', '巷口骑车人', '看灰墙和卷帘阴影里的颗粒，换档对比强弱。'),
    ('HDF 柔光', ['关', '弱', '中', '强'], 'hdf', '深夜小店', '看灯箱、裸灯和窗边高光向外晕开的光。'),
    ('时间戳', ['关', '日期', '日期时间'], 'stamp', '暮色街角', '时间戳印在成片右下角，可选日期或日期加时分。'),
    ('画幅', ['3:2', '4:3', '1:1', '2.35:1', '16:9', '4:5', '6:7', '65:24'], 'aspect', '高架桥下',
     '看行人和桥柱在不同画幅里的位置。'),
]
ABOUT = ['本机信息', '免责协议', '开发目的']
NOPUNCT = set('，。、；：！？）》」”')
NOEND = set('（《「“')


def font(size, face='Semibold'):
    return ImageFont.truetype(FONT, size, index=FACES[face])


def latin(size):
    return ImageFont.truetype(TITLE_FONT, size, index=1)


def is_cjk(s):
    return any('　' <= c <= '鿿' or '＀' <= c <= '￯' for c in s)


def new_page():
    im = Image.new('RGB', (W, H), BG)
    return im, ImageDraw.Draw(im)


def tokens(s):
    """断行单位：连续的拉丁字母 / 数字 / 符号算一个词，汉字一个一个算。"""
    out, cur = [], ''
    for c in s:
        if ord(c) < 0x2000 and c != ' ':
            cur += c
            continue
        if cur:
            out.append(cur)
            cur = ''
        out.append(c)
    if cur:
        out.append(cur)
    return out


def wrap_greedy(s, f, width):
    lines, cur = [], ''
    for t in tokens(s):
        if cur and f.getlength(cur + t) > width:
            if t in NOPUNCT:                    # 行首不放标点：把上一行最后一个字带下来
                t = cur[-1] + t
                cur = cur[:-1]
            while cur and cur[-1] in NOEND:     # 行尾不放开括号、开引号
                t = cur[-1] + t
                cur = cur[:-1]
            lines.append(cur.rstrip())
            cur = t.lstrip()
        else:
            cur += t
    if cur:
        lines.append(cur)
    return lines


def wrap(s, f, width):
    """先按最大宽度断行，再在行数不变的前提下收窄，让各行长度均匀（避免最后一行只剩一两个字）。"""
    best = wrap_greedy(s, f, width)
    n = len(best)
    if n > 1:
        w = width
        while w > width * .6:
            t = wrap_greedy(s, f, w - 2)
            if len(t) != n:
                break
            w -= 2
            best = t
    return best


def header(d, active, counter=None):
    x = M
    for k, name in enumerate(TABS):
        f = font(28, 'Semibold')
        w = f.getlength(name)
        d.text((x, 41), name, font=f, fill=INK if k == active else DIM, anchor='ls')
        if k == active:
            d.rectangle((x, 54, x + w - 1, 56), fill=GOLD)
        x += w + 30
    d.line((0, HEAD, W, HEAD), fill=LINE)
    if counter is not None:
        draw_counter(d, *counter)


def draw_counter(d, k, m, slots=True):
    """页码 "kk / mm"：数字放在固定的格子里（叠加图按格子换数字）。"""
    f = font(22, 'Medium')
    if slots:
        for x, v, c in zip(DIG_X, (k // 10, k % 10, m // 10, m % 10), (INK, INK, SUB, SUB)):
            digit(d, x, v, c)
    d.text((658, 39), '/', font=f, fill=SUB, anchor='ms')


def digit(d, x, v, color):
    f = font(22, 'Medium')
    d.text((x + DIG_W / 2, 39), str(v), font=f, fill=color, anchor='ms')


def footer(d, items):
    d.line((0, FOOT, W, FOOT), fill=LINE)
    fk, fl = font(18, 'Semibold'), font(18, 'Medium')
    widths = [fk.getlength(k) + 8 + fl.getlength(l) for k, l in items]
    gap = (W - 2 * M - sum(widths)) / max(1, len(items) - 1)
    x = M
    for (k, l), w in zip(items, widths):
        d.text((x, 463), k, font=fk, fill=GOLD, anchor='ls')
        d.text((x + fk.getlength(k) + 8, 463), l, font=fl, fill=TEXT2, anchor='ls')
        x += w + gap


def logo(size=52):
    a = np.asarray(Image.open(OLD / 'R05A.png').convert('RGB')).astype(float)
    y0, y1, x0, x1 = LOGO_BOX
    reg = a[y0:y1, x0:x1]
    bg = np.array([16, 16, 15.])
    alpha = np.clip(np.abs(reg - bg).max(2) / 40, 0, 1)
    rgba = np.dstack([reg, alpha * 255]).astype(np.uint8)
    return Image.fromarray(rgba).resize((size, size), Image.LANCZOS)


def put_logo(im, x, y, size=52):
    lg = logo(size)
    im.paste(lg, (x, y), lg)


def art(n):
    """胶片页左侧桶图（框、背景、放大的桶群都在里面），见 tools/canister_art_v8.py。"""
    return canister_art_v8.render(n)


FILM_FOOT = [('←→', '换卷'), ('↑', '收藏'), ('OK', '装卷'), ('ADJ', '切页'), ('DISP', '返回')]


def title_lines(title, width):
    if is_cjk(title):
        return [title], font(34, 'Semibold'), 40
    for size in range(36, 29, -1):
        f = latin(size)
        if f.getlength(title) <= width:
            return [title], f, size + 4
    f = latin(34)
    words = title.split(' ')
    for k in range(len(words) - 1, 0, -1):
        a, b = ' '.join(words[:k]), ' '.join(words[k:])
        if f.getlength(a) <= width and f.getlength(b) <= width:
            return [a, b], f, 38
    raise ValueError(title)


def film_page(n, pos):
    im, d = new_page()
    header(d, 1, (pos + 1, FILMS))
    im.paste(art(n), canister_art_v8.OUT[:2])
    brand, title, kind, desc, subj = TEXT[n]
    width = COL1 - COL0
    tl, tf, th = title_lines(title, width)
    fd, fs = font(22, 'Semibold'), font(18, 'Medium')
    dl = wrap(desc, fd, width)
    sl = wrap(subj, fs, width - 46)
    h = 24 + 12 + th * len(tl) + 4 + 24 + 20 + 1 + 22 + 32 * len(dl) + 12 + 28 * len(sl)
    y = (FRAME_IN[1] + FRAME_IN[3]) / 2 - h / 2 - 4
    d.rectangle((COL0, y + 9, COL0 + 11, y + 10), fill=GOLD)
    d.text((COL0 + 18, y + 18), brand, font=font(18, 'Semibold'), fill=GOLD, anchor='ls')
    y += 24 + 12
    for line in tl:
        d.text((COL0 - 1, y + th - 8), line, font=tf, fill=INK, anchor='ls')
        y += th
    y += 4
    d.text((COL0, y + 18), kind, font=font(17, 'Regular'), fill=SUB, anchor='ls')
    y += 24 + 20
    d.line((COL0, y, COL1, y), fill=PANEL_LINE)
    y += 1 + 22
    for line in dl:
        d.text((COL0, y + 17), line, font=fd, fill=INK, anchor='ls')
        y += 32
    y += 12
    d.text((COL0, y + 16), '适合', font=font(18, 'Semibold'), fill=GOLD, anchor='ls')
    for line in sl:
        d.text((COL0 + 46, y + 16), line, font=fs, fill=TEXT2, anchor='ls')
        y += 28
    assert y < 404, (n, y)
    put_logo(im, COL1 - 44, FOOT - 54, 44)
    footer(d, FILM_FOOT)
    return im


def tri(d, x, y, left, color, s=6):
    if left:
        d.polygon([(x, y), (x + s, y - s), (x + s, y + s)], fill=color)
    else:
        d.polygon([(x + s, y), (x, y - s), (x, y + s)], fill=color)


def row(d, box, text, selected, value=None, size=22):
    x0, y0, x1, y1 = box
    if selected:
        d.rounded_rectangle(box, 8, fill=SEL_FILL, outline=GOLD, width=2)
    else:
        d.rounded_rectangle(box, 8, fill=PANEL, outline=PANEL_LINE, width=1)
    cy = (y0 + y1) / 2
    d.text((x0 + 18, cy + 8), text, font=font(size, 'Semibold'), fill=GOLD if selected else TEXT2, anchor='ls')
    if value is not None:
        f = font(20, 'Semibold')
        w = f.getlength(value)
        xr = x1 - 18
        tri(d, xr - 6, cy, False, GOLD)
        d.text((xr - 14, cy + 7), value, font=f, fill=GOLD, anchor='rs')
        tri(d, xr - 14 - w - 16, cy, True, GOLD)


ASPECTS = [3 / 2, 4 / 3, 1, 2.35, 16 / 9, 4 / 5, 6 / 7, 65 / 24]
STAMP = ("'26 11 27", "'26 11 27 18:30")
STAMP_FONT = '/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf'


def blur(a, r):
    """浮点高斯模糊（可分离，边缘按镜像延拓）"""
    k = np.arange(-int(3 * r + 1), int(3 * r + 1) + 1)
    g = np.exp(-k ** 2 / (2 * r * r))
    g /= g.sum()
    p = len(k) // 2
    a = np.pad(a, p, mode='reflect')
    a = np.apply_along_axis(lambda v: np.convolve(v, g, 'valid'), 0, a)
    return np.apply_along_axis(lambda v: np.convolve(v, g, 'valid'), 1, a)


def tex_sample(key, level):
    """V49 的黑白样片 → 364x242，再按档位画出效果（只作示意，不是相机算法）。"""
    with Image.open(V49_TEX / f'{key}.png') as im:
        y = np.asarray(ImageOps.fit(im.convert('L'), SAMPLE, Image.LANCZOS), float) / 255
    rgb = None
    if key == 'grain' and level:
        n = np.random.default_rng(49).standard_normal(y.shape)
        n = blur(n, .6)
        n /= n.std()
        y = y + (0, .035, .06, .09)[level] * n * (.25 + 3 * y * (1 - y))
    elif key == 'hdf' and level:
        k = level
        hl = np.clip((y - .58) / .42, 0, 1) ** 1.5
        bloom = blur(hl, (0, 5, 8, 12)[k])
        y = 1 - (1 - y) * (1 - (0, .5, .75, 1.0)[k] * bloom)
        y = y * (1 - (0, .12, .2, .3)[k]) + blur(y, 1.4) * (0, .12, .2, .3)[k]
        y = .03 * (0, .4, .7, 1)[k] + y * (1 - .03 * (0, .4, .7, 1)[k])
    rgb = np.repeat(np.clip(y * 255, 0, 255)[..., None], 3, 2)
    if key == 'stamp' and level:
        im = Image.fromarray(rgb.round().astype(np.uint8))
        glow = Image.new('L', SAMPLE, 0)
        dg = ImageDraw.Draw(glow)
        f = ImageFont.truetype(STAMP_FONT, 17)
        pos = (SAMPLE[0] - 14, SAMPLE[1] - 12)
        dg.text(pos, STAMP[level - 1], font=f, fill=255, anchor='rs')
        g = np.asarray(glow.filter(ImageFilter.GaussianBlur(2.2)), float)[..., None] / 255
        core = np.asarray(glow, float)[..., None] / 255
        col = np.array([255, 128, 36], float)
        rgb = rgb * (1 - .35 * g) + col * .35 * g
        rgb = rgb * (1 - core) + col * core
    if key == 'aspect':
        r = ASPECTS[level]
        w, h = SAMPLE
        cw, ch = (w, round(w / r)) if r >= w / h else (round(h * r), h)
        x0, y0 = (w - cw) // 2, (h - ch) // 2
        mask = np.zeros((h, w, 1))
        mask[y0:y0 + ch, x0:x0 + cw] = 1
        rgb = rgb * mask + np.array([8, 8, 8]) * (1 - mask)
    return Image.fromarray(np.clip(rgb, 0, 255).round().astype(np.uint8))


def tex_page(item, level):
    im, d = new_page()
    header(d, 2)
    for k, (name, levels, *_) in enumerate(TEX_ITEMS):
        y = 76 + k * 62
        row(d, (M, y, 304, y + 56), name, k == item, levels[level] if k == item else None)
    name, levels, key, place, desc = TEX_ITEMS[item]
    im.paste(tex_sample(key, level), (332, 76))
    d.rectangle((331, 75, 696, 318), outline=PANEL_LINE)
    d.text((332, 344), f'{place} · 效果示意', font=font(17, 'Regular'), fill=SUB, anchor='ls')
    for k, line in enumerate(wrap(desc, font(22, 'Medium'), W - 2 * M)):
        d.text((M, 390 + k * 30), line, font=font(22, 'Medium'), fill=TEXT2, anchor='ls')
    footer(d, [('↑↓', '选项目'), ('←→', '换档'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


PANEL_BOX = (228, 76, 696, 416)
PX0, PX1 = 252, 672


def colored_lines(d, x, y, segs, f, width, lh):
    """一段文字按宽度断行，按 segs 里的颜色片段上色；返回下一行的 y。"""
    text = ''.join(t for t, _ in segs)
    spans, k = [], 0
    for t, c in segs:
        spans.append((k, k + len(t), c))
        k += len(t)
    start = 0
    for line in wrap(text, f, width):
        i = text.find(line, start)
        start = i + len(line)
        xx = x
        for j, ch in enumerate(line):
            c = next(cc for a0, b0, cc in spans if a0 <= i + j < b0)
            d.text((xx, y), ch, font=f, fill=c, anchor='ls')
            xx += f.getlength(ch)
        y += lh
    return y


def paragraphs(d, y, paras, size=19, lh=29, gap=10, color=TEXT2):
    f = font(size, 'Regular')
    for p in paras:
        segs = p if isinstance(p, list) else [(p, color)]
        y = colored_lines(d, PX0, y + size, segs, f, PX1 - PX0, lh) - size + gap
    return y


def about_page(k):
    im, d = new_page()
    header(d, 3)
    for j, name in enumerate(ABOUT):
        y = 76 + j * 64
        row(d, (M, y, 208, y + 56), name, j == k)
    d.rounded_rectangle(PANEL_BOX, 10, fill=PANEL, outline=PANEL_LINE)
    tf = font(28, 'Semibold')
    if k == 0:
        d.text((PX0, 122), '爱物为玩相机', font=tf, fill=INK, anchor='ls')
        d.text((PX0 + tf.getlength('爱物为玩相机') + 12, 122), 'AWWW V1.0', font=font(18, 'Semibold'), fill=GOLD, anchor='ls')
        rows = [('固件版本', 'V1.0'), ('适用机型', '理光 GR IIIx'), ('基础固件', '理光原厂 1.60'),
                ('机型发售', '2021 年'), ('开发者', '爱物为玩')]
        for j, (a, b) in enumerate(rows):
            y = 168 + j * 36
            d.text((PX0, y), a, font=font(20, 'Regular'), fill=SUB, anchor='ls')
            d.text((PX0 + 104, y), b, font=font(20, 'Medium'), fill=INK, anchor='ls')
    elif k == 1:
        d.text((PX0, 122), '非官方第三方固件', font=tf, fill=INK, anchor='ls')
        paragraphs(d, 140, [
            '本固件由爱物为玩个人开发，免费提供，与理光（RICOH）公司无关，未经理光授权或认可。',
            '“RICOH”“GR”是理光公司的商标，这里只用来说明适用机型。',
            '刷入本固件可能使相机无法启动、功能异常或数据丢失，也可能影响官方保修。刷机前请备份，并自行承担全部风险。',
            [('本固件禁止商用和倒卖。', GOLD)],
        ], size=19, lh=28, gap=8)
    else:
        d.text((PX0, 122), '爱物为玩相机', font=tf, fill=INK, anchor='ls')
        paragraphs(d, 140, [
            '爱物为玩开发的这个相机内程序，是想让这台 2021 年发售的 GR IIIx 可以继续发光发热。',
            '我把选胶片和调质感放在了取景时伸手就能找到的位置，让你在按快门前就能决定想要的风格。它还是那台熟悉的 GR，只是多了一点可玩的空间。',
            [('我只是想让你们手里的 GR 更完美一些，因为 — ', TEXT2), ('爱物为玩。', GOLD)],
        ], size=18, lh=27, gap=6)
        f = font(16, 'Regular')
        note = [('本固件', SUB), ('免费开源', GOLD), ('。如果觉得好用，欢迎在 B 站搜索「爱物为玩」关注一下。谢谢啦！', SUB)]
        colored_lines(d, PX0, 372, note, f, PX1 - PX0 - 60, 22)
    put_logo(im, PANEL_BOX[2] - 62, PANEL_BOX[3] - 62, 48)
    footer(d, [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def fav_empty():
    im, d = new_page()
    header(d, 0)
    d.text((W / 2, 238), '还没有收藏的胶片', font=font(28, 'Semibold'), fill=INK, anchor='ms')
    f1, f2 = font(20, 'Medium'), font(20, 'Semibold')
    parts = [('在胶片页按 ', f1, SUB), ('↑', f2, GOLD), (' 给喜欢的胶片加星', f1, SUB)]
    w = sum(f.getlength(s) for s, f, _ in parts)
    x = W / 2 - w / 2
    for s, f, c in parts:
        d.text((x, 280), s, font=f, fill=c, anchor='ls')
        x += f.getlength(s)
    footer(d, [('ADJ', '切页'), ('DISP', '返回')])
    return im


# ---------------------------------------------------------------------------
# 叠加图（固件里）

def badge(on):
    """右上角做成和框一样的圆角（内沿半径 9），角外的像素取页面上框描边 / 底色本来的样子，所以盖上去严丝合缝。"""
    x0, y0, x1, y1 = BADGE
    ox, oy = canister_art_v8.OUT[:2]
    im = art(24).crop((x0 - ox, y0 - oy, x1 - ox, y1 - oy))
    d = ImageDraw.Draw(im)
    d.rounded_rectangle((0, 0, x1 - x0 - 1, y1 - y0 - 1), canister_art_v8.RADIUS - 1,
                        fill=GREEN if on else GREY_TAG, corners=(False, True, False, False))
    d.text(((x1 - x0) / 2, (y1 - y0) / 2 + 6), '已装卷' if on else '未装卷', font=font(17, 'Semibold'),
           fill=(255, 255, 255) if on else (200, 194, 184), anchor='ms')
    return im


def star_img(on):
    x0, y0, x1, y1 = STAR
    s = 4
    im = Image.new('RGB', ((x1 - x0) * s, (y1 - y0) * s), BG)
    d = ImageDraw.Draw(im)
    cx, cy, R, r = (x1 - x0) * s / 2, (y1 - y0) * s / 2 + 1 * s, 12 * s, 5 * s
    pts = []
    for k in range(10):
        a = -np.pi / 2 + k * np.pi / 5
        rr = R if k % 2 == 0 else r
        pts.append((cx + rr * np.cos(a), cy + rr * np.sin(a)))
    if on:
        d.polygon(pts, fill=GOLD)
    else:
        d.polygon(pts, outline=DIM, width=2 * s)
    return im.resize((x1 - x0, y1 - y0), Image.LANCZOS)


def tab_fav_strip():
    im, d = new_page()
    header(d, 0)
    draw_counter(d, 0, 0, slots=False)
    return im.crop((0, 0, W, HEAD + 1))


def digit_img(v, color):
    im = Image.new('RGB', (DIG_W, DIG_Y1 - DIG_Y0), BG)
    d = ImageDraw.Draw(im)
    d.text((DIG_W / 2, 39 - DIG_Y0), str(v), font=font(22, 'Medium'), fill=color, anchor='ms')
    return im


HEX_W, HEX_H = 10, 18


def hex_img(v):
    im = Image.new('RGB', (HEX_W, HEX_H), PANEL)
    ImageDraw.Draw(im).text((HEX_W / 2, 14), '0123456789ABCDEF'[v], font=font(15, 'Medium'), fill=GOLD, anchor='ms')
    return im


OV_NAMES = ['TAB_FAV', 'STAR_ON', 'STAR_OFF', 'BADGE_ON', 'BADGE_OFF', 'FAV_EMPTY']


def rle_rows(idx):
    out = bytearray()
    for r in idx:
        cut = np.flatnonzero(np.diff(r)) + 1
        for s, e in zip(np.r_[0, cut], np.r_[cut, len(r)]):
            n, v = int(e - s), int(r[s])
            while n:
                k = min(n, 255)
                out += bytes((k, v))
                n -= k
    return out


def overlays():
    sprites = [('TAB_FAV', 0, 0, tab_fav_strip()),
               ('STAR_ON', STAR[0], STAR[1], star_img(True)),
               ('STAR_OFF', STAR[0], STAR[1], star_img(False)),
               ('BADGE_ON', BADGE[0], BADGE[1], badge(True)),
               ('BADGE_OFF', BADGE[0], BADGE[1], badge(False)),
               ('FAV_EMPTY', 0, 0, fav_empty())]
    for s in range(4):
        for v in range(10):
            sprites.append((f'DIG{s}{v}', DIG_X[s], DIG_Y0, digit_img(v, INK if s < 2 else SUB)))
    for v in range(16):
        sprites.append((f'HEX{v}', 0, 0, hex_img(v)))
    imgs = [np.asarray(im.convert('RGB')) for *_, im in sprites]
    aw = max(i.shape[1] for i in imgs)
    atlas = np.zeros((sum(i.shape[0] for i in imgs), aw, 3), np.uint8)
    y = 0
    for i in imgs:
        atlas[y:y + i.shape[0], :i.shape[1]] = i
        atlas[y:y + i.shape[0], i.shape[1]:] = i[:, :1]
        y += i.shape[0]
    q = Image.fromarray(atlas).quantize(colors=256, method=Image.Quantize.MEDIANCUT, kmeans=4, dither=Image.Dither.NONE)
    pal = np.array(q.getpalette()[:768], np.uint8).reshape(-1, 3)
    pal = np.vstack([pal, np.zeros((256 - len(pal), 3), np.uint8)])
    qi = np.asarray(q)
    head = bytearray(np.hstack([pal, np.full((256, 1), 255, np.uint8)]).tobytes())
    offs = len(head)
    head += bytes(4 * len(sprites))
    body = bytearray()
    y = 0
    for k, ((name, x, yy, _), im) in enumerate(zip(sprites, imgs)):
        h, w = im.shape[:2]
        struct.pack_into('<I', head, offs + 4 * k, len(head) + len(body))
        body += struct.pack('<4H', x, yy, w, h) + rle_rows(qi[y:y + h, :w])
        y += h
        while len(body) % 4:
            body += b'\0'
    blob = bytes(head + body)
    (LAB / 'src/awww8_overlay.bin').write_bytes(blob)
    inc = ['@ tools/design_v8.py 生成，别手改', f'    .equ OV_COUNT, {len(sprites)}']
    inc += [f'    .equ OV_{n}, {k}' for k, n in enumerate(OV_NAMES)]
    inc += [f'    .equ OV_DIG, {len(OV_NAMES)}            @ + 格子 x 10 + 数字（格子 0..3 = 当前十位、个位、总数十位、个位）',
            f'    .equ OV_HEX, {len(OV_NAMES) + 40}           @ + 0..15，诊断用，画在指定位置',
            f'    .equ HEX_W, {HEX_W}', f'    .equ HEX_H, {HEX_H}']
    (LAB / 'src/awww8_overlay.inc').write_text('\n'.join(inc) + '\n')
    return blob, sprites


def decode_sprite(blob, k):
    pal = np.frombuffer(blob[:1024], np.uint8).reshape(256, 4)[:, :3]
    o = struct.unpack_from('<I', blob, 1024 + 4 * k)[0]
    x, y, w, h = struct.unpack_from('<4H', blob, o)
    i = o + 8
    out = np.zeros((h, w), np.uint8)
    for r in range(h):
        c = 0
        while c < w:
            n, v = blob[i], blob[i + 1]
            out[r, c:c + n] = v
            c += n
            i += 2
    return x, y, pal[out]


def apply(page, blob, k, at=None):
    x, y, rgb = decode_sprite(blob, k)
    if at:
        x, y = at
    page[y:y + rgb.shape[0], x:x + rgb.shape[1]] = rgb
    return page


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    PREV.mkdir(parents=True, exist_ok=True)
    for p in OUT.glob('*.png'):
        p.unlink()
    pages = {}
    for pos, n in enumerate(ORDER):
        pages[f'R{n:02d}A'] = film_page(n, pos)
    for i, (_, levels, *_) in enumerate(TEX_ITEMS):
        for lv in range(len(levels)):
            pages[f'S0{i + 1}{chr(65 + lv)}'] = tex_page(i, lv)
    for k in range(3):
        pages[f'A0{k + 1}A'] = about_page(k)
    for name, im in pages.items():
        im.save(OUT / f'{name}.png')
    blob, sprites = overlays()
    names = [s[0] for s in sprites]
    # 预览：胶片页（未装卷 + 没星）、收藏页（已装卷 + 有星 + 页码 2/5）、质感、关于、收藏空页
    shots = []
    a = np.asarray(pages['R05A']).copy()
    apply(a, blob, names.index('STAR_OFF'))
    apply(a, blob, names.index('BADGE_OFF'))
    shots.append(a)
    b = np.asarray(pages['R24A']).copy()
    apply(b, blob, names.index('TAB_FAV'))
    for s, v in enumerate((0, 2, 0, 5)):
        apply(b, blob, names.index(f'DIG{s}{v}'))
    apply(b, blob, names.index('STAR_ON'))
    apply(b, blob, names.index('BADGE_ON'))
    shots.append(b)
    shots += [np.asarray(pages[n]) for n in ('S01C', 'S04A', 'A01A', 'A02A', 'A03A')]
    shots.append(np.asarray(fav_empty()))
    sheet = np.zeros((480 * 4 + 30, 1440 + 10, 3), np.uint8)
    for i, s in enumerate(shots):
        r, c = divmod(i, 2)
        sheet[r * 490:r * 490 + 480, c * 730:c * 730 + 720] = s
    Image.fromarray(sheet).save(PREV / '版式预览.png')
    allf = Image.new('RGB', (5 * 360, -(-len(ORDER) // 5) * 240))
    for i, n in enumerate(ORDER):
        allf.paste(pages[f'R{n:02d}A'].resize((360, 240), Image.LANCZOS), ((i % 5) * 360, (i // 5) * 240))
    allf.save(PREV / '胶片页总览.png')
    print(f'{len(pages)} 页 → {OUT}；叠加图 {len(sprites)} 块 {len(blob)} 字节；预览 {PREV / "版式预览.png"}')


if __name__ == '__main__':
    main()
