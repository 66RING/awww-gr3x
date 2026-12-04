"""理光几卷的桶身只留英文名：去掉"GR / 2013"（正片、负片）和"/ GR IV"（电影黄、电影绿），剩下的 RICOH 挪到居中。

桶身是竖直圆柱，横向有明暗渐变，所以字的底色按"同一行左右的非字像素"插值；字本身按"比底色亮多少"取出遮罩，
挪位置时把遮罩平移后用原来的字色盖回去，抗锯齿边缘保持原样。

用法：.venv/bin/python -I tools/ricoh_label.py work/pages720/orig   （原地修改 R01A、R02A、R29A、R30A；只能对没改过的页跑一次，
之后 make_r31、tune_canister、renumber 依次重跑）
"""
import sys
from pathlib import Path

import numpy as np
from numpy.lib.stride_tricks import sliding_window_view
from PIL import Image

# 页面编号: [(动作, 框 (x0, y0, x1, y1), 平移 (dx, dy))]
EDITS = {
    1: [('erase', (186, 213, 244, 233), None), ('move', (186, 190, 238, 214), (0, 7))],
    2: [('erase', (186, 213, 244, 233), None), ('move', (186, 190, 238, 214), (0, 7))],
    29: [('erase', (209, 190, 260, 213), None), ('move', (168, 198, 213, 214), (19, -2))],
    30: [('erase', (209, 190, 260, 213), None), ('move', (168, 198, 213, 214), (19, -2))],
}


def text_mask(reg):
    """比同一行附近 21 像素的中值亮 20 以上的算字（字很细，中值落在底色上）"""
    lum = reg.mean(2)
    pad = np.pad(lum, ((0, 0), (10, 10)), mode='edge')
    med = np.median(sliding_window_view(pad, 21, axis=1), axis=2)
    core = lum > med + 20
    m = lum > med + 8
    for _ in range(2):
        m = m | np.roll(m, 1, 0) | np.roll(m, -1, 0) | np.roll(m, 1, 1) | np.roll(m, -1, 1)
    return m, core


def background(reg, m):
    out = reg.copy()
    xs = np.arange(reg.shape[1])
    for r in range(reg.shape[0]):
        bad = m[r]
        if bad.any() and (~bad).sum() >= 2:
            for c in range(3):
                out[r, bad, c] = np.interp(xs[bad], xs[~bad], reg[r, ~bad, c])
    # 逐行插值会留下横向细纹；桶身竖直方向几乎不变，补过的像素再做一次竖直 7 点平均
    k = 3
    pad = np.pad(out, ((k, k), (0, 0), (0, 0)), mode='edge')
    vert = sum(pad[i:i + out.shape[0]] for i in range(2 * k + 1)) / (2 * k + 1)
    out[m] = vert[m]
    return out


def edit(a, op, box, shift):
    x0, y0, x1, y1 = box
    a = a.astype(float)
    reg = a[y0:y1, x0:x1]
    m, core = text_mask(reg)
    bg = background(reg, m)
    if op == 'move':
        ink = np.percentile(reg[core], 95, axis=0) if core.any() else np.full(3, 240.)
        alpha = np.clip(((reg - bg) / np.maximum(ink - bg, 1)).mean(2), 0, 1) * m
    a[y0:y1, x0:x1] = bg
    if op == 'move':
        dx, dy = shift
        h, w = alpha.shape
        tgt = a[y0 + dy:y0 + dy + h, x0 + dx:x0 + dx + w]
        a[y0 + dy:y0 + dy + h, x0 + dx:x0 + dx + w] = tgt * (1 - alpha[..., None]) + ink * alpha[..., None]
    return a.round().clip(0, 255).astype(np.uint8)


def patch(folder):
    folder = Path(folder)
    for n, ops in EDITS.items():
        path = folder / f'R{n:02d}A.png'
        a = np.asarray(Image.open(path).convert('RGB'))
        for op, box, shift in ops:
            a = edit(a, op, box, shift)
        Image.fromarray(a).save(path)
    print(folder, '改了', len(EDITS), '页的桶身文字')


if __name__ == '__main__':
    for f in sys.argv[1:]:
        patch(f)
