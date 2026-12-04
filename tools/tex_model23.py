"""V23 出图参考模型：tools/tex_model22.py（= V22 出图）+ 照片画幅真裁切（src/tex_fx23.c）。
主图（process(..., crop=True)）的有效画面换成 16 对齐的裁切框 crop_rect；其他图照旧用 2 对齐的 active_rect。
处理完主图只编裁切框那一块（tex_run 把描述符挪过去）。表和 V22 一样（src/tex_tables23.bin = tex_tables22.bin）。
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from tex_model22 import *  # noqa: F401,F403
import tex_model22 as M22
import tex_model19 as M19
from tex_model11 import ASPECT
from tex_model19 import LAB

TABLES = LAB / 'src/tex_tables23.bin'


def tables():
    return M22.tables()


def crop_rect(w, h, a):
    """→ (x0, y0, aw, ah)，不裁 = None。同 tex_fx23.c crop_rect。"""
    if a <= 0 or a > 7 or w > 8192 or h > 8192:
        return None
    rn, rd = ASPECT[a]
    if w * rd > h * rn:
        nw = (h * rn + rd * 8) // (rd * 16) * 16
        if nw == 0 or nw >= w:
            return None
        return ((w - nw) // 2) & ~15, 0, nw, h
    nh = (w * rd + rn * 8) // (rn * 16) * 16
    if nh == 0 or nh >= h:
        return None
    return 0, ((h - nh) // 2) & ~1, w, nh


def process(Y, C, fmt, lv, t, a256, seed, tabs, info=None, work_ok=True, film=0, crop=False):
    """同 tex_model22.process；crop=True（主图）时有效画面用 crop_rect"""
    r = crop_rect(Y.shape[1], Y.shape[0], lv[3]) if crop else None
    if r is None:
        return M22.process(Y, C, fmt, lv, t, a256, seed, tabs, info=info, work_ok=work_ok, film=film)
    old = M19.active_rect
    M19.active_rect = lambda w, h, a: r
    try:
        return M22.process(Y, C, fmt, lv, t, a256, seed, tabs, info=info, work_ok=work_ok, film=film)
    finally:
        M19.active_rect = old


if __name__ == '__main__':
    for a in range(1, 8):
        print(a, ASPECT[a], crop_rect(6000, 4000, a), M19.active_rect(6000, 4000, a))
