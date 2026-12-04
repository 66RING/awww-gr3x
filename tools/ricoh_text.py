"""理光几卷统一写法（在 ricoh_label.py 之后跑一次，原地修改 orig 版）：

桶身：电影黄、电影绿上的小号 RICOH 换成和正片、负片完全一样的那个 RICOH（从正片页取字形，同位置盖上）。
右侧文字：
  · 理光负片：IIIx 机内就有负片，和正片一样写"机内效果 · Negative Film"，说明改成"理光本身的负片效果。"；
    整块右侧文字用正片页的版式重排（原来两行说明，行距和正片不一样）。
  · 电影黄 / 电影绿：抬头去掉"· GR IV"，副标题改成"近似预设 · Cinema Yellow / Cinema Green"。

用法：.venv/bin/python -I tools/ricoh_text.py work/pages720/orig
之后 make_r31、tune_canister（理光 5 页）、renumber 依次重跑。
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from make_r31 import PAGE_BG, ink_top_left, line, text_color
from ricoh_label import background, text_mask

RICOH_SRC = (186, 196, 240, 221)     # 正片页上（ricoh_label 挪过之后）RICOH 所在
SMALL_RICOH = (190, 196, 232, 213)   # 电影黄绿上的小号 RICOH
PANEL = (470, 96, 716, 340)
LIFT = -4          # 右侧文字块（不含右下角圆章）


def load(folder, n):
    return np.asarray(Image.open(folder / f'R{n:02d}A.png').convert('RGB'))


def ricoh_glyph(src):
    x0, y0, x1, y1 = RICOH_SRC
    reg = src[y0:y1, x0:x1].astype(float)
    m, core = text_mask(reg)
    bg = background(reg, m)
    ink = np.percentile(reg[core], 95, axis=0)
    alpha = np.clip(((reg - bg) / np.maximum(ink - bg, 1)).mean(2), 0, 1) * m
    return alpha, ink


def swap_ricoh(a, alpha, ink):
    a = a.astype(float)
    x0, y0, x1, y1 = SMALL_RICOH
    reg = a[y0:y1, x0:x1]
    m, _ = text_mask(reg)
    a[y0:y1, x0:x1] = background(reg, m)
    x0, y0, x1, y1 = RICOH_SRC
    y0, y1 = y0 + LIFT, y1 + LIFT              # 下面紧挨着 CINEMA，往上提一点
    tgt = a[y0:y1, x0:x1]
    a[y0:y1, x0:x1] = tgt * (1 - alpha[..., None]) + ink * alpha[..., None]
    return a.round().clip(0, 255).astype(np.uint8)


def ink_runs(a, box, thr=60):
    """box 里有字的列分成一段段（返回 [(x0, x1), ...]），用来找"Ricoh"后面的"· GR IV"从哪开始"""
    x0, y0, x1, y1 = box
    cols = (np.abs(a[y0:y1, x0:x1].astype(float) - PAGE_BG).max(2) > thr).any(0)
    runs, start = [], None
    for i, c in enumerate(list(cols) + [False]):
        if c and start is None:
            start = i
        if not c and start is not None:
            runs.append((x0 + start, x0 + i))
            start = None
    return runs


def find_line(a, y_from, y_to, x0=488, x1=712, thr=60):
    """从上往下找右侧第 k 行字：返回每一行的 (y0, y1)"""
    rows = (np.abs(a[y_from:y_to, x0:x1].astype(float) - PAGE_BG).max(2) > thr).any(1)
    out, start = [], None
    for i, r in enumerate(list(rows) + [False]):
        if r and start is None:
            start = i
        if not r and start is not None:
            out.append((y_from + start, y_from + i))
            start = None
    return out


def cinema_text(a, english):
    a = a.copy()
    lines = find_line(a, 90, 340)
    head, title, sub = lines[0], lines[1], lines[2]
    # 抬头："— 理光 Ricoh · GR IV" → 抹掉 Ricoh 之后的部分（字间空隙 ≥ 6 像素处断开）
    runs = ink_runs(a, (488, head[0] - 1, 712, head[1] + 1))
    gaps = [(runs[i][1], runs[i + 1][0]) for i in range(len(runs) - 1)]
    cut = next(g0 for g0, g1 in gaps if g1 - g0 >= 6 and g0 > 560)
    a[head[0] - 3:head[1] + 3, cut + 1:712] = PAGE_BG.astype(np.uint8)
    # 副标题整行重写
    box = (488, sub[0] - 4, 712, sub[1] + 4)
    left, top = ink_top_left(a, box)
    a = line(a, box, 'Regular', 15, left, top, text_color(a, box), .15, f'近似预设  ·  {english}')
    return a


def negative_text(a, r01):
    """右侧整块换成正片页的版式，再改成负片的字"""
    a = a.copy()
    x0, y0, x1, y1 = PANEL
    a[y0:y1, x0:x1] = r01[y0:y1, x0:x1]
    rows = {
        'title': ((488, 164, 660, 206), 'Semibold', 29, .25, '理光负片'),
        'sub': ((488, 206, 705, 232), 'Regular', 15, .15, '机内效果  ·  Negative Film'),
        'desc': ((488, 250, 705, 278), 'Semibold', 16, .25, '理光本身的负片效果。'),
        'suit': ((528, 282, 705, 308), 'Medium', 15, .2, '日常纪实、复古色调'),
    }
    for box, face, size, bold, text in rows.values():
        left, top = ink_top_left(a, box)
        a = line(a, box, face, size, left, top, text_color(a, box), bold, text)
    return a


def patch(folder):
    folder = Path(folder)
    r01 = load(folder, 1)
    alpha, ink = ricoh_glyph(r01)
    for n, english in ((29, 'Cinema Yellow'), (30, 'Cinema Green')):
        a = swap_ricoh(load(folder, n), alpha, ink)
        a = cinema_text(a, english)
        Image.fromarray(a).save(folder / f'R{n:02d}A.png')
    Image.fromarray(negative_text(load(folder, 2), r01)).save(folder / 'R02A.png')
    print(folder, '改了 R02A、R29A、R30A')


if __name__ == '__main__':
    for f in sys.argv[1:]:
        patch(f)
