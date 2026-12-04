"""32 卷拟合胶片（3..30、32..35）的取景图标，40x40，彩色胶片桶：
从这卷自己的 AWWW 胶片页（work/pages720/tuned/RnnA.png）裁出主胶片桶（含盖子），缩到 31x40 放在深色底上；
底部 11 像素压暗成一条，白色简称（DIN Condensed Bold，按宽度自动缩）；圆角 + 原厂图标同色的灰色细框。
柯达几卷都是黄桶，靠简称区分。原厂 DrawIcon 只按透明度是否为 0 决定画不画（不做半透明混合），所以透明度只有 0 / 255。
理光正片 / 负片 / 高反差黑白用的是原厂模式，图标也是原厂的，不在这里。

放在哪：IIIx 上不显示的 GR III 认证页（图标 0x1E，720x360）的像素区，从它的开头起每卷 1600 像素（6400 字节），
固件打包时写进 ICONBIN（大小不变）；描述符和加长的图标目录在出图追加区（tools/film_tables.py），新编号 0x29F 起。
输出：work/film_icons/Lnn.png、work/film_icons/icons.bin（32 x 6400 字节，R,G,B,A）、work/film_icons/总览.png
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

from film_order import FITTED
FILMS = FITTED                         # 3..30、32..35（31 高反差是原厂模式，用原厂图标）
SHORT = {
    3: 'U400', 4: 'S400', 5: 'P400', 6: 'EK100', 7: '250D', 8: 'G200', 9: '400H', 10: '800T', 11: 'C200',
    12: '100F', 13: 'V50', 14: 'ET250', 15: 'P160', 16: 'E100', 17: 'L800', 18: '400TX', 19: 'K64', 20: 'A100',
    21: 'P800', 22: 'S800', 23: 'V200', 24: '2383', 25: '2393', 26: '5219', 27: 'NC', 28: 'CC', 29: 'CY', 30: 'CG',
    32: 'HP5+', 33: 'TMY', 34: 'ACROS', 35: 'C200',
}
FIRST_ID = 0x29F
PAGES = LAB / 'work/pages720/tuned'
CANISTER = (104, 96, 300, 352)         # 胶片页上主胶片桶（含盖子）的范围，31 页位置一样
BORDER = (128, 128, 128)               # 原厂图标的灰框颜色
SPARE_ICON = 0x1E                      # GR III 认证页：IIIx 不显示，像素区借来放胶片图标
FONT = '/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf'
OUT = LAB / 'work/film_icons'
OUT8 = LAB / 'work/film_icons_v8'      # V8：字放大到占图标一半高（机主 2026-11-27：小字看着费劲）
# V8 的简称：加 V49 新增 17 卷；11 ColorPlus 200 在 V7 里和 35 Fujicolor C200 同为 C200，V8 改成 CP200 区分
SHORT8 = {**SHORT, 11: 'CP200',
          36: '400D', 37: 'L92', 38: 'PI100', 39: 'PHII', 40: '5203', 41: '5213', 42: '5222', 43: 'TM100',
          44: 'D3200', 45: 'O80', 46: 'METRO', 47: 'S100', 48: 'LC200', 49: 'LC400', 50: 'SHD100', 51: 'GP3',
          52: '400TX+'}
ICONBIN = LAB / 'work/v1.60/sections/11_ICONBIN.bin'
RTOS = LAB / 'work/v1.60/sections/05_RTOS.bin'


def stock_icon(icon):
    from iconbin import load, catalog
    rtos, ic = load(str(RTOS.parent))
    for ent in catalog(rtos, ic):
        if ent['id'] == icon:
            w, h, b = ent['w'], ent['h'], ent['byte_off']
            return np.frombuffer(ic[b:b + w * h * 4], np.uint8).reshape(h, w, 4).copy(), b // 4
    raise KeyError(icon)


def render(n, band=11, page=None, short=SHORT):
    """band = 底部字条高度。V7：11；V8：20（机主 2026-11-27："字占一半，卷还是全比例，就字盖住卷的一半"）。
    两版胶片桶一样大（31x40 占满图标），字条压暗盖在桶的下部。page：胶片页底图（默认 V7 的 tuned）。"""
    from PIL import ImageFilter
    W, big = 40, 8
    can = Image.open(page or PAGES / f'R{n:02d}A.png').convert('RGB').crop(CANISTER)
    bg = Image.new('RGB', (W, W), (26, 24, 22))
    can = can.resize((31, 40), Image.LANCZOS).filter(ImageFilter.UnsharpMask(1, 60, 2))
    bg.paste(can, (5, -1))
    a = np.asarray(bg, float).copy()
    a[W - band:] = a[W - band:] * 0.25 + 10 * 0.75                 # 底部压暗成一条
    text = short[n]
    im = Image.new('L', (W * big, band * big), 0)
    pad_x, pad_y = (8, 2) if band <= 11 else (5, 5)
    for size in range(band + 2, 6, -1):
        f = ImageFont.truetype(FONT, size * big)
        l, t, r, b = f.getbbox(text)
        if r - l <= (W - pad_x) * big and b - t <= (band - pad_y) * big:
            break
    ImageDraw.Draw(im).text(((W * big - (r - l)) // 2 - l, (band * big - (b - t)) // 2 - t), text, font=f, fill=255)
    m = np.asarray(im.resize((W, band), Image.BOX), float)[..., None] / 255
    a[W - band:] = a[W - band:] * (1 - m) + 255 * m
    # 圆角（半径 5）和 1 像素灰框：8 倍超采样，透明度按 50% 截成 0 / 255
    S = big
    mask = Image.new('L', (W * S, W * S), 0)
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, W * S - 1, W * S - 1), 5 * S, fill=255)
    ring = Image.new('L', (W * S, W * S), 0)
    ImageDraw.Draw(ring).rounded_rectangle((0, 0, W * S - 1, W * S - 1), 5 * S, outline=255, width=S)
    alpha = np.asarray(mask.resize((W, W), Image.BOX), float) / 255
    edge = np.asarray(ring.resize((W, W), Image.BOX), float)[..., None] / 255
    a = a * (1 - edge) + np.array(BORDER, float) * edge
    out = np.dstack([a.round().clip(0, 255), np.where(alpha >= 0.5, 255, 0)]).astype(np.uint8)
    out[out[..., 3] == 0, :3] = 0
    return out


def main(out=OUT, band=11, films=FILMS, short=SHORT, page_of=None):
    OUT = out
    OUT.mkdir(parents=True, exist_ok=True)
    _, spare_off = stock_icon(SPARE_ICON)
    blob = bytearray()
    icons = {}
    for n in films:
        a = render(n, band, page_of and page_of(n), short)
        icons[n] = a
        Image.fromarray(a).save(OUT / f'L{n:02d}.png')
        blob += a.tobytes()
    (OUT / 'icons.bin').write_bytes(bytes(blob))
    meta = dict(first_id=FIRST_ID, spare_icon=SPARE_ICON, spare_pixel_offset=spare_off,
                films=films, short={k: short[k] for k in films}, size=[40, 40])
    (OUT / 'icons.json').write_text(json.dumps(meta, ensure_ascii=False, indent=1))
    # 总览：放大 3 倍，深色底
    cols = 7
    sheet = Image.new('RGBA', (cols * 136, -(-len(films) // cols) * 150), (30, 30, 30, 255))
    d = ImageDraw.Draw(sheet)
    for k, n in enumerate(films):
        x, y = (k % cols) * 136 + 8, (k // cols) * 150 + 8
        sheet.alpha_composite(Image.fromarray(icons[n]).resize((120, 120), Image.NEAREST), (x, y))
        d.text((x, y + 124), f'{n:02d} {short[n]}', fill=(200, 200, 200, 255))
    sheet.save(OUT / '总览.png')
    print(f'{len(films)} 个图标，{len(blob)} 字节，放在图标 {SPARE_ICON:#x} 的像素区（偏移 {spare_off} 像素起）')


if __name__ == '__main__':
    if '--v8' in sys.argv:
        # V8：49 卷（3..52 去掉 31）；桶从 V8 底图裁（新卷 work/pages720/v8_src，其余 tuned），和胶片页同一只桶
        from film_order import FITTED8
        from canister_art_v8 import source
        main(OUT8, 20, FITTED8, SHORT8, source)
    else:
        main()
