"""V7 关于页改字（2026-11-26 机主要求）：名字改成"爱物为玩相机"，不再写"赛博胶片机"；写明是 GR IIIx 和它的发售年份（2021 年）。

输入：work/pages720/tuned_before_v7/A01A.png、A03A.png（改字前的备份）；输出覆盖 work/pages720/tuned/ 里的同名文件。
原页是浏览器排的字，带字距，整行宽度和 PIL 直接排的对不上（retext.fit 要求宽度差 ≤ 4 像素，过不了），
所以这里逐字排：对每一行原文搜 字重 × 字号 × 字距 × ±1 像素位置，让渲染出来的遮罩和原文最像，
再用同样的参数抹掉、写新字。字色按原文像素解出来。
用法：.venv/bin/python -I tools/patch_about_v7.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from retext import font

SRC = LAB / 'work/pages720/tuned_before_v7'
DST = LAB / 'work/pages720/tuned'
BG = np.array([28, 25, 21.])                # 信息框底色
X0, X1 = 250, 692                           # 信息框里可写的横向范围

# 每行：(原文, 原文的上下沿 y0..y1（含 2 像素余量）, 新文字)
EDITS = {
    'A01A': [('AWWW 赛博胶片机 V1.0', (89, 115), 'AWWW 爱物为玩相机 V1.0')],
    'A03A': [('赛博胶片机', (89, 115), '爱物为玩相机'),
             ('爱物为玩开发的这个赛博胶片机内程序，是想让这台', (127, 147), '爱物为玩开发的这个相机内程序，是想让这台 2021 年'),
             ('GR可以继续发光发热。', (149, 167), '发售的 GR IIIx 可以继续发光发热。')],
}
# 本机信息加一行（照"开发者 / 爱物为玩"那一行的参数，往下一行；行距 = 前几行的间距 33）
ROW = [('开发者', (228, 249), (250, 334)), ('爱物为玩', (228, 249), (334, 560))]
NEW_ROW = ['机型发售', '2021 年']
ROW_STEP = 33


def draw(text, size, face, spacing, w, h, x, y):
    """逐字排：每个字的前进宽度 = 字体自带宽度 + spacing。返回 0..1 遮罩。"""
    im = Image.new('L', (w * 4, h * 4), 0)
    d = ImageDraw.Draw(im)
    f = font(size * 4, face)
    cx = x * 4
    for ch in text:
        d.text((cx, y * 4), ch, font=f, fill=255)
        cx += f.getlength(ch) + spacing * 4
    return np.asarray(im.resize((w, h), Image.LANCZOS)).astype(float) / 255


def fit_line(a, text, ys, xs=(X0, X1)):
    y0, y1 = ys
    x0, x1 = xs
    reg = a[y0 - 6:y1 + 6, x0:x1].astype(float)
    obs = (np.abs(reg - BG).max(axis=2) > 30).astype(float)
    oy, ox = np.nonzero(obs)
    best = None
    faces = ('Semibold',) if y1 - y0 > 23 else ('Regular', 'Medium')   # 标题粗体；正文用常规 / 中等（Semibold 遮罩更像，但看上去比原文粗）
    for face in faces:
        for size in np.arange(14, 27, .5):
            f = font(size, face)
            l, t, r, b = f.getbbox('理')
            for sp in np.arange(-3, 2.01, .25):
                m = draw(text, size, face, sp, x1 - x0, reg.shape[0], 0, 0)
                my, mx = np.nonzero(m > .5)
                if not len(mx):
                    continue
                if abs((mx.max() - mx.min()) - (ox.max() - ox.min())) > 3:
                    continue
                bx, by = ox.min() - mx.min(), oy.min() - my.min()
                for dx in (-1, 0, 1):
                    for dy in (-1, 0, 1):
                        mm = draw(text, size, face, sp, x1 - x0, reg.shape[0], bx + dx, by + dy)
                        err = np.abs((mm > .5) - obs).sum() / obs.sum()
                        if best is None or err < best[0]:
                            best = (err, size, face, sp, bx + dx, by + dy, mm)
    err, size, face, sp, bx, by, mm = best
    lum = reg.sum(axis=2)                     # 字色 = 原文笔画中心的颜色：取最亮的 5% 像素的平均（抗锯齿边缘会把解出来的颜色拉灰）
    sel = lum >= np.percentile(lum[obs > 0], 95)
    color = reg[sel & (obs > 0)].mean(axis=0)
    return dict(err=err, size=size, face=face, sp=sp, x=x0 + bx, y=y0 - 6 + by, color=np.clip(color, 0, 255))


def put(a, p, text, erase, bold=0.):
    out = a.astype(float).copy()
    ex0, ey0, ex1, ey1 = erase
    out[ey0:ey1, ex0:ex1] = BG
    h, w = out.shape[:2]
    m = draw(text, p['size'], p['face'], p['sp'], w, h, p['x'], p['y'])
    if bold:
        m = np.clip(m + bold * np.roll(m, 1, axis=1), 0, 1)
    out = out * (1 - m[..., None]) + p['color'] * m[..., None]
    return np.clip(out, 0, 255).round().astype(np.uint8)


def run():
    out = {}
    for name, edits in EDITS.items():
        a = np.asarray(Image.open(SRC / f'{name}.png').convert('RGB'))
        prev = None
        for text, ys, new in edits:
            if text.startswith('GR'):        # 同一段第二行：拉丁字母在浏览器里是另一套字体，宽度对不上，直接沿用上一行的参数（行距 22）
                p = dict(prev, y=prev['y'] + 22)
                a = put(a, p, new, (X0, ys[0] - 2, X1, ys[1] + 2))
                continue
            p = prev = fit_line(a, text, ys)
            print(f'{name}「{text}」→ {p["face"]} {p["size"]} 字距 {p["sp"]} 误差 {p["err"]:.3f}')
            title = p['size'] >= 20          # 标题原文比苹方 Semibold 还粗：放宽误差，写的时候横向加粗 1 像素
            assert p["err"] < (.8 if title else .6), '拟合误差太大'
            a = put(a, p, new, (X0, ys[0] - 2, X1, ys[1] + 2), bold=.5 if title else 0.)
        out[name] = a
    a = out['A01A']
    for (text, ys, xs), new in zip(ROW, NEW_ROW):
        p = fit_line(a, text, ys, xs)
        print(f'A01A「{text}」→ {p["face"]} {p["size"]} 字距 {p["sp"]} 误差 {p["err"]:.3f}')
        assert p["err"] < .6
        p['y'] += ROW_STEP
        a = put(a, p, new, (xs[0], ys[0] + ROW_STEP - 2, xs[1], ys[1] + ROW_STEP + 2))
    out['A01A'] = a
    for name, a in out.items():
        Image.fromarray(a).save(DST / f'{name}.png')
    print('写好：', ', '.join(sorted(out)))


if __name__ == '__main__':
    run()
