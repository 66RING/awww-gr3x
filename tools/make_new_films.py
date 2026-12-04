"""2026-11-25 补的四卷经典胶片（32 HP5 Plus 400、33 T-MAX 400、34 Acros 100 II、35 C200）的胶片页 R32A–R35A。

做法（work/pages720/orig 里，之后照常 tune_canister → renumber → make_pages）：
  · 底页：黑白三卷用 R18A（TRI-X，同是黑白负片），C200 用 R04A（Superia 400）；
  · 三个桶整只换掉，从后往前画（远桶 → 近桶 → 主桶）：位置 / 倾角 / 亮度 / 灰度和 canister_patch.py 一样，
    桶图是 tools/canister/render_reels.py 渲染的新桶（work/canister_new/），其余卷用 GR1 的 named-cartridges；
    颜色按 canister_patch 在各页实测的校准量（主桶 ×0.985、近桶 ×0.975、远桶 ×0.94，各加约 1）；
  · 近桶 / 远桶：黑白三卷在黑白组里循环（HP5 → T-MAX、Acros；T-MAX → Acros、TRI-X；Acros → TRI-X、HP5），
    C200 用显示顺序里后面两卷（Pro 400H、Superia 400）；
  · 右侧文字栏整栏重写（tools/info_text.py），说明文字是本项目自己写的。
用法：.venv/bin/python -I tools/make_new_films.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import canister_patch as C
import info_text as T
from build_awww import LAB

ORIG = LAB / 'work/pages720/orig'
NEW = {
    32: dict(base=18, near=33, rear=34, brand='伊尔福 Ilford', title='HP5 Plus 400', kind='黑白负片',
             character='影调柔和，宽容度大，\n颗粒感明显。', subjects='街头纪实、阴天人文'),
    33: dict(base=18, near=34, rear=18, brand='柯达 Kodak', title='T-MAX 400', kind='黑白负片',
             character='颗粒细腻，灰阶干净，\n细节锐利。', subjects='建筑、人像、风光'),
    34: dict(base=18, near=18, rear=32, brand='富士 Fujifilm', title='Acros 100 II', kind='黑白负片',
             character='灰阶细腻，暗部深沉，\n天空容易压暗。', subjects='风光、静物、长曝光'),
    35: dict(base=4, near=9, rear=4, brand='富士 Fujifilm', title='Fujicolor C200', kind='彩色负片',
             character='色调清爽偏青绿，\n肤色干净，有日常感。', subjects='日常随拍、旅行'),
}
CAL = {0: (.985, 1.0), 1: (.975, .7), 2: (.94, 1.1)}       # 每个桶位：颜色 ×k + b


def sprite_of(n):
    if n == 18:
        return C.trix_sprite()
    p = C.NEW / f'{n - 1}.webp'
    return C.sprite(p if p.exists() else C.GR1 / f'{n - 1}.webp')


def build(n, spec):
    page = np.asarray(Image.open(ORIG / f'R{spec["base"]:02d}A.png').convert('RGB'), float)
    x0, y0, x1, y1 = C.WINDOW
    win = page[y0:y1, x0:x1].copy()
    for off, film in ((2, spec['rear']), (1, spec['near']), (0, n)):
        h, tilt, light, sat = C.SLOTS[off]
        d = C.draw(C.css_filter(sprite_of(film), light, sat), off, C.FIXED_T[off], 2)
        k, b = CAL[off]
        a = np.clip(d[..., 3:], 0, 1)
        rgb = np.clip(d[..., :3] * k + b * a, 0, 255)          # 预乘：校准偏移也乘透明度
        win = rgb + win * (1 - a)
    page[y0:y1, x0:x1] = win
    out = T.draw(page.round().astype(np.uint8), spec['brand'], spec['title'], spec['kind'],
                 spec['character'], spec['subjects'])
    Image.fromarray(out).save(ORIG / f'R{n:02d}A.png')


if __name__ == '__main__':
    for n, spec in NEW.items():
        build(n, spec)
        print(f'R{n:02d}A ← 底页 R{spec["base"]:02d}A，{spec["title"]}')
