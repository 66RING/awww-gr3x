"""V8：V49 新增的 17 卷（IIIx 36–52）的桶图底页 work/pages720/v8_src/RnnA.png（只有左边桶区有用）。

做法和 tools/make_new_films.py（32–35 卷）一样：在旧胶片页的桶区里，从后往前把远桶、近桶、主桶整只换掉
（位置 / 倾角 / 亮度 / 灰度和 canister_patch.py 一样，颜色按各桶位的校准量），再过 tune_canister（IIIx 屏幕调色）。
  · 底页：黑白卷用 R18A（TRI-X），彩色卷用 R04A（Superia 400）；
  · 桶图：work/canister_v49/{V49 编号 - 1}.png（634x649，tools/render_v49_canisters.py 用和 GR1 V49 同一套 3D 场景重渲，
    只把桶标重新排版：V49 原图 v12-expansion-art 里品牌字压在 AWWW 花纹带下的黑边里、浅底白字看不清）；
  · 近桶 / 远桶：同一组（彩色 / 黑白）里按显示顺序往后数的两卷（只在新卷里循环）。
之后 tools/canister_art_v8.py 放大、压平背景、重画框；tools/design_v8.py 排版；make_film_icons --v8 从同一张底页裁桶做图标。
用法：.venv/bin/python -I tools/make_v49_films.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import canister_patch as C
from build_awww import LAB
from film_order import V49, ORDER8, MONO8
from make_new_films import CAL
from tune_canister import tune_page

ORIG = LAB / 'work/pages720/orig'
OUT = LAB / 'work/pages720/v8_src'
ART = LAB / 'work/canister_v49'


def sprite_of(n):
    return C.sprite(ART / f'{V49[n] - 1}.png')


def neighbours(n):
    group = [m for m in ORDER8 if m in V49 and (m in MONO8) == (n in MONO8)]
    i = group.index(n)
    return group[(i + 1) % len(group)], group[(i + 2) % len(group)]


def base_of(n):
    """底页：黑白卷 R18A（TRI-X），彩色卷 R04A（Superia 400）。"""
    return 18 if n in MONO8 else 4


def build(n):
    base = base_of(n)
    near, rear = neighbours(n)
    page = np.asarray(Image.open(ORIG / f'R{base:02d}A.png').convert('RGB'), float)
    x0, y0, x1, y1 = C.WINDOW
    win = page[y0:y1, x0:x1].copy()
    for off, film in ((2, rear), (1, near), (0, n)):
        h, tilt, light, sat = C.SLOTS[off]
        d = C.draw(C.css_filter(sprite_of(film), light, sat), off, C.FIXED_T[off], 2)
        k, b = CAL[off]
        a = np.clip(d[..., 3:], 0, 1)
        rgb = np.clip(d[..., :3] * k + b * a, 0, 255)
        win = rgb + win * (1 - a)
    page[y0:y1, x0:x1] = win
    out = tune_page(page.round().astype(np.uint8))
    Image.fromarray(np.asarray(out).astype(np.uint8)).save(OUT / f'R{n:02d}A.png')
    return base, near, rear


def build_trix():
    """第 18 卷 TRI-X 400：原页 R18A 只换主桶（重排后的金标 TRI-X，work/canister_v49/17.png），近桶 / 远桶照旧。"""
    page = np.asarray(Image.open(ORIG / 'R18A.png').convert('RGB'), float)
    x0, y0, x1, y1 = C.WINDOW
    win = page[y0:y1, x0:x1].copy()
    h, tilt, light, sat = C.SLOTS[0]
    d = C.draw(C.css_filter(C.sprite(ART / '17.png'), light, sat), 0, C.FIXED_T[0], 2)
    k, b = CAL[0]
    a = np.clip(d[..., 3:], 0, 1)
    win = np.clip(d[..., :3] * k + b * a, 0, 255) + win * (1 - a)
    page[y0:y1, x0:x1] = win
    out = tune_page(page.round().astype(np.uint8))
    Image.fromarray(np.asarray(out).astype(np.uint8)).save(OUT / 'R18A.png')


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    build_trix()
    print('R18A ← 原页只换主桶（work/canister_v49/17.png）')
    for n in sorted(V49):
        base, near, rear = build(n)
        print(f'R{n:02d}A ← 底页 R{base:02d}A，主桶 V49 第 {V49[n]} 卷，近桶 {near}，远桶 {rear}')
