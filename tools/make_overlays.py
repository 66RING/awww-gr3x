"""收藏功能的叠加图（固件里，画在卡上的胶片页上面）：src/awww_overlay.bin + src/awww_overlay.inc。

卡上 35 张胶片页不用改：顶栏、底栏在所有页上逐像素相同（已核对），所以运行时整块盖上新的：
  · 顶栏：收藏 / 胶片 / 质感 / 关于 四个标签（原来三个，间距 74 像素），两种：胶片页（"胶片"亮、下划线在胶片）和收藏页；
    "收藏"和收藏页里暗的"胶片"按原标签拟合出的字体字号颜色（tools/retext.py）重写，其余原样搬；
  · 底栏：←→ 换胶片 · ↑ 收藏 · ADJ 切页 · OK 选用 · DISP 返回（"↑" 是原来的 "←" 转 90°，"收藏"按"换胶片"拟合）；
  · 五角星（胶片框右上角）：实心金色 = 已收藏，灰色空心 = 没收藏；
  · 收藏页的页码 "kk / mm"（第几卷 / 收藏了几卷）：4 个位置 × 10 个数字的小块。
    左两位用卡上页面里原样的字形（十位 0–3 原本就有）；右两位按 renumber.py 的办法平移个位字形（十位 33.875、个位 40.625）；
  · 收藏还空着时的提示页：中间一块 FAV_EMPTY + 顶栏 TAB_FAV + 只有 ADJ / DISP 的底栏 BOT_EMPTY，运行时拼成整页。
格式：256 项调色板（R,G,B,A，和页面一样）+ N 个 u32 偏移（相对文件头）+ 每块：u16 x, y, w, h，然后逐行 (个数 1..255, 下标) 字节对。
全部叠加图一起量化成 256 色。另存 work/overlay/预览.png。
用法：.venv/bin/python -I tools/make_overlays.py
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from film_order import ORDER
from renumber import shifted, BG as NUM_BG, X0 as NX0, Y0 as NY0
import retext

PAGES = LAB / 'work/pages720/tuned'
OUT = LAB / 'work/overlay'
BG = np.array([16, 16, 15])
PITCH = 74                              # 标签间距
TAB_BOX = (0, 0, 720, 57)               # 顶栏叠加范围（整行宽，含下划线和分隔线；收藏空页靠它盖满顶上）
BOT_Y = 447                             # 底栏叠加从这一行起（分隔线在 445 上面，不动）
STAR_BOX = (340, 84, 364, 108)          # 胶片框（边在 x 372、y 76）里面的右上角；这块底色 35 页逐像素相同（已核对），连底色一起盖
GOLD = (255, 214, 140)
STAR_OFF = (118, 112, 102)
# 页码小块：页码框（x 22 起）内的列范围（相对 NX0），行 406..426
SLOTS = [(3, 14), (14, 24), (44, 56), (56, 70)]
ROWS = (6, 26)
NAMES = ['TAB_FILM', 'TAB_FAV', 'BOTTOM', 'STAR_ON', 'STAR_OFF', 'FAV_EMPTY', 'BOT_EMPTY', 'TAB_TEX', 'TAB_ABOUT']


def page(n):
    return np.asarray(Image.open(PAGES / f'R{n:02d}A.png').convert('RGB'))


def at_pos(p):
    return page(ORDER[p - 1])


def render_text(base, p, text, x, y):
    """按 retext 拟合出的参数在 base（float RGB）上写字"""
    h, w = base.shape[:2]
    m = retext.mask(text, p['size'], w, h, x, y, p['face'])[..., None]
    return base * (1 - m) + p['color'] * m


def tab_bars(ref):
    on = retext.fit(ref, '胶片', (18, 8, 70, 46), faces={'Semibold': 11, 'Medium': 7})
    off = retext.fit(ref, '质感', (92, 8, 142, 46), faces={'Semibold': 11, 'Medium': 7, 'Regular': 3})
    x0, y0, x1, y1 = TAB_BOX
    blank = ref[y0:y1, x0:x1].astype(float).copy()
    blank[0:51, 12:300] = BG
    blank[50:57, 12:300] = ref[50:57, 400:401].astype(float)        # 分隔线那几行（远处的干净列）
    under = ref[50:57, 16:72].astype(float)                           # 胶片下面的金色下划线（连同分隔线）
    block = lambda xa, xb: ref[6:50, xa:xb].astype(float)
    zhigan, guanyu = block(92, 142), block(166, 216)
    film_on = block(18, 70)

    def base():
        b = blank.copy()
        b[6:50, 92 + PITCH:142 + PITCH] = zhigan
        b[6:50, 166 + PITCH:216 + PITCH] = guanyu
        return b
    film = base()                                                      # 胶片页：收藏暗、胶片亮
    film = render_text(film, off, '收藏', off['x'] - PITCH, off['y'])
    film[6:50, 18 + PITCH:70 + PITCH] = film_on
    film[50:57, 16 + PITCH:72 + PITCH] = under
    fav = base()                                                       # 收藏页：收藏亮、胶片暗
    fav = render_text(fav, on, '收藏', on['x'], on['y'])
    fav = render_text(fav, off, '胶片', off['x'], off['y'])
    fav[50:57, 16:72] = under
    print(f'顶栏：亮标签 {on["face"]} {on["size"]} 误差 {on["err"]:.3f}；暗标签 {off["face"]} {off["size"]} 误差 {off["err"]:.3f}')
    # V7：质感页、关于页（卡上 S / A 页的顶栏是三个标签，"质感"/"关于"亮）→ 四个标签，收藏、胶片暗
    s_ref = np.asarray(Image.open(PAGES / 'S01A.png').convert('RGB'))
    a_ref = np.asarray(Image.open(PAGES / 'A01A.png').convert('RGB'))

    def dim_first_two(b):
        b = render_text(b, off, '收藏', off['x'] - PITCH, off['y'])
        return render_text(b, off, '胶片', off['x'], off['y'])
    tex = dim_first_two(base())
    tex[6:50, 92 + PITCH:142 + PITCH] = s_ref[6:50, 92:142]
    tex[50:57, 90 + PITCH:146 + PITCH] = s_ref[50:57, 90:146]
    about = dim_first_two(base())
    about[6:50, 166 + PITCH:216 + PITCH] = a_ref[6:50, 166:216]
    about[50:57, 164 + PITCH:220 + PITCH] = a_ref[50:57, 164:220]
    return film, fav, tex, about


def bottom_bar(ref, empty=False):
    bar = np.repeat(ref[BOT_Y:480, 150:151].astype(float), 720, axis=1)      # 底栏底色（逐行同色）
    item = lambda xa, xb: ref[BOT_Y:480, xa:xb].astype(float)
    A, C, D, E = item(19, 101), item(237, 302), item(438, 495), item(631, 700)
    if empty:                                       # 收藏空着：只能切页和返回
        bar[:, 19:84] = C
        bar[:, 631:700] = E
        return bar
    txt = retext.fit(ref, '换胶片', (52, 450, 102, 476), faces={'Medium': 7, 'Semibold': 11, 'Regular': 3})
    # "←" 字形：第一个箭头
    ink = (np.abs(ref[450:476, 19:60].astype(int) - ref[460, 150]).max(2) > 40).any(0)
    xs = np.flatnonzero(ink)
    first_end = xs[0] + np.flatnonzero(np.diff(xs) > 1)[0] if (np.diff(xs) > 1).any() else xs[-1]
    arrow = ref[450:476, 19 + xs[0] - 1:19 + first_end + 2].astype(float)
    up = np.rot90(arrow, -1)                        # ← 顺时针转 90° = ↑
    # 新排法：五项等间距，首尾和原来一样
    wB = up.shape[1] + 34
    widths = [A.shape[1], wB, C.shape[1], D.shape[1], E.shape[1]]
    gap = (700 - 19 - sum(widths)) / 4
    xs_ = [19]
    for w in widths[:-1]:
        xs_.append(xs_[-1] + w + gap)
    xs_ = [int(round(v)) for v in xs_]
    for blk, x in zip((A, None, C, D, E), xs_):
        if blk is not None:
            bar[:, x:x + blk.shape[1]] = blk
    xb = xs_[1]
    cy = 462 - BOT_Y - up.shape[0] // 2
    bar[cy:cy + up.shape[0], xb:xb + up.shape[1]] = up
    full = np.repeat(ref[0:480, 150:151].astype(float), 720, axis=1)
    full[BOT_Y:480] = bar
    # 字色：拟合出来的偏灰（框里混进了箭头），直接取"换胶片"笔画最亮处的颜色
    reg = ref[450:476, 60:102].reshape(-1, 3).astype(float)
    txt['color'] = reg[reg.sum(1).argmax()]
    # 箭头和字的间距照 "→ 换"：原来第二个箭头末端到"换"字起笔
    ink_all = np.flatnonzero((np.abs(ref[450:476, 19:102].astype(int) - ref[460, 150]).max(2) > 40).any(0))
    jumps = np.flatnonzero(np.diff(ink_all) > 3)
    space = int(ink_all[jumps[-1] + 1] - ink_all[jumps[-1]]) if len(jumps) else 6
    l = retext.font(txt['size'], txt['face']).getbbox('收藏')[0]
    ink_up = np.flatnonzero((np.abs(up.astype(int) - ref[460, 150]).max(2) > 40).any(0))
    full = render_text(full, txt, '收藏', xb + ink_up[-1] + space - l, txt['y'])
    print(f'底栏：文字 {txt["face"]} {txt["size"]} 误差 {txt["err"]:.3f}；五项起点 {xs_}')
    return full[BOT_Y:480]


def star(filled, size=STAR_BOX, color=None, bg=BG):
    x0, y0, x1, y1 = size
    w, h = x1 - x0, y1 - y0
    S = 8
    r_out, r_in = min(w, h) / 2 - 1.5, (min(w, h) / 2 - 1.5) * .40
    cx, cy = w / 2, h / 2 + .8
    pts = []
    for k in range(10):
        a = -np.pi / 2 + k * np.pi / 5
        r = r_out if k % 2 == 0 else r_in
        pts.append(((cx + r * np.cos(a)) * S, (cy + r * np.sin(a)) * S))
    m = Image.new('L', (w * S, h * S), 0)
    d = ImageDraw.Draw(m)
    if filled:
        d.polygon(pts, fill=255)
    else:
        d.line(pts + [pts[0]], fill=255, width=int(1.6 * S), joint='curve')
    a = np.asarray(m.resize((w, h), Image.BOX), float)[..., None] / 255
    c = np.array(color or (GOLD if filled else STAR_OFF), float)
    return bg * (1 - a) + c * a


def digits():
    """4 个位置 × 10 个数字的页码小块（框内 20 行）"""
    box = lambda p: at_pos(p)[NY0:NY0 + 32, NX0:NX0 + 72].astype(float)
    ones = {d: box(d if d else 10)[:, 14:24] for d in range(10)}
    tens = {0: box(5), 1: box(13), 2: box(23), 3: box(33)}

    def glyph(d):
        g = np.tile(NUM_BG, (32, 72, 1))
        g[:, 14:24] = ones[d]
        return g
    out = {}
    r0, r1 = ROWS
    for d in range(10):
        lt = tens[d] if d in tens else shifted(glyph(d), -8.375)
        out[(0, d)] = lt[r0:r1, 3:14]
        out[(1, d)] = glyph(d)[r0:r1, 14:24]
        rt = box(5) if d == 3 else shifted(glyph(d), 33.875)         # 原页面总数十位就是 "3"
        out[(2, d)] = rt[r0:r1, 44:56]
        ro = shifted(glyph(d), 40.625)
        out[(3, d)] = ro[r0:r1, 56:70]
    return out


def empty_page(tab_fav, ref):
    im = np.tile(BG.astype(float), (480, 720, 1))
    x0, y0, x1, y1 = TAB_BOX
    im[y0:y1, x0:x1] = tab_fav
    im[55, x1:720] = ref[55, x1:720]
    im[440:BOT_Y] = ref[440:BOT_Y]
    im[BOT_Y:480] = bottom_bar(ref, empty=True)
    big = star(False, (340, 150, 380, 190), color=(150, 140, 120))
    im[150:190, 340:380] = big
    pil = Image.fromarray(im.round().clip(0, 255).astype(np.uint8))
    d = ImageDraw.Draw(pil)
    lines = [('还没有收藏的胶片', 'Semibold', 24, (236, 236, 232), 208),
             ('在胶片页按 ↑ 加星，常用的胶片就会出现在这里', 'Regular', 16, (170, 170, 166), 254)]
    for text, face, size, color, y in lines:
        f = retext.font(size, face)
        l, t, r, b = f.getbbox(text)
        d.text((360 - (r - l) / 2 - l, y), text, font=f, fill=color)
    return np.asarray(pil).astype(float)


def rle_rows(idx):
    out = bytearray()
    for row in idx:
        cut = np.flatnonzero(np.diff(row)) + 1
        for s, e in zip(np.r_[0, cut], np.r_[cut, len(row)]):
            n, v = int(e - s), int(row[s])
            while n:
                k = min(n, 255)
                out += bytes((k, v))
                n -= k
    return out


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    ref = at_pos(13)
    tab_film, tab_fav, tab_tex, tab_about = tab_bars(ref)
    bot = bottom_bar(ref)
    dig = digits()
    star_bg = ref[STAR_BOX[1]:STAR_BOX[3], STAR_BOX[0]:STAR_BOX[2]].astype(float)
    sprites = [  # (名字, x, y, 图)
        ('TAB_FILM', TAB_BOX[0], TAB_BOX[1], tab_film),
        ('TAB_FAV', TAB_BOX[0], TAB_BOX[1], tab_fav),
        ('BOTTOM', 0, BOT_Y, bot),
        ('STAR_ON', STAR_BOX[0], STAR_BOX[1], star(True, bg=star_bg)),
        ('STAR_OFF', STAR_BOX[0], STAR_BOX[1], star(False, bg=star_bg)),
        ('FAV_EMPTY', 0, TAB_BOX[3], empty_page(tab_fav, ref)[TAB_BOX[3]:BOT_Y]),     # 中间一块；顶栏、底栏另画
        ('BOT_EMPTY', 0, BOT_Y, bottom_bar(ref, empty=True)),
        ('TAB_TEX', TAB_BOX[0], TAB_BOX[1], tab_tex),
        ('TAB_ABOUT', TAB_BOX[0], TAB_BOX[1], tab_about),
    ]
    for s in range(4):
        for d in range(10):
            sprites.append((f'DIG{s}{d}', NX0 + SLOTS[s][0], NY0 + ROWS[0], dig[(s, d)]))
    # 一起量化
    imgs = [np.clip(np.round(im), 0, 255).astype(np.uint8) for _, _, _, im in sprites]
    atlas_w = max(i.shape[1] for i in imgs)
    atlas = np.zeros((sum(i.shape[0] for i in imgs), atlas_w, 3), np.uint8)
    y = 0
    for i in imgs:
        atlas[y:y + i.shape[0], :i.shape[1]] = i
        atlas[y:y + i.shape[0], i.shape[1]:] = i[:, :1]
        y += i.shape[0]
    q = Image.fromarray(atlas).quantize(colors=256, method=Image.Quantize.MEDIANCUT, kmeans=4, dither=Image.Dither.NONE)
    pal = np.array(q.getpalette()[:768], np.uint8).reshape(-1, 3)
    pal = np.vstack([pal, np.zeros((256 - len(pal), 3), np.uint8)])
    qi = np.asarray(q)
    err = np.abs(pal[qi].astype(int) - atlas.astype(int)).max(2)
    head = bytearray(np.hstack([pal, np.full((256, 1), 255, np.uint8)]).tobytes())
    offs_at = len(head)
    head += bytes(4 * len(sprites))
    body = bytearray()
    y = 0
    preview = at_pos(13).copy()
    for k, ((name, x, yy, _), im) in enumerate(zip(sprites, imgs)):
        h, w = im.shape[:2]
        idx = qi[y:y + h, :w]
        y += h
        struct.pack_into('<I', head, offs_at + 4 * k, len(head) + len(body))
        body += struct.pack('<4H', x, yy, w, h) + rle_rows(idx)
        while len(body) % 4:
            body += b'\0'
    blob = bytes(head + body)
    (LAB / 'src/awww_overlay.bin').write_bytes(blob)
    inc = ['@ tools/make_overlays.py 生成，别手改', f'    .equ OV_COUNT, {len(sprites)}']
    inc += [f'    .equ OV_{n}, {k}' for k, n in enumerate(NAMES)]
    inc += [f'    .equ OV_DIG, {len(NAMES)}            @ + 位置 x 10 + 数字（位置 0..3 = 第几卷十位、个位、总数十位、个位）']
    inc += [f'    .equ OV_STAR_X, {STAR_BOX[0]}', f'    .equ OV_STAR_Y, {STAR_BOX[1]}']
    (LAB / 'src/awww_overlay.inc').write_text('\n'.join(inc) + '\n')
    np.save(OUT / 'decoded_check.npy', np.array([len(blob)]))
    print(f'{len(sprites)} 块叠加图，{len(blob)} 字节；量化最大误差 {int(err.max())}，平均 {err.mean():.2f}')
    return blob


def expected(page, tab=0, starred=False, k=None, m=None, blob=None):
    """仿真比对用：卡上页面（H x W x 4，R,G,B,A）+ 固件叠加之后画布应有的样子"""
    blob = blob or (LAB / 'src/awww_overlay.bin').read_bytes()
    out = np.array(page, copy=True)

    def put(i):
        x, y, rgb = decode(blob, i)
        out[y:y + rgb.shape[0], x:x + rgb.shape[1], :3] = rgb
        out[y:y + rgb.shape[0], x:x + rgb.shape[1], 3] = 255
    put('TAB_FAV' if tab else 'TAB_FILM')
    put('BOTTOM')
    put('STAR_ON' if starred else 'STAR_OFF')
    if tab:
        for s_, v in ((0, k // 10), (1, k % 10), (2, m // 10), (3, m % 10)):
            put(len(NAMES) + s_ * 10 + v)
    return out


def empty_expected(blob=None):
    """收藏空页：顶栏 + 中间 + 底栏盖满整个 720x480"""
    blob = blob or (LAB / 'src/awww_overlay.bin').read_bytes()
    out = np.zeros((480, 720, 4), np.uint8)
    cover = np.zeros((480, 720), bool)
    for i in ('TAB_FAV', 'FAV_EMPTY', 'BOT_EMPTY'):
        x, y, rgb = decode(blob, i)
        out[y:y + rgb.shape[0], x:x + rgb.shape[1], :3] = rgb
        out[y:y + rgb.shape[0], x:x + rgb.shape[1], 3] = 255
        cover[y:y + rgb.shape[0], x:x + rgb.shape[1]] = True
    assert cover.all()
    return out


def decode(blob, name_or_k):
    """给仿真比对：解出第 k 块 → (x, y, RGB)"""
    k = NAMES.index(name_or_k) if isinstance(name_or_k, str) else name_or_k
    pal = np.frombuffer(blob[:1024], np.uint8).reshape(256, 4)[:, :3]
    off, = struct.unpack_from('<I', blob, 1024 + 4 * k)
    x, y, w, h = struct.unpack_from('<4H', blob, off)
    i = off + 8
    rows = []
    for _ in range(h):
        row = []
        while len(row) < w:
            n, v = blob[i], blob[i + 1]
            row += [v] * n
            i += 2
        assert len(row) == w
        rows.append(row)
    return x, y, pal[np.array(rows)]


if __name__ == '__main__':
    blob = main()
    # 预览：胶片页 + 收藏页（第 13 位，假设收藏了 7 卷、这是第 3 卷）+ 空收藏页
    ref = at_pos(13)

    def put(img, k):
        x, y, rgb = decode(blob, k)
        img[y:y + rgb.shape[0], x:x + rgb.shape[1]] = rgb
    a = ref.copy()
    for k in ('TAB_FILM', 'BOTTOM', 'STAR_OFF'):
        put(a, k)
    b = ref.copy()
    for k in ('TAB_FAV', 'BOTTOM', 'STAR_ON'):
        put(b, k)
    for s, d in enumerate((0, 3, 0, 7)):
        put(b, len(NAMES) + s * 10 + d)
    c = ref.copy()
    for k in ('TAB_FAV', 'FAV_EMPTY', 'BOT_EMPTY'):
        put(c, k)
    sheet = np.full((480 * 3 + 16, 720, 3), 60, np.uint8)
    sheet[:480], sheet[488:968], sheet[976:] = a, b, c
    Image.fromarray(sheet).save(OUT / '预览.png')
