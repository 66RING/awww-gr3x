"""把胶片页左下角的页码改成新顺序："NN / 总数"（总数 = film_order.FILMS，现在 35）。

页码区域在 640 母版和 720 版里位置相同、像素相同（插入列都在右边），所以字形一律从 GR1 母版里取，脚本可以重复运行：
  · 位置 01–30：直接用母版里本来就写着这个位置的那一页的两位数（整块原样复制，零误差）；
  · 位置 31–39：十位"3"取自位置 30 那页，个位 d 取自位置 0d 那页（两处的横向相位相同）；
  · 总数 "3d"：保留原来的"3"，个位换成母版里位置 0d 那页的个位，右移 40.625 像素
    （= 原来取十位"1"右移 50.625 再减一个字距 10；亚像素插值，相位对齐后平均误差约 5/255）。

用法：.venv/bin/python -I tools/renumber.py work/pages720/orig work/pages720/tuned
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from film_order import OLD, ORDER, FILMS

LAB = Path(__file__).resolve().parents[1]
MASTER = LAB.parent / 'GRLife-GR1-Research/work/赛博胶片机-全菜单画质/原图'
Y0, Y1, X0, X1 = 400, 432, 22, 94          # 页码框（含边框）
BG = np.array([45, 36, 25.])                # 页码框底色
SHIFT_ONES = 40.625                         # 页码个位 → 总数个位


def region(n):
    a = np.asarray(Image.open(MASTER / f'R{n:02d}A.png').convert('RGB')).astype(float)
    return a[Y0:Y1, X0:X1].copy()


def at_old(pos):
    """母版里页码写着 pos 的那一页的页码区域"""
    return region(OLD[pos - 1])


def shifted(src, s):
    out = np.empty_like(src)
    xs = np.arange(src.shape[1]) - s
    for y in range(src.shape[0]):
        for c in range(3):
            out[y, :, c] = np.interp(xs, np.arange(src.shape[1]), src[y, :, c], left=BG[c], right=BG[c])
    return out


def counter(pos):
    if pos <= 30:
        r = at_old(pos)
    else:
        assert pos < 40
        r = at_old(30)
        r[:, 14:24] = at_old(pos - 30)[:, 14:24]
    d = FILMS % 10
    assert 30 < FILMS < 40 and d
    glyph = np.tile(BG, (Y1 - Y0, X1 - X0, 1))
    glyph[:, 14:24] = at_old(d)[:, 14:24]    # 位置 0d 那页的个位
    glyph = shifted(glyph, SHIFT_ONES)
    inner = slice(6, 26)                    # 只动框内的字行，边框不动
    r[inner, 56:70] = glyph[inner, 56:70]
    return r.round().astype(np.uint8)


def patch(folder):
    folder = Path(folder)
    for pos, n in enumerate(ORDER, 1):
        path = folder / f'R{n:02d}A.png'
        a = np.asarray(Image.open(path).convert('RGB')).copy()
        a[Y0:Y1, X0:X1] = counter(pos)
        Image.fromarray(a).save(path)
    print(folder, f'改了 {FILMS} 页的页码')


if __name__ == '__main__':
    for f in sys.argv[1:]:
        patch(f)
