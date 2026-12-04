"""改页面上的一行文字：先用原文把字体、字号、位置、颜色拟合出来，再用同样的参数写新文字。

GR1 页面是浏览器渲染的，字体是苹方 PingFang SC（style.css）。拟合方法：把原文按候选字重和字号渲染成灰度遮罩，
在原位置附近平移，找和原图文字最吻合的一组；颜色用最小二乘从"底色 + 遮罩 x (字色 - 底色)"里解出来。
"""
import numpy as np
from PIL import Image, ImageDraw, ImageFont

FONT = ('/System/Library/AssetsV2/com_apple_MobileAsset_Font8/'
        '86ba2c91f017a3749571a82f2c6d890ac7ffb2fb.asset/AssetData/PingFang.ttc')
FACES = {'Regular': 3, 'Medium': 7, 'Semibold': 11, 'Light': 15}   # PingFang SC 在 ttc 里的序号


def font(size, face):
    return ImageFont.truetype(FONT, size, index=FACES[face])


def mask(text, size, w, h, x, y, face='Regular'):
    im = Image.new('L', (w, h), 0)
    ImageDraw.Draw(im).text((x, y), text, font=font(size, face), fill=255)
    return np.asarray(im).astype(float) / 255


def fit(page, text, box, sizes=np.arange(13, 22, .5), faces=FACES):
    """box = (x0, y0, x1, y1)：原文所在区域（留几像素余量）。返回参数和误差。"""
    x0, y0, x1, y1 = box
    reg = page[y0:y1, x0:x1].astype(float)
    bg = np.median(reg.reshape(-1, 3), axis=0)
    obs = (np.abs(reg - bg).max(axis=2) > 30).astype(float)
    best = None
    ys, xs = np.nonzero(obs)
    for face in faces:
        for s in sizes:
            l, t, r, b = font(s, face).getbbox(text)
            if abs((r - l) - (xs.max() - xs.min())) > 4:
                continue
            # 先按原文外框对齐，再在 ±1 像素内细调
            bx, by = xs.min() - l, ys.min() - t
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    m = mask(text, s, x1 - x0, y1 - y0, bx + dx, by + dy, face)
                    err = np.abs((m > .5) - obs).sum() / max(obs.sum(), 1)
                    if best is None or err < best[0]:
                        best = (err, s, face, bx + dx, by + dy, m)
    if best is None:
        raise SystemExit(f'找不到宽度对得上的字号：{text}')
    err, s, face, x, y, m = best
    # 解字色：reg ≈ bg + m * (c - bg)
    sel = m > .02
    color = bg + ((reg[sel] - bg) * m[sel, None]).sum(0) / (m[sel] ** 2).sum()
    return dict(size=s, face=face, x=x0 + x, y=y0 + y, color=np.clip(color, 0, 255), bg=bg, err=err)


def replace(page, p, erase, new_text):
    """erase = (x0, y0, x1, y1)：用底色抹掉的区域；然后按拟合参数写新文字。
    p['bold']：横向加粗量（0–1）。浏览器渲染的字比 PIL 渲染的略粗，用它补上。"""
    out = page.copy()
    x0, y0, x1, y1 = erase
    out[y0:y1, x0:x1] = p['bg'].round().astype(np.uint8)
    h, w = out.shape[:2]
    m = mask(new_text, p['size'], w, h, p['x'], p['y'], p['face'])
    k = p.get('bold', 0)
    if k:
        m = np.clip(m + k * np.roll(m, 1, axis=1), 0, 1)
    m = m[..., None]
    out[:] = np.clip(out * (1 - m) + p['color'] * m, 0, 255).round().astype(np.uint8)
    return out
