"""胶片桶图（胶片页左侧 365x322 的图框）色彩优化，只动图框，不动文字和界面。

针对的问题：GR1 的屏幕是 RGBW（白色子像素增亮），这套图在 GR1 上看着刚好；
IIIx 是普通 RGB 屏，同一张图会显得偏暗、标签发闷，背景的棕色也更明显。
处理（CIELAB 空间）：
  1. 中间调提亮：L' = 100 * (L/100) ** GAMMA，高光基本不动；
  2. 标签色恢复：彩度高于 ~20 的颜色（柯达黄、富士绿、正片红等）彩度提高；
  3. 背景去棕：低彩度、偏暗的背景彩度降低一部分，桶身金属更干净；
  4. 轻微锐化亮度通道，让桶身小字更清楚。
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

sys.path.insert(0, str(Path(__file__).resolve().parent))   # 用 python -I 运行时也能找到 colorlab
from colorlab import to_lab, to_rgb

PAGE_BG = np.array([16, 16, 15])
ART = (8, 76, 373, 398)          # 640 母版和 720 版里图框位置相同（插入列都在图框右边）


def smooth(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0, 1)
    return t * t * (3 - 2 * t)


def tune(rgb, gamma=.84, label=.28, debrown=.35, sharpen=.45):
    lab = to_lab(rgb)
    L, a, b = lab[..., 0], lab[..., 1], lab[..., 2]
    C = np.hypot(a, b)
    L2 = 100 * (np.clip(L, 0, 100) / 100) ** gamma
    k = 1 + label * smooth(18, 32, C) * (1 - smooth(70, 95, C))
    k *= 1 - debrown * (1 - smooth(14, 26, C)) * (1 - smooth(40, 60, L))
    if sharpen:
        l8 = Image.fromarray(np.clip(L2 * 2.55, 0, 255).astype(np.uint8))
        blur = np.asarray(l8.filter(ImageFilter.GaussianBlur(1.2))).astype(float) / 2.55
        L2 = L2 + sharpen * (L2 - blur)
    out = np.stack([np.clip(L2, 0, 100), a * k, b * k], -1)
    return to_rgb(out)


def tune_page(page, **kw):
    """只处理图框内的像素；页面底色 (16,16,15) 保持原样，免得图框外被提亮出一圈边。"""
    x0, y0, x1, y1 = ART
    out = page.copy()
    src = page[y0:y1, x0:x1]
    keep = np.abs(src.astype(int) - PAGE_BG).max(axis=2) <= 2
    tuned = tune(src, **kw)
    tuned[keep] = src[keep]
    out[y0:y1, x0:x1] = tuned
    return out


if __name__ == '__main__':
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    dst.mkdir(parents=True, exist_ok=True)
    for p in sorted(src.glob('*.png')):
        a = np.asarray(Image.open(p).convert('RGB'))
        if p.stem.startswith('R'):
            a = tune_page(a)
        Image.fromarray(a).save(dst / p.name)
    print('done')
