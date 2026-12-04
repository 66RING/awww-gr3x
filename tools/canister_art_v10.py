"""V10 胶片页左侧的桶图：在 V9（tools/canister_art_v9.py，不改它）上找回 V8 的"出框"立体感。

机主 2026-11-28（V9 真机）："胶片页面干净了，背景还是有些断层，但是我以前的特色，胶卷伸出背景框外的裸眼 3D 的特色没有了啊，
原本胶卷桶的阴影也没有了。"
  · 合成范围从"框里"扩到 OUT（框 + 左边到屏幕边、上下各留一点）：框里是 V9 的干净渐变底，框外是页面底色；
    三只桶（含主桶的片头胶片条）**不再被框裁掉**，片头照 V8 那样伸出框左边，压在描边上；
  · 主桶的影子改成"悬浮"：离桶脚有一段距离、更宽更柔（V8 原页的感觉）；背景两只仍是贴地的接触阴影；影子只落在框里；
  · 背景渐变加 ±0.5 级的三角分布抖动再取整，屏幕上看不出台阶（V9 的"断层"）；
  · 下一卷、下下卷按 V10 的品牌顺序（film_order.ORDER10）。
输出：render(n) → 页面 OUT 这块（RGB），tools/design_v10.py 贴到 (OUT[0], OUT[1])，这一块在卡上存原色。
用法（预览）：.venv/bin/python -I tools/canister_art_v10.py 输出.png 24 18 1 31
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from film_order import ORDER10
import canister_art_v9 as V9
import canister_patch as C

FRAME, RADIUS, LINE, PAGE_BG, SS, S = V9.FRAME, V9.RADIUS, V9.LINE, V9.PAGE_BG, V9.SS, V9.S
OUT = (0, 62, 386, 430)             # 输出范围（页面坐标，左上含、右下不含）；y=60 是顶栏分隔线、y≥431 是底栏，不盖
OW, OH = OUT[2] - OUT[0], OUT[3] - OUT[1]
FX, FY = FRAME[0] - OUT[0], FRAME[1] - OUT[1]      # 框在输出里的位置
DX = -4                             # 桶群整体左移一点，片头伸出得更明显（V8 的位置）
FLOAT = dict(dy=.13, rx=.50, ry=.075, op=.86)      # 主桶悬浮影：离桶脚 dy·桶宽，半轴 rx / ry·桶宽，不透明度


def neighbours(n):
    i = ORDER10.index(n)
    return ORDER10[(i + 1) % len(ORDER10)], ORDER10[(i + 2) % len(ORDER10)]


def place(pm, slot):
    """预乘 RGBA 桶图 → 输出画布（SS 倍）。返回 (画布, 转轴点, 桶宽)"""
    h, tilt, _, _ = C.SLOTS[slot]
    s = h * C.CQW / 650 * S * SS
    T0 = C.FIXED_T[slot]
    T = ((S * T0[0] + V9.TX + DX - OUT[0]) * SS, (S * T0[1] + V9.TY - OUT[1]) * SS)
    th = np.radians(tilt)
    c, si = np.cos(th), np.sin(th)
    piv = np.array([.5 * pm.shape[1], .94 * pm.shape[0]])
    a, b, d, e = c / s, si / s, -si / s, c / s
    qx0, qy0 = .5 - T[0], .5 - T[1]
    cx = piv[0] + (c * qx0 + si * qy0) / s
    cy = piv[1] + (-si * qx0 + c * qy0) / s
    o = np.stack([np.asarray(Image.fromarray(pm[..., k].astype(np.float32)).transform(
        (OW * SS, OH * SS), Image.Transform.AFFINE, (a, b, cx, d, e, cy), resample=Image.Resampling.BICUBIC), float)
        for k in range(4)], 2)
    blur = V9.LOOK[slot][2] * SS
    if blur:
        o = V9.gblur(o, blur)
    return o, T, s * pm.shape[1]


def ellipse(T, width, dy, rx, ry, op):
    yy, xx = np.mgrid[0:OH * SS, 0:OW * SS] + .5
    d = ((xx - T[0]) / (width * rx)) ** 2 + ((yy - T[1] - width * dy) / (width * ry)) ** 2
    return op * np.exp(-d * 1.6)


def frame_masks():
    outer = V9.rr_mask(OH * SS, OW * SS, (FX * SS, FY * SS, (FRAME[2] + 1 - OUT[0]) * SS, (FRAME[3] + 1 - OUT[1]) * SS),
                       RADIUS * SS)
    inner = V9.rr_mask(OH * SS, OW * SS, ((FX + 1) * SS, (FY + 1) * SS, (FRAME[2] - OUT[0]) * SS, (FRAME[3] - OUT[1]) * SS),
                       (RADIUS - 1) * SS)
    return outer[..., None], inner[..., None]


def render(n):
    near, far = neighbours(n)
    outer, inner = frame_masks()
    bg_in = np.zeros((OH * SS, OW * SS, 3))
    fb = V9.background()
    bg_in[FY * SS:FY * SS + fb.shape[0], FX * SS:FX * SS + fb.shape[1]] = fb
    shade = np.ones((OH * SS, OW * SS))
    layers = []
    for slot, film in ((2, far), (1, near), (0, n)):
        o, T, wpx = place(V9.look(V9.sprite(film), slot), slot)
        if slot == 0:
            sh = ellipse(T, wpx * .55, **FLOAT) + ellipse(T, wpx * .55, FLOAT['dy'], FLOAT['rx'] * 1.6, FLOAT['ry'] * 2.4, .24)
        else:
            sh = ellipse(T, wpx * .55, .02, .46, .10, .55 * (1 - .35 * slot))
        shade *= 1 - np.clip(sh, 0, .9)
        layers.append(o)
    # 底：框外页面底色，描边，框里渐变 × 影子（影子只落在框里）
    img = np.array(PAGE_BG, float) * (1 - outer) + np.array(LINE, float) * (outer - inner) + bg_in * shade[..., None] * inner
    for o in layers:                                         # 远 → 近，桶不被框裁
        a = np.clip(o[..., 3:], 0, 1)
        img = o[..., :3] + img * (1 - a)
    small = np.stack([np.asarray(Image.fromarray(img[..., k].astype(np.float32)).resize(
        (OW, OH), Image.Resampling.LANCZOS), float) for k in range(3)], 2)
    rng = np.random.default_rng(n)                           # 三角抖动（三个通道同一份，不出彩色噪点）
    tri = (rng.random((OH, OW)) - rng.random((OH, OW)))[..., None] * .5 * 2
    return Image.fromarray(np.clip(small + tri, 0, 255).round().astype(np.uint8))


if __name__ == '__main__':
    dst = Path(sys.argv[1])
    films = [int(x) for x in sys.argv[2:]] or [24, 18, 1, 31]
    tiles = [render(n) for n in films]
    sheet = Image.new('RGB', (len(tiles) * (OW + 8) + 8, OH + 16), PAGE_BG)
    for i, t in enumerate(tiles):
        sheet.paste(t, (8 + i * (OW + 8), 8))
    sheet.save(dst)
