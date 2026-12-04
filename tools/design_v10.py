"""V10 页面：在 V9 版式（tools/design_v9.py，不改它）上按机主 V9 真机反馈改，生成卡上整页 + 固件叠加图。

  · 胶片页：桶图改用 tools/canister_art_v10.py（片头伸出框外、主桶悬浮影、背景抖动去断层），原色块扩大到 OUT 整块；
    顺序按品牌（film_order.ORDER10），页码跟着变；
  · 质感页：样片用 V10 的颗粒（tools/tex_model10.py）；去掉样片下的说明和底下的效果示意，改成一行金色的
    「注意：质感页面所有效果作用于任何胶片。」（机主原话）；
  · 录像质感页、关于页：同 V9。
输出：work/pages720/v10/*.png + blocks.json，src/awww10_overlay.bin / .inc，work/v10/版式预览.png、work/v10/胶片页总览.png。
用法：.venv/bin/python -I tools/design_v10.py
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import design_v9 as D9
from design_v8 import (W, INK, TEXT2, SUB, GOLD, PANEL_LINE, GREEN, GREY_TAG, M, COL0, COL1, FOOT, TEX_ITEMS,
                       BADGE, STAR, DIG_X, DIG_Y0, OV_NAMES, HEX_W, font, new_page, header, footer, wrap, put_logo,
                       title_lines, row, fav_empty, star_img, tab_fav_strip, digit_img, hex_img, rle_rows)
from build_awww import LAB
from film_order import ORDER10 as ORDER
from film_text9 import TEXT
import canister_art_v10 as ART
import tex_model10 as TM

D9.TM = TM                       # 质感样片走 V10 的颗粒
D9._TABS = None

OUT = LAB / 'work/pages720/v10'
PREV = LAB / 'work/v10'
FILMS = len(ORDER)
ART_BOX = (ART.OUT[0], ART.OUT[1], ART.OW, ART.OH)          # x, y, w, h（原色块）
SAMPLE_BOX = D9.SAMPLE_BOX
FRAME_IN = D9.FRAME_IN
NOTE = '注意：质感页面所有效果作用于任何胶片。'


def film_page(n, pos):
    im, d = new_page()
    header(d, 1, (pos + 1, FILMS))
    im.paste(ART.render(n), ART.OUT[:2])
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


def tex_page(item, level):
    im, d = new_page()
    header(d, 2)
    for k, (name, levels, *_) in enumerate(TEX_ITEMS):
        y = 76 + k * 62
        row(d, (M, y, 304, y + 56), name, k == item, levels[level] if k == item else None)
    key = TEX_ITEMS[item][2]
    im.paste(D9.tex_sample(key, level), D9.SAMPLE_XY)
    d.rectangle((331, 75, 696, 318), outline=PANEL_LINE)
    d.text((M, 390), NOTE, font=font(22, 'Medium'), fill=GOLD, anchor='ls')
    footer(d, [('↑↓', '选项目'), ('←→', '换档'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def badge(on):
    """右上角和框一样的圆角，角外取 V10 桶图上本来的像素（框右上角没有桶，52 页相同）。"""
    x0, y0, x1, y1 = BADGE
    ox, oy = ART.OUT[:2]
    im = ART.render(24).crop((x0 - ox, y0 - oy, x1 - ox, y1 - oy))
    d = ImageDraw.Draw(im)
    d.rounded_rectangle((0, 0, x1 - x0 - 1, y1 - y0 - 1), ART.RADIUS - 1,
                        fill=GREEN if on else GREY_TAG, corners=(False, True, False, False))
    d.text(((x1 - x0) / 2, (y1 - y0) / 2 + 6), '已装卷' if on else '未装卷', font=font(17, 'Semibold'),
           fill=(255, 255, 255) if on else (200, 194, 184), anchor='ms')
    return im


def overlays():
    """同 V9（tools/design_v9.py overlays），只换徽标底图和输出文件名"""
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
    (LAB / 'src/awww10_overlay.bin').write_bytes(blob)
    inc = ['@ tools/design_v10.py 生成，别手改', f'    .equ OV_COUNT, {len(sprites)}']
    inc += [f'    .equ OV_{n}, {k}' for k, n in enumerate(OV_NAMES)]
    inc += [f'    .equ OV_DIG, {len(OV_NAMES)}            @ + 格子 x 10 + 数字（格子 0..3 = 当前十位、个位、总数十位、个位）',
            f'    .equ OV_HEX, {len(OV_NAMES) + 40}           @ + 0..15，诊断用，画在指定位置',
            f'    .equ HEX_W, {HEX_W}', f'    .equ HEX_H, {D.HEX_H}']
    (LAB / 'src/awww10_overlay.inc').write_text('\n'.join(inc) + '\n')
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
    pages['S0VA'] = D9.movie_page()
    blocks['S0VA'] = []
    for k in range(3):
        pages[f'A0{k + 1}A'] = D9.about_page(k)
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
    shots += [np.asarray(pages[n]) for n in ('S01C', 'S01D', 'S02D', 'S03C', 'S04F', 'R01A')]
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
