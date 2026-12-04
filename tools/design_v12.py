"""V12 页面（在 V11 版式 tools/design_v11.py 上加，V11 那份不动）。
  · 录像模式质感页 S24A–S24H（8 档画幅各一张）：只有"画幅"一行能调（机主："单独把画幅比例开启，其它灰色"），其余四行灰；
    样片区 = 16:9 样片按录像裁切尺寸压黑边（和相机录出来的画面一致：3:2、16:9 = 原机不裁）；V11 的录像灰页 S0VA 不再用。
  · 其余页面照搬 V11（work/pages720/v11 的 png，不重画）。
  · 一卷 36 张（reports/v11-plan.md 22.8）：质感页加第 6 行「一卷 36 张」开关（关 / 开），六行放进原来五行的高度
    （行高 38→36、行距 49→45）；选到这一行时右边样片区换成介绍；关开关时卷拍了一半 → 确认页 S06C；
    胶片页上卷拍了一半换别的卷 → 提示页 M01A。所有质感页（S0x、S1x、S24x、S0RA）都重画成六行。
用法：.venv/bin/python -I tools/design_v12.py          → work/v12/质感页_录像画幅.png（8 档预览）
      .venv/bin/python -I tools/design_v12.py --roll   → work/v12/一卷36张/质感页与提示页.png
      .venv/bin/python -I tools/design_v12.py --pages  → work/pages720/v12（整套卡上页面 png，再跑 tools/make_pages12.py）
"""
import json
import shutil
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v11 as D11
import design_v9 as D9
import design_v8 as D
from build_awww import LAB

PREV = LAB / 'work/v12'
OUT = LAB / 'work/pages720/v12'
SRC11 = LAB / 'work/pages720/v11'
ASPECT = D11.ASPECT
ROW_Y0, ROW_PITCH, ROW_H = 78, 45, 36           # V12：六行（V11 五行是 78 / 49 / 38）
NOTE_Y = 370
ROLL_ROW = ('一卷 36 张', ['关', '开'])
ITEMS6 = [(n, lv) for n, lv, *_ in D11.TEX_ITEMS] + [ROLL_ROW]
ROLL = len(ITEMS6) - 1
ROLL_INTRO = ['像胶片机一样，一卷拍 36 张', '在胶片页按 OK 上卷，从第 1 张开始', '每拍一张，右拨 ADJ 过片',
              '拍满前不能回放，也进不了相机菜单', '没拍满不能换卷；关掉开关 = 本卷作废']
MOV = {0: None, 1: (1440, 1080), 2: (1080, 1080), 3: (1920, 816), 4: None, 5: (864, 1080), 6: (924, 1080), 7: (1920, 708)}
NOTES = ['录像时只有画幅可调，其余几项只在拍照时生效。', '3:2、16:9 = 原机 16:9 不裁；其他比例从 16:9 中间裁。']


