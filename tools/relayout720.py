"""把 GR1 AWWW 的 640x480 全彩母版重排成 GR IIIx 的 720x480。

做法：每页横向分成几段（标题栏 / 正文 / 底栏），每段只在"整列都是同一种颜色"
的空白处复制列，补出 80 列宽度。文字、图片、线条都不缩放、不拉伸。
插入位置按页面组（胶片 R / 质感 S / 关于 A）手工指定，见 LAYOUT；翻页时版式不跳动。

用法：.venv/bin/python -I tools/relayout720.py <母版目录> <输出目录>
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

W0, W1, H = 640, 720, 480

# 每组页面：[(段起, 段止, [(插入列, 补几列), ...]), ...]，每段合计 80 列。
# 插入列必须在该段"所有页面都是整列同色"的位置上，脚本会逐页核对。
LAYOUT = {
    # 胶片页：标题栏补在最右；正文在胶片图和分隔线之间、分隔线和文字之间各补 40，
    #         文字栏和角标整体右移，右边距不变；底栏四个提示均匀拉开。
    'R': [(0, 60, [(600, 80)]),
          (60, 440, [(383, 40), (403, 40)]),
          (440, 480, [(156, 27), (330, 27), (497, 26)])],
    # 质感页：左侧选项按钮加宽 80（按钮内文字和档位之间），样片整体右移；
    #         说明文字下方的角标右移 80。
    'S': [(0, 60, [(600, 80)]),
          (60, 341, [(121, 80)]),
          (341, 440, [(488, 80)]),
          (440, 480, [(157, 27), (335, 27), (502, 26)])],
    # 关于页：左侧按钮和右侧信息框各加宽 40；底栏三个提示拉开。
    'A': [(0, 60, [(600, 80)]),
          (60, 440, [(138, 40), (610, 40)]),
          (440, 480, [(198, 40), (455, 40)])],
}


def load(path):
    return np.asarray(Image.open(path).convert('RGB')).astype(np.int16)


def check(pages, y0, y1, inserts):
    assert sum(n for _, n in inserts) == W1 - W0
    for a in pages:
        band = a[y0:y1]
        for x, _ in inserts:
            if np.abs(band[:, x] - band[:, x - 1]).max() > 1:
                raise SystemExit(f'{y0}-{y1} 第 {x} 列不是空白列，不能插入')


def widen(a, layout):
    out = np.empty((H, W1, 3), np.uint8)
    for y0, y1, inserts in layout:
        rep = np.zeros(W0, int)
        for x, n in inserts:
            rep[x] += n
        idx = np.repeat(np.arange(W0), 1 + rep)
        out[y0:y1] = a[y0:y1][:, idx]
    return out


def main(src, dst):
    src, dst = Path(src), Path(dst)
    dst.mkdir(parents=True, exist_ok=True)
    groups = {}
    for p in sorted(src.glob('*.png')):
        if p.stem[:1] in 'RSA' and len(p.stem) == 4:
            groups.setdefault(p.stem[0], []).append(p)
    for g, paths in groups.items():
        arrays = [load(p) for p in paths]
        for y0, y1, inserts in LAYOUT[g]:
            check(arrays, y0, y1, inserts)
        for p, a in zip(paths, arrays):
            Image.fromarray(widen(a, LAYOUT[g])).save(dst / p.name)
        print(g, len(paths), '页 OK')


if __name__ == '__main__':
    main(*sys.argv[1:3])
