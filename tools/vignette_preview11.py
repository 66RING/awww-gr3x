"""V11 暗角三档预览（只出图，不改固件）：同一张样片 × 画幅 3:2 / 1:1 / 2.35:1 / 4:5 / 16:9 × 关 / 弱 / 中 / 强。
暗角按"裁切后画面"算：中心在裁切框中心，半径按裁切框半对角线归一，所以每种画幅四角都一样暗、过渡一样柔；框外仍是黑边。
固件做法（打算）：Y 乘增益、CbCr 向 128 同比例收（不偏色），增益按 r² 查 256 项表，每像素一次查表一次乘法。
用法：.venv/bin/python -I tools/vignette_preview11.py   输出 work/v11/暗角预览.png
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from tex_preview import FONT, FACES
SRC = LAB.parent / 'GR1-LUT-Firmware-Study/visuals/v12-texture-artwork/monochrome-samples/grain.png'   # V49 颗粒样片：四角大多不黑，看得出暗角

OUT = LAB / 'work/v11/暗角预览.png'
LEVELS = [('关', 0.0), ('弱', 0.22), ('中', 0.38), ('强', 0.55)]     # 四角亮度降低的比例（约 -0.35 / -0.7 / -1.15 EV）
ASPECTS = [('3:2', 3, 2), ('16:9', 16, 9), ('2.35:1', 2.35, 1), ('1:1', 1, 1), ('4:5', 4, 5)]
TW, TH = 450, 300


def crop_rect(w, h, a, b):
    if a / b >= w / h:
        cw, ch = w, round(w * b / a)
    else:
        cw, ch = round(h * a / b), h
    return (w - cw) // 2, (h - ch) // 2, cw, ch


def gain_curve(s):
    """r：0 中心 … 1 角。中间大片不动，往外按 smoothstep 平滑压暗，角上 1 - s"""
    r = np.linspace(0, 1, 256)
    t = np.clip((r - 0.35) / 0.65, 0, 1)
    return 1 - s * (t * t * (3 - 2 * t)) ** 1.15


def apply(rgb, rect, s):
    out = rgb.astype(np.float64)
    h, w = rgb.shape[:2]
    x0, y0, cw, ch = rect
    if s > 0:
        ys, xs = np.mgrid[0:h, 0:w]
        dx = (xs + 0.5 - (x0 + cw / 2)) / (cw / 2)
        dy = (ys + 0.5 - (y0 + ch / 2)) / (ch / 2)
        r = np.clip(np.sqrt((dx * dx + dy * dy) / 2), 0, 1)
        g = np.interp(r, np.linspace(0, 1, 256), gain_curve(s))
        Y = 0.299 * out[..., 0] + 0.587 * out[..., 1] + 0.114 * out[..., 2]
        out = Y[..., None] * g[..., None] + (out - Y[..., None]) * g[..., None]
    m = np.zeros((h, w), bool)
    m[y0:y0 + ch, x0:x0 + cw] = True
    out[~m] = 0
    return np.clip(out, 0, 255).astype(np.uint8)


def main():
    with Image.open(SRC) as im:
        base = np.asarray(im.convert('RGB').resize((TW, TH), Image.LANCZOS))
    font = ImageFont.truetype(FONT, 22, index=FACES['Medium'])
    pad, top, left = 12, 44, 60
    sheet = Image.new('RGB', (left + len(ASPECTS) * (TW + pad), top + len(LEVELS) * (TH + pad)), (24, 24, 24))
    d = ImageDraw.Draw(sheet)
    for j, (an, a, b) in enumerate(ASPECTS):
        d.text((left + j * (TW + pad) + TW // 2, 22), an, font=font, fill=(235, 200, 120), anchor='mm')
    for i, (ln, s) in enumerate(LEVELS):
        d.text((left // 2, top + i * (TH + pad) + TH // 2), ln, font=font, fill=(235, 200, 120), anchor='mm')
        for j, (an, a, b) in enumerate(ASPECTS):
            rect = crop_rect(TW, TH, a, b)
            sheet.paste(Image.fromarray(apply(base, rect, s)), (left + j * (TW + pad), top + i * (TH + pad)))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT)
    print(OUT, sheet.size)


if __name__ == '__main__':
    main()