def movie_sample(level):
    """16:9 样片（宽 = 样片框宽）放进样片框正中，按录像裁切尺寸压黑边；框里 16:9 以外的地方是深灰底"""
    W, Hh = D9.SAMPLE
    h = round(W * 9 / 16)
    src = Image.fromarray(D9.src_img('aspect', (1920, 1080))).resize((W, h), Image.LANCZOS)
    a = np.asarray(src).copy()
    dims = MOV[level]
    if dims:
        w, hh = dims
        kw, kh = round(w * W / 1920), round(hh * h / 1080)
        x0, y0 = (W - kw) // 2, (h - kh) // 2
        m = np.zeros(a.shape[:2], bool)
        m[y0:y0 + kh, x0:x0 + kw] = True
        a[~m] = 0
    box = Image.new('RGB', (W, Hh), (22, 21, 19))
    box.paste(Image.fromarray(a), (0, (Hh - h) // 2))
    return box, dims


def row_box(k):
    y = ROW_Y0 + k * ROW_PITCH
    return (D.M, y, 304, y + ROW_H)


def notes(d, lines, y=None):
    for k, line in enumerate(lines):
        d.text((D.M, (y or NOTE_Y) + k * 28), line, font=D.font(D11.NOTE_FONT if k == 0 else D11.NOTE2_FONT, 'Medium'),
               fill=D.GOLD if k == 0 else D.TEXT2, anchor='ls')


def intro_panel(d, lines, title=None):
    d.rectangle((331, 75, 696, 318), fill=(22, 21, 19), outline=D.PANEL_LINE)
    y = 112
    if title:
        d.text((350, y), title, font=D.font(24, 'Semibold'), fill=D.GOLD, anchor='ls')
        y += 44
    for k, line in enumerate(lines):
        if k == 0 and not title:
            d.text((350, y), line, font=D.font(19, 'Semibold'), fill=D.INK, anchor='ls')
            y += 42
            continue
        d.ellipse((350, y - 9, 356, y - 3), fill=D.GOLD)
        d.text((366, y), line, font=D.font(16, 'Medium'), fill=D.TEXT2, anchor='ls')
        y += 36


def tex_page6(item, level, cam32=True):
    """V12 六行质感页（版式同 design_v11.tex_page，行距收紧）。item = ROLL：右边是一卷 36 张的介绍"""
    im, d = D.new_page()
    D.header(d, 2)
    for k, (name, levels) in enumerate(ITEMS6):
        if k == ASPECT and not cam32:
            D11.grey_row(d, row_box(k), name, k == item)
        else:
            D11.small_row(d, row_box(k), name, k == item, levels[level] if k == item else None)
    if item == ROLL:
        intro_panel(d, ROLL_INTRO)
        notes(d, ['注意：开关打开后，在胶片页按 OK 上卷。'])
    elif item == ASPECT and not cam32:
        d.rectangle((331, 75, 696, 318), fill=(22, 21, 19), outline=D11.GREY_LINE)
        d.text((514, 190), '机内画幅不是 3:2', font=D.font(26, 'Semibold'), fill=(150, 142, 132), anchor='ms')
        d.text((514, 226), '在相机菜单里改回 3:2 后可调整', font=D.font(16, 'Regular'), fill=D11.GREY_INK, anchor='ms')
        notes(d, D11.NOTES)
    else:
        im.paste(D11.tex_sample(D11.TEX_ITEMS[item][2], level), D9.SAMPLE_XY)
        d.rectangle((331, 75, 696, 318), outline=D.PANEL_LINE)
        notes(d, D11.NOTES if D11.TEX_ITEMS[item][2] == 'aspect' else D11.NOTES[:1])
    if item == ASPECT and not cam32:
        D.footer(d, [('↑↓', '选项目'), ('ADJ', '切页'), ('DISP', '返回')])
    elif item == ROLL:
        D.footer(d, [('↑↓', '选项目'), ('←→', '开 / 关'), ('ADJ', '切页'), ('DISP', '返回')])
    else:
        D.footer(d, [('↑↓', '选项目'), ('←→', '换档'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def grey_tex_page(big, small):
    """RAW / RAW+JPEG 提示页：六行全灰，样片区写提示"""
    im, d = D.new_page()
    D.header(d, 2)
    for k, (name, _) in enumerate(ITEMS6):
        D11.grey_row(d, row_box(k), name)
    d.rectangle((331, 75, 696, 318), fill=(22, 21, 19), outline=D11.GREY_LINE)
    d.text((514, 196), big, font=D.font(28, 'Semibold'), fill=(150, 142, 132), anchor='ms')
    d.text((514, 232), small, font=D.font(17, 'Regular'), fill=D11.GREY_INK, anchor='ms')
    return im, d


def raw_page6():
    im, d = grey_tex_page('仅在 JPEG 模式下可用', 'RAW / RAW+JPEG 时这几项不能调')
    d.text((D.M, NOTE_Y), '在相机菜单里把文件格式改成 JPEG 后，就能调整。', font=D.font(D11.NOTE_FONT, 'Medium'), fill=D.SUB, anchor='ls')
    D.footer(d, [('ADJ', '切页'), ('DISP', '返回')])
    return im


def roll_off_page():
    """S06C：卷拍了一半时关开关的确认页"""
    im, d = D.new_page()
    D.header(d, 2)
    for k, (name, levels) in enumerate(ITEMS6):
        D11.small_row(d, row_box(k), name, k == ROLL, levels[1] if k == ROLL else None)
    d.rectangle((331, 75, 696, 318), fill=(30, 22, 18), outline=(150, 70, 52), width=2)
    d.text((514, 150), '关闭一卷 36 张？', font=D.font(26, 'Semibold'), fill=D.INK, anchor='ms')
    d.text((514, 196), '这一卷还没拍完', font=D.font(18, 'Medium'), fill=D.TEXT2, anchor='ms')
    d.text((514, 226), '关闭后本卷进度将作废', font=D.font(18, 'Semibold'), fill=(236, 120, 96), anchor='ms')
    d.text((514, 284), 'OK 确认关闭 · 其他键取消', font=D.font(16, 'Medium'), fill=D.GOLD, anchor='ms')
    notes(d, ['注意：作废后要重新在胶片页按 OK 上卷。'])
    D.footer(d, [('OK', '确认关闭'), ('←→', '取消'), ('DISP', '返回')])
    return im


def roll_busy_page():
    """M01A：卷没拍完时在胶片页换别的卷"""
    im, d = D.new_page()
    D.header(d, 1)
    box = (110, 150, 610, 330)
    d.rounded_rectangle(box, 12, fill=(30, 26, 21), outline=D.GOLD, width=2)
    d.text((360, 222), '当前卷还没拍完，请拍完再换', font=D.font(26, 'Semibold'), fill=D.INK, anchor='ms')
    d.text((360, 268), '拍满 36 张后，在胶片页按 OK 上下一卷', font=D.font(17, 'Medium'), fill=D.TEXT2, anchor='ms')
    D.footer(d, [('OK', '返回胶片页'), ('DISP', '退出')])
    return im


def movie_tex_page(level):
    im, d = D.new_page()
    D.header(d, 2)
    for k, (name, levels) in enumerate(ITEMS6):
        if k == ASPECT:
            D11.small_row(d, row_box(k), name, True, levels[level])
        else:
            D11.grey_row(d, row_box(k), name)
    box, dims = movie_sample(level)
    im.paste(box, D9.SAMPLE_XY)
    d.rectangle((331, 75, 696, 318), outline=D.PANEL_LINE)
    cap = f'录像 {dims[0]}×{dims[1]}' if dims else '录像 1920×1080（不裁）'
    d.text((514, 310), cap, font=D.font(14, 'Medium'), fill=D.TEXT2, anchor='ms')
    notes(d, NOTES)
    D.footer(d, [('←→', '换档'), ('ADJ', '切页'), ('DISP', '返回')])
    return im


def preview():
    PREV.mkdir(parents=True, exist_ok=True)
    sheet = Image.new('RGB', (1450, 4 * 490 - 10), (10, 10, 10))
    for lv in range(8):
        r, c = divmod(lv, 2)
        sheet.paste(movie_tex_page(lv), (c * 730, r * 490))
    out = PREV / '质感页_录像画幅.png'
    sheet.save(out)
    return out


def card_pages():
    """整套卡上页面：胶片 / 收藏 / 关于照搬 V11；质感页全部重画成六行（S0x、S1x、S24x、S0RA）；加 S06A/B、S16A/B、S06C、M01A"""
    OUT.mkdir(parents=True, exist_ok=True)
    for f in OUT.glob('*.png'):
        f.unlink()
    blocks = json.loads((SRC11 / 'blocks.json').read_text())
    keep = {k: v for k, v in blocks.items() if not k.startswith('S')}
    for name in keep:
        shutil.copy(SRC11 / f'{name}.png', OUT / f'{name}.png')
    blocks = dict(keep)
    sample = [list(D9.SAMPLE_BOX)]
    for i, (_, levels) in enumerate(ITEMS6):
        for lv in range(len(levels)):
            name = f'S0{i + 1}{chr(65 + lv)}'
            tex_page6(i, lv).save(OUT / f'{name}.png')
            blocks[name] = [] if i == ROLL else sample
    for i, (_, levels) in enumerate(ITEMS6):           # 机内画幅不是 3:2：画幅一行灰（S1<项目><档位>）；选到画幅只一页 S14A
        for lv in range(1 if i == ASPECT else len(levels)):
            name = f'S1{i + 1}{chr(65 + lv)}'
            tex_page6(i, lv, cam32=False).save(OUT / f'{name}.png')
            blocks[name] = [] if i in (ASPECT, ROLL) else sample
    shutil.copy(SRC11 / 'S0VA.png', OUT / 'S0VA.png')    # V11 录像灰页（V12 固件不再用，卡上照旧带着）
    blocks['S0VA'] = []
    raw_page6().save(OUT / 'S0RA.png')
    blocks['S0RA'] = []
    for lv in range(8):
        name = f'S24{chr(65 + lv)}'
        movie_tex_page(lv).save(OUT / f'{name}.png')
        blocks[name] = sample
    roll_off_page().save(OUT / 'S06C.png')
    blocks['S06C'] = []
    roll_busy_page().save(OUT / 'M01A.png')
    blocks['M01A'] = []
    (OUT / 'blocks.json').write_text(json.dumps(blocks, indent=0))
    return len(blocks)


def roll_preview():
    out = PREV / '一卷36张'
    out.mkdir(parents=True, exist_ok=True)
    shots = [tex_page6(ROLL, 0), tex_page6(ROLL, 1), tex_page6(0, 2), tex_page6(ROLL, 1, cam32=False),
             roll_off_page(), roll_busy_page(), movie_tex_page(2), raw_page6()]
    sheet = Image.new('RGB', (1450, 4 * 490 - 10), (10, 10, 10))
    for i, p in enumerate(shots):
        r, c = divmod(i, 2)
        sheet.paste(p, (c * 730, r * 490))
    path = out / '质感页与提示页.png'
    sheet.save(path)
    return path


if __name__ == '__main__':
    if '--pages' in sys.argv:
        print(card_pages(), '页 →', OUT)
    elif '--roll' in sys.argv:
        print(roll_preview())
    else:
        print(preview())
