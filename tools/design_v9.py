"""V9 页面：在 V8 版式（tools/design_v8.py，不改它）上换掉机主 V8 真机反馈里的问题，生成卡上整页 + 固件叠加图。

  · 胶片页：左边桶图改用 tools/canister_art_v9.py（原始渲染图一次合成、三只桶原色、干净背景、不出框），
    这一块在卡上存原色（AWP2 的 RGB 块，tools/make_pages9.py），不再降到 256 色；文字用 tools/film_text9.py；
  · 质感页：样片用固件同一套算法（tools/tex_model9.py）出图——颗粒按 1:2（和机内放大回看接近）、HDF / 时间戳 / 画幅
    是整张缩小（和手机上看整张一样，时间戳的字形、大小、位置和成片一致）；样片这一块也存原色；
  · 录像模式的质感页 S0VA：四项变灰、样片区写"录像时不可用"（固件录像时显示这一页、按键不改档位）；
  · 关于页：免责协议删掉商标那句；开发目的改标题和正文（机主原话）。
输出：work/pages720/v9/*.png（整页）+ blocks.json（每页哪些矩形存原色），src/awww9_overlay.bin / .inc，
      work/v9/版式预览.png、work/v9/胶片页总览.png。
用法：.venv/bin/python -I tools/design_v9.py
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageOps

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
from design_v8 import (W, H, BG, INK, TEXT2, SUB, DIM, GOLD, PANEL, PANEL_LINE, GREEN, GREY_TAG, M, COL0, COL1, FOOT,
                       TEX_ITEMS, ABOUT, PANEL_BOX, PX0, PX1, BADGE, STAR, DIG_X, DIG_Y0, OV_NAMES, HEX_W,
                       font, new_page, header, footer, wrap, put_logo, title_lines, row, paragraphs, colored_lines,
                       fav_empty, star_img, tab_fav_strip, digit_img, hex_img, rle_rows, V49_TEX, SAMPLE)
from build_awww import LAB
from film_order import ORDER8 as ORDER, FILMS8 as FILMS
from film_text9 import TEXT
import canister_art_v9 as ART
import tex_model9 as TM

OUT = LAB / 'work/pages720/v9'
PREV = LAB / 'work/v9'
ART_BOX = (ART.FRAME[0], ART.FRAME[1], ART.FRAME[2] - ART.FRAME[0] + 1, ART.FRAME[3] - ART.FRAME[1] + 1)   # x, y, w, h
SAMPLE_XY = (332, 76)
SAMPLE_BOX = (SAMPLE_XY[0], SAMPLE_XY[1], SAMPLE[0], SAMPLE[1])
FRAME_IN = (ART.FRAME[0] + 1, ART.FRAME[1] + 1, ART.FRAME[2] - 1, ART.FRAME[3] - 1)
T_SAMPLE = (2026, 11, 27, 18, 30, 0, 0)


def film_page(n, pos):
    im, d = new_page()
    header(d, 1, (pos + 1, FILMS))
    im.paste(ART.render(n), ART.FRAME[:2])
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
    footer(d, D.FILM_FOOT)
    return im


# ---------------------------------------------------------------------------- 质感样片（固件算法）
def to_ycc(rgb):
    r, g, b = [rgb[..., k].astype(np.float64) for k in range(3)]
    y = 0.299 * r + 0.587 * g + 0.114 * b
    cb = 128 - 0.168736 * r - 0.331264 * g + 0.5 * b
    cr = 128 + 0.5 * r - 0.418688 * g - 0.081312 * b
    Y = np.clip(np.rint(y), 0, 255).astype(np.uint8)
    C = np.empty(Y.shape, np.uint8)
    C[:, 0::2] = np.clip(np.rint((cb[:, 0::2] + cb[:, 1::2]) / 2), 0, 255)
    C[:, 1::2] = np.clip(np.rint((cr[:, 0::2] + cr[:, 1::2]) / 2), 0, 255)
    return Y, C


def to_rgb(Y, C):
    y = Y.astype(np.float64)
    cb = np.repeat(C[:, 0::2].astype(np.float64), 2, 1) - 128
    cr = np.repeat(C[:, 1::2].astype(np.float64), 2, 1) - 128
    return np.clip(np.rint(np.stack([y + 1.402 * cr, y - 0.344136 * cb - 0.714136 * cr, y + 1.772 * cb], -1)), 0, 255).astype(np.uint8)


_TABS = None


def tabs():
    global _TABS
    if _TABS is None:
        _TABS = TM.load_tables()
    return _TABS


def src_img(key, size):
    with Image.open(V49_TEX / f'{key}.png') as im:
        return np.asarray(ImageOps.fit(im.convert('RGB'), size, Image.LANCZOS))


def run(rgb, lv):
    Y, C = to_ycc(rgb)
    TM.process(Y, C, 1, lv, T_SAMPLE, 256, TM.seed_of(T_SAMPLE), tabs())
    return to_rgb(Y, C)


def tex_sample(key, level):
    """颗粒：728x484（= 6000x4000 成片里的一块）出图后缩成 1/2；其余：3000x2000 整张出图后缩到样片大小。
    时间戳 / HDF / 画幅都按长边或短边的比例算，3000x2000 和 6000x4000 的样子一样（只是更省时间）。"""
    if key == 'grain':
        big = src_img(key, (SAMPLE[0] * 2, SAMPLE[1] * 2))
        out = run(big, (level, 0, 0, 0)) if level else big
    else:
        big = src_img(key, (3000, 2000))
        lv = {'hdf': (0, level, 0, 0), 'stamp': (0, 0, level, 0), 'aspect': (0, 0, 0, level)}[key]
        out = run(big, lv) if level else big
    return Image.fromarray(out).resize(SAMPLE, Image.LANCZOS)


TEX_PLACE = {
    'grain': '颗粒按 1:2 显示（接近机内放大回看）',
    'hdf': '整张缩小显示（接近手机上看整张）',
    'stamp': '整张缩小显示，时间戳和成片相同',
    'aspect': '整张缩小显示，黑边和成片相同',
}


def tex_page(item, level):
    im, d = new_page()
    header(d, 2)
    for k, (name, levels, *_) in enumerate(TEX_ITEMS):
        y = 76 + k * 62
        row(d, (M, y, 304, y + 56), name, k == item, levels[level] if k == item else None)
    name, levels, key, place, desc = TEX_ITEMS[item]
    im.paste(tex_sample(key, level), SAMPLE_XY)
    d.rectangle((331, 75, 696, 318), outline=PANEL_LINE)
    d.text((332, 344), TEX_PLACE[key], font=font(17, 'Regular'), fill=SUB, anchor='ls')
    for k, line in enumerate(wrap(desc, font(22, 'Medium'), W - 2 * M)):
        d.text((M, 390 + k * 30), line, font=font(22, 'Medium'), fill=TEXT2, anchor='ls')
    footer(d, [('↑↓', '选项目'), ('←→', '换档'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def movie_page():
    """录像模式：四项灰掉，样片区灰底写"录像时不可用"。"""
    im, d = new_page()
    header(d, 2)
    grey_fill, grey_line, grey_ink = (24, 23, 21), (40, 38, 35), (88, 83, 77)
    for k, (name, *_) in enumerate(TEX_ITEMS):
        y = 76 + k * 62
        d.rounded_rectangle((M, y, 304, y + 56), 8, fill=grey_fill, outline=grey_line, width=1)
        d.text((M + 18, y + 28 + 8), name, font=font(22, 'Semibold'), fill=grey_ink, anchor='ls')
    d.rectangle((331, 75, 696, 318), fill=(22, 21, 19), outline=grey_line)
    d.text((514, 196), '录像时不可用', font=font(28, 'Semibold'), fill=(150, 142, 132), anchor='ms')
    d.text((514, 232), '颗粒、HDF、时间戳、画幅只在拍照时生效', font=font(17, 'Regular'), fill=grey_ink, anchor='ms')
    for k, line in enumerate(wrap('切回拍照模式后，再打开这一页就能调整。', font(22, 'Medium'), W - 2 * M)):
        d.text((M, 390 + k * 30), line, font=font(22, 'Medium'), fill=SUB, anchor='ls')
    footer(d, [('ADJ', '切页'), ('DISP', '返回')])
    return im


# ---------------------------------------------------------------------------- 关于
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
            '刷入本固件可能使相机无法启动、功能异常或数据丢失，也可能影响官方保修。刷机前请备份，并自行承担全部风险。',
            [('本固件禁止商用和倒卖。', GOLD)],
        ], size=19, lh=28, gap=8)
    else:
        d.text((PX0, 122), 'AWWW相机', font=tf, fill=INK, anchor='ls')
        paragraphs(d, 140, [
            '爱物为玩开发的这个相机内程序，是因为特别喜欢理光相机，所以想让这台理光GR3x更好用。',
            '我把选胶片和调质感放在了取景时伸手就能找到的位置，让你在按快门前就能决定想要的风格。它还是那台熟悉的 GR，只是多了一点可玩的空间。',
            [('我只是想让你们手里的 GR 更完美一些，因为 — ', TEXT2), ('爱物为玩。', GOLD)],
        ], size=18, lh=27, gap=6)
        f = font(16, 'Regular')
        note = [('本固件', SUB), ('免费开源', GOLD), ('。如果觉得好用，欢迎在 B 站搜索「爱物为玩」关注一下。谢谢啦！', SUB)]
        colored_lines(d, PX0, 372, note, f, PX1 - PX0 - 60, 22)
    put_logo(im, PANEL_BOX[2] - 62, PANEL_BOX[3] - 62, 48)
    footer(d, [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


# ---------------------------------------------------------------------------- 叠加图（V9 自己的一份，V8 的不动）
def badge(on):
    """右上角和框一样的圆角，角外取 V9 桶图上本来的像素（52 页背景相同，框右上角没有桶）。"""
    x0, y0, x1, y1 = BADGE
    ox, oy = ART.FRAME[:2]
    im = ART.render(24).crop((x0 - ox, y0 - oy, x1 - ox, y1 - oy))
    d = ImageDraw.Draw(im)
    d.rounded_rectangle((0, 0, x1 - x0 - 1, y1 - y0 - 1), ART.RADIUS - 1,
                        fill=GREEN if on else GREY_TAG, corners=(False, True, False, False))
    d.text(((x1 - x0) / 2, (y1 - y0) / 2 + 6), '已装卷' if on else '未装卷', font=font(17, 'Semibold'),
           fill=(255, 255, 255) if on else (200, 194, 184), anchor='ms')
    return im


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
    (LAB / 'src/awww9_overlay.bin').write_bytes(blob)
    inc = ['@ tools/design_v9.py 生成，别手改', f'    .equ OV_COUNT, {len(sprites)}']
    inc += [f'    .equ OV_{n}, {k}' for k, n in enumerate(OV_NAMES)]
    inc += [f'    .equ OV_DIG, {len(OV_NAMES)}            @ + 格子 x 10 + 数字（格子 0..3 = 当前十位、个位、总数十位、个位）',
            f'    .equ OV_HEX, {len(OV_NAMES) + 40}           @ + 0..15，诊断用，画在指定位置',
            f'    .equ HEX_W, {HEX_W}', f'    .equ HEX_H, {D.HEX_H}']
    (LAB / 'src/awww9_overlay.inc').write_text('\n'.join(inc) + '\n')
    return blob, sprites


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    PREV.mkdir(parents=True, exist_ok=True)
    for p in OUT.glob('*.png'):
        p.unlink()
    pages, blocks = {}, {}
    for pos, n in enumerate(ORDER):
        name = f'R{n:02d}A'
        pages[name] = film_page(n, pos)
        blocks[name] = [ART_BOX]
    for i, (_, levels, *_) in enumerate(TEX_ITEMS):
        for lv in range(len(levels)):
            name = f'S0{i + 1}{chr(65 + lv)}'
            pages[name] = tex_page(i, lv)
            blocks[name] = [SAMPLE_BOX]
    pages['S0VA'] = movie_page()
    blocks['S0VA'] = []
    for k in range(3):
        pages[f'A0{k + 1}A'] = about_page(k)
        blocks[f'A0{k + 1}A'] = []
    for name, im in pages.items():
        im.save(OUT / f'{name}.png')
    (OUT / 'blocks.json').write_text(json.dumps(blocks, indent=0))
    blob, sprites = overlays()
    names = [s[0] for s in sprites]
    shots = []
    a = np.asarray(pages['R10A']).copy()
    D.apply(a, blob, names.index('STAR_OFF'))
    D.apply(a, blob, names.index('BADGE_OFF'))
    shots.append(a)
    b = np.asarray(pages['R24A']).copy()
    D.apply(b, blob, names.index('TAB_FAV'))
    for s, v in enumerate((0, 2, 0, 5)):
        D.apply(b, blob, names.index(f'DIG{s}{v}'))
    D.apply(b, blob, names.index('STAR_ON'))
    D.apply(b, blob, names.index('BADGE_ON'))
    shots.append(b)
    shots += [np.asarray(pages[n]) for n in ('S01D', 'S02D', 'S03C', 'S04F', 'S0VA', 'A02A', 'A03A', 'R31A')]
    rows = -(-len(shots) // 2)
    sheet = np.zeros((rows * 490, 1450, 3), np.uint8)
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
