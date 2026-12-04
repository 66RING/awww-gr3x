"""V11 页面（在 V10 版式 tools/design_v10.py 上改，V10 那份不动）。
目前已做：
  · 质感页时间戳样片换成 V11 的时间戳（tools/tex_model11.py）：和 V10 一样整张缩小显示，大小、位置和成片一致
    （机主：看不清就看不清，要的是和成片一致，不放大）。
还要做（reports/v11-plan.md 第 19 节）：暗角一行、画幅提示、1:1 灰显、PAGES.V11。
用法：.venv/bin/python -I tools/design_v11.py   → work/v11/质感页时间戳样片.png（S03 三档预览）
      .venv/bin/python -I tools/design_v11.py --tex → work/v11/质感页五行样图.png（V11 五行质感页）
      .venv/bin/python -I tools/design_v11.py --pages → work/pages720/v11（整套卡上页面的 png，再跑 tools/make_pages11.py）
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v10 as D10
import design_v9 as D9
import design_v8 as D
import tex_model11 as TM
from build_awww import LAB

PREV = LAB / 'work/v11'
_TABS = None


def tabs():
    global _TABS
    if _TABS is None:
        _TABS = TM.load_tables()
    return _TABS


def run(rgb, lv, info=None):
    Y, C = D9.to_ycc(rgb)
    TM.process(Y, C, 1, lv, D9.T_SAMPLE, 256, TM.seed_of(D9.T_SAMPLE), tabs(), info=info)
    return D9.to_rgb(Y, C)


def tex_sample(key, level):
    """V11：颗粒 1:2，其余整张缩小（同 V10）。档位元组多了第 5 项暗角"""
    if key == 'grain':
        big = D9.src_img(key, (D9.SAMPLE[0] * 2, D9.SAMPLE[1] * 2))
        out = run(big, (level, 0, 0, 0, 0)) if level else big
        return Image.fromarray(out).resize(D9.SAMPLE, Image.LANCZOS)
    big = D9.src_img('grain' if key == 'vignette' else key, (3000, 2000))   # 暗角借颗粒那张（四角大多不黑，看得出）
    lv = {'hdf': (0, level, 0, 0, 0), 'stamp': (0, 0, level, 0, 0), 'aspect': (0, 0, 0, level, 0), 'vignette': (0, 0, 0, 0, level)}[key]
    out = run(big, lv) if level else big
    return Image.fromarray(out).resize(D9.SAMPLE, Image.LANCZOS)


D9.tex_sample = tex_sample          # design_v10.tex_page 经 D9.tex_sample 取样片


# ---------------------------------------------------------------------------- V11 质感页：五行
TEX_ITEMS = D10.TEX_ITEMS + [('暗角', ['关', '弱', '中', '强'], 'vignette', '巷口骑车人', '四角压暗，按裁切后画面算。')]
ROW_Y0, ROW_PITCH, ROW_H = 78, 49, 38          # 五行放进原来四行的高度（和样片框齐）；机主 2026-11-28"太大了，小一些"：行高 44→38、字 22→18
ROW_FONT, VAL_FONT, NOTE_FONT, NOTE2_FONT = 18, 17, 18, 16
NOTES = ['注意：质感页面所有效果作用于任何胶片。', '画幅功能仅在原相机3:2比例下生效。']
# 第一行：机主 2026-11-28 定"还是按这句描述"（V10 原话不改）；
# 第二行是机主原话（第 1 节表格第 3 条），机主："只在画幅选项下显示"


def small_row(d, box, text, selected, value=None):
    """design_v8.row 的小号：字 18、档位 17、箭头 5"""
    x0, y0, x1, y1 = box
    if selected:
        d.rounded_rectangle(box, 7, fill=D.SEL_FILL, outline=D.GOLD, width=2)
    else:
        d.rounded_rectangle(box, 7, fill=D.PANEL, outline=D.PANEL_LINE, width=1)
    cy = (y0 + y1) / 2
    d.text((x0 + 16, cy + 7), text, font=D.font(ROW_FONT, 'Semibold'), fill=D.GOLD if selected else D.TEXT2, anchor='ls')
    if value is not None:
        f = D.font(VAL_FONT, 'Semibold')
        w = f.getlength(value)
        xr = x1 - 16
        D.tri(d, xr - 5, cy, False, D.GOLD, 5)
        d.text((xr - 12, cy + 6), value, font=f, fill=D.GOLD, anchor='rs')
        D.tri(d, xr - 12 - w - 13, cy, True, D.GOLD, 5)


GREY_FILL, GREY_LINE, GREY_INK = (24, 23, 21), (40, 38, 35), (88, 83, 77)
ASPECT = 3                                      # 画幅是第 4 行


def grey_row(d, box, text, selected=False):
    """灰掉的一行（机内画幅不是 3:2 时的"画幅"）：选中时外框亮一点，没有档位"""
    d.rounded_rectangle(box, 7, fill=GREY_FILL, outline=(92, 87, 80) if selected else GREY_LINE, width=2 if selected else 1)
    x0, y0, x1, y1 = box
    d.text((x0 + 16, (y0 + y1) / 2 + 7), text, font=D.font(ROW_FONT, 'Semibold'), fill=GREY_INK, anchor='ls')
    if selected:
        d.text((x1 - 16, (y0 + y1) / 2 + 6), '不可用', font=D.font(VAL_FONT, 'Semibold'), fill=GREY_INK, anchor='rs')


def tex_page(item, level, cam32=True):
    """cam32 = False：机内画幅不是 3:2（例如 1:1），画幅那一行灰掉；选到画幅时样片区换成说明"""
    im, d = D.new_page()
    D.header(d, 2)
    for k, (name, levels, *_) in enumerate(TEX_ITEMS):
        y = ROW_Y0 + k * ROW_PITCH
        if k == ASPECT and not cam32:
            grey_row(d, (D.M, y, 304, y + ROW_H), name, k == item)
        else:
            small_row(d, (D.M, y, 304, y + ROW_H), name, k == item, levels[level] if k == item else None)
    if item == ASPECT and not cam32:
        d.rectangle((331, 75, 696, 318), fill=(22, 21, 19), outline=GREY_LINE)
        d.text((514, 190), '机内画幅不是 3:2', font=D.font(26, 'Semibold'), fill=(150, 142, 132), anchor='ms')
        d.text((514, 226), '在相机菜单里改回 3:2 后可调整', font=D.font(16, 'Regular'), fill=GREY_INK, anchor='ms')
    else:
        im.paste(tex_sample(TEX_ITEMS[item][2], level), D9.SAMPLE_XY)
        d.rectangle((331, 75, 696, 318), outline=D.PANEL_LINE)
    for k, line in enumerate(NOTES if TEX_ITEMS[item][2] == 'aspect' else NOTES[:1]):
        d.text((D.M, 360 + k * 28), line, font=D.font(NOTE_FONT if k == 0 else NOTE2_FONT, 'Medium'), fill=D.GOLD if k == 0 else D.TEXT2, anchor='ls')
    if item == ASPECT and not cam32:
        D.footer(d, [('↑↓', '选项目'), ('ADJ', '切页'), ('DISP', '返回')])
    else:
        D.footer(d, [('↑↓', '选项目'), ('←→', '换档'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def movie_page():
    """录像模式：五项灰掉，样片区灰底写"录像时不可用"（同 V9 版式，行数改五行）"""
    im, d = D.new_page()
    D.header(d, 2)
    grey_fill, grey_line, grey_ink = (24, 23, 21), (40, 38, 35), (88, 83, 77)
    for k, (name, *_) in enumerate(TEX_ITEMS):
        y = ROW_Y0 + k * ROW_PITCH
        d.rounded_rectangle((D.M, y, 304, y + ROW_H), 7, fill=grey_fill, outline=grey_line, width=1)
        d.text((D.M + 16, y + ROW_H / 2 + 7), name, font=D.font(ROW_FONT, 'Semibold'), fill=grey_ink, anchor='ls')
    d.rectangle((331, 75, 696, 318), fill=(22, 21, 19), outline=grey_line)
    d.text((514, 196), '录像时不可用', font=D.font(28, 'Semibold'), fill=(150, 142, 132), anchor='ms')
    d.text((514, 232), '这五项只在拍照时生效', font=D.font(17, 'Regular'), fill=grey_ink, anchor='ms')
    d.text((D.M, 360), '切回拍照模式后，再打开这一页就能调整。', font=D.font(NOTE_FONT, 'Medium'), fill=D.SUB, anchor='ls')
    D.footer(d, [('ADJ', '切页'), ('DISP', '返回')])
    return im


def raw_page():
    """RAW / RAW+JPEG：五项灰掉，样片区写"仅在 JPEG 模式下可用"（机主 2026-11-28：和录像时一样换成提示页）"""
    im, d = D.new_page()
    D.header(d, 2)
    for k, (name, *_) in enumerate(TEX_ITEMS):
        y = ROW_Y0 + k * ROW_PITCH
        d.rounded_rectangle((D.M, y, 304, y + ROW_H), 7, fill=GREY_FILL, outline=GREY_LINE, width=1)
        d.text((D.M + 16, y + ROW_H / 2 + 7), name, font=D.font(ROW_FONT, 'Semibold'), fill=GREY_INK, anchor='ls')
    d.rectangle((331, 75, 696, 318), fill=(22, 21, 19), outline=GREY_LINE)
    d.text((514, 196), '仅在 JPEG 模式下可用', font=D.font(28, 'Semibold'), fill=(150, 142, 132), anchor='ms')
    d.text((514, 232), 'RAW / RAW+JPEG 时这五项不生效', font=D.font(17, 'Regular'), fill=GREY_INK, anchor='ms')
    d.text((D.M, 360), '在相机菜单里把文件格式改成 JPEG 后，就能调整。', font=D.font(NOTE_FONT, 'Medium'), fill=D.SUB, anchor='ls')
    D.footer(d, [('ADJ', '切页'), ('DISP', '返回')])
    return im


def preview_grey():
    """机内画幅 1:1 时：选到别的项（画幅那行灰）、选到画幅（样片区换说明、←→ 不换档）"""
    shots = [tex_page(0, 2, cam32=False), tex_page(ASPECT, 0, cam32=False)]
    sheet = Image.new('RGB', (1450, 480), (10, 10, 10))
    for i, p in enumerate(shots):
        sheet.paste(p, (i * 730, 0))
    out = PREV / '质感页_机内1比1画幅变灰.png'
    sheet.save(out)
    return out


def preview_tex():
    """质感页新版式样图：暗角三档 + 颗粒 + 画幅 + 录像灰页"""
    shots = [tex_page(4, 1), tex_page(4, 3), tex_page(0, 2), tex_page(3, 1), movie_page()]
    sheet = Image.new('RGB', (1450, 3 * 490 - 10), (10, 10, 10))
    for i, p in enumerate(shots):
        r, c = divmod(i, 2)
        sheet.paste(p, (c * 730, r * 490))
    out = PREV / '质感页五行样图.png'
    sheet.save(out)
    return out


OUT = LAB / 'work/pages720/v11'
SRC10 = LAB / 'work/pages720/v10'


def card_pages():
    """V11 整套卡上页面 → work/pages720/v11（png + blocks.json）：
    胶片页、关于页照搬 V10（tools/design_v10.py 的输出，不重画）；质感页换成五行（S01–S05）、录像灰页 S0VA 重画；机内画幅不是 3:2 的灰显页 S11–S15（16 张）。"""
    import json
    import shutil
    OUT.mkdir(parents=True, exist_ok=True)
    for f in OUT.glob('*.png'):
        f.unlink()
    blocks = json.loads((SRC10 / 'blocks.json').read_text())
    blocks = {k: v for k, v in blocks.items() if not k.startswith('S0')}
    for name in blocks:
        shutil.copy(SRC10 / f'{name}.png', OUT / f'{name}.png')
    for i, (_, levels, *_) in enumerate(TEX_ITEMS):
        for lv in range(len(levels)):
            name = f'S0{i + 1}{chr(65 + lv)}'
            tex_page(i, lv).save(OUT / f'{name}.png')
            blocks[name] = [list(D9.SAMPLE_BOX)]
    for i, (_, levels, *_) in enumerate(TEX_ITEMS):      # 机内画幅不是 3:2：画幅一行灰（S1<项目><档位>）；选到画幅只一页 S14A
        for lv in range(1 if i == ASPECT else len(levels)):
            name = f'S1{i + 1}{chr(65 + lv)}'
            tex_page(i, lv, cam32=False).save(OUT / f'{name}.png')
            blocks[name] = [] if i == ASPECT else [list(D9.SAMPLE_BOX)]
    movie_page().save(OUT / 'S0VA.png')
    blocks['S0VA'] = []
    raw_page().save(OUT / 'S0RA.png')
    blocks['S0RA'] = []
    (OUT / 'blocks.json').write_text(json.dumps(blocks, indent=0))
    return len(blocks)


def main():
    PREV.mkdir(parents=True, exist_ok=True)
    if '--pages' in sys.argv:
        print(card_pages(), "页 →", OUT)
        return
    if '--tex' in sys.argv:
        print(preview_tex())
        print(preview_grey())
        raw_page().save(PREV / '质感页_RAW提示.png')
        print(PREV / '质感页_RAW提示.png')
        return
    item = [k for k, it in enumerate(D10.TEX_ITEMS) if it[2] == 'stamp'][0]
    n = len(D10.TEX_ITEMS[item][1])
    pages = [D10.tex_page(item, lv) for lv in range(n)]
    sheet = Image.new('RGB', (720, n * 490 - 10), (10, 10, 10))
    for i, p in enumerate(pages):
        sheet.paste(p, (0, i * 490))
    out = PREV / '质感页时间戳样片.png'
    sheet.save(out)
    print(out)


if __name__ == '__main__':
    main()
