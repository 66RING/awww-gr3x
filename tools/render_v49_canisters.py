"""V8：重画 V49 新增 17 卷（IIIx 36–52）的胶片桶渲染图 work/canister_v49/{V49 编号 - 1}.png（634x649 RGBA）。

机主 2026-11-27："有些卷的字位置不对，比如和 AWWW 的色带重叠了，或者位置偏了……让卷上的文字也都完美呈现。"

原因（V49 原图 GR1-LUT-Firmware-Study/visuals/v12-expansion-art/*.webp）：
  · 桶标上下各有一条 AWWW 花纹带，花纹带内侧还有一圈黑边。桶标真正露出来的只有排版坐标 y 74.7–431.4
    （512 高的排版坐标；用 add_brand_trim 实测，见 visible_rows()）。V49 的品牌条把字放在 y≈83（字高 31），
    上半截压进黑边里被切掉（KODAK PROFESSIONAL、ILFORD PHOTO、乐凯 LUCKY……）；森山版最下面的
    "135-36 / B&W" 压到下黑边。
  · 主标题一律白字黑描边，浅灰 / 金色底上看不清（T-MAX 100、ORTHO PLUS 80、SHD100、GP3 100……）。
做法：3D 场景、灯光、相机、侧条、花纹带都不动（tools/canister/render_reels.py，和 GR1 V49 同一套渲染），
只重排桶标印刷面（本文件 expansion_label / trix_edition_label，自己写的排版）：
  · 所有字都在露出区里，离上下黑边至少 8（排版坐标），画完逐字检查（check_layout）；
  · 字色按底色亮度选：亮底黑字、暗底白字，不再描边；
  · 品牌条、主色块、两行字按露出区重新居中。
侧条上的型号字、AWWW 标志照旧（位置和 V7 的 35 卷一致）。
另外第 18 卷 TRI-X 400（V7 起用的 GR1 V43 金标渲染图）也有同样的问题，一起重渲成 17.png（trix_label）。
输出后 tools/make_v49_films.py 用它合成胶片页底图（新卷三只桶全换；第 18 卷只换主桶）。
用法：
  .venv/bin/python -I tools/render_v49_canisters.py --labels   只出平面桶标预览（不跑 Blender）
  ~/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/bin/python3 -I tools/render_v49_canisters.py
                                                                 出桶标 + Blender 渲染（要 Python 3.10 以上：tools/canister 用了 match）
"""
import json
import subprocess
import sys
import tempfile
from functools import lru_cache
from pathlib import Path

from PIL import Image, ImageChops, ImageColor, ImageDraw, ImageFont, ImageOps

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'canister'))
sys.path.insert(0, str(HERE))
import render_reels as R
from build_awww import LAB
from film_order import V49

OUT = LAB / 'work/canister_v49'
EXPANSION = LAB.parent / 'GR1-LUT-Firmware-Study/visuals/v12_expansion.json'   # V49 新增卷的名称 / 品牌 / 色（只读）
FONT_DIR = Path('/System/Library/Fonts')
W, H = R.CARTRIDGE_TEXTURE_WIDTH, R.NAMED_TEXTURE_HEIGHT
SCALE = H / R.CARTRIDGE_LAYOUT_HEIGHT
MARGIN = 8                       # 字离露出区上下边的最小距离（排版坐标）
DARK, LIGHT = '#1b1b1b', '#f3f1ec'


@lru_cache
def font(cjk, size):
    """西文 Arial Bold；中文冬青黑体 W6（和 Arial Bold 粗细相近）。"""
    if cjk:
        return ImageFont.truetype(str(FONT_DIR / 'Hiragino Sans GB.ttc'), size, index=2)
    return ImageFont.truetype(str(FONT_DIR / 'Supplemental/Arial Bold.ttf'), size)


def runs(s):
    """按中文 / 西文切段（’ 这类标点算西文）。"""
    out = []
    for ch in s:
        cjk = ord(ch) >= 0x2E80
        if out and out[-1][0] == cjk:
            out[-1][1] += ch
        else:
            out.append([cjk, ch])
    return out


def lettering(s, size):
    """整行字的灰度蒙版（中西文同一基线），已裁到字形外框。"""
    parts = runs(s)
    width = sum(font(c, size).getlength(t) for c, t in parts)
    canvas = Image.new('L', (int(width) + 8, size * 2), 0)
    d = ImageDraw.Draw(canvas)
    x = 4
    for c, t in parts:
        d.text((x, size * 1.4), t, font=font(c, size), fill=255, anchor='ls')
        x += font(c, size).getlength(t)
    return canvas.crop(canvas.getbbox()), width


def lum(color):
    r, g, b = ImageColor.getrgb(color)
    return .299 * r + .587 * g + .114 * b


def ink_on(color):
    return DARK if lum(color) >= 135 else LIGHT


def visible_rows():
    """桶标露出区（排版坐标）：花纹带和黑边盖掉后剩下的行。"""
    probe = Image.new('RGB', (W, H), (255, 0, 255))
    y = lambda v: round(v * SCALE)
    R.add_brand_trim(probe, '#a0a0a0', y(R.CARTRIDGE_LABEL_TOP), y(R.CARTRIDGE_LABEL_BOTTOM))
    col = probe.crop((800, 0, 801, H)).load()
    rows = [i for i in range(H) if col[0, i] == (255, 0, 255)]
    return rows[0] / SCALE, (rows[-1] + 1) / SCALE


class Label:
    """在 1536x(775) 的桶标贴图上按 512 高的排版坐标画色块和字，记下每段字的范围供检查。"""

    def __init__(self, paper):
        self.image = Image.new('RGB', (W, H), paper)
        self.draw = ImageDraw.Draw(self.image)
        self.texts = []

    def y(self, v):
        return round(v * SCALE)

    def block(self, x0, y0, x1, y1, fill):
        self.draw.rectangle((x0, self.y(y0), x1, self.y(y1)), fill=fill)

    def text(self, s, x, y, size, ink, *, limit=330):
        mask, width = lettering(s, size)
        while width > limit:
            size -= 1
            mask, width = lettering(s, size)
        px, py = x - mask.width // 2, self.y(y) - mask.height // 2
        self.image.paste(Image.new('RGB', mask.size, ink), (px, py), mask)
        self.texts.append((s, py / SCALE, (py + mask.height) / SCALE, px, px + mask.width))

    def bars(self, x, y0, y1, ink):
        for width, gap in ((4, 4), (9, 3), (2, 4), (5, 4), (3, 7), (8, 3), (3, 4), (7, 4), (4, 5)):
            self.block(x, y0, x + width - 1, y1, ink)
            x += width + gap


def expansion_label(art):
    band = art['band']
    gray = '黑白' in art['type']
    dark_body = art['brand'] in ('CineStill', 'KODAK VISION3', 'HARMAN PHOTO', 'EASTMAN KODAK')
    paper = '#242424' if dark_body else '#d3d3d3' if gray else '#e4e0d8'
    ink = LIGHT if dark_body else DARK
    p = Label(paper)
    # 品牌条：露出区顶边 74.7 到 119，字居中在 97
    p.block(539, 40, 1144, 119, band)
    p.text(art['brand'], 809, 97, 30, ink_on(band), limit=340)
    # 主色块 133–317，上下各一条细黑线
    p.block(580, 133, 1039, 317, band)
    p.block(580, 139, 1039, 141, '#191919')
    p.block(580, 309, 1039, 311, '#191919')
    title = ink_on(band)
    label = art['label']
    lines = label.split(' / ') if ' / ' in label else label.rsplit(' ', 1)
    if len(lines) == 2 and (lines[1].isdigit() or ' / ' in label):
        p.text(lines[0], 809, 182, 46, title, limit=340)
        p.text(lines[1], 809, 254, 100, title, limit=330)
    else:
        p.text(label, 809, 225, 88, title, limit=390)
    fmt = ('B&W NEGATIVE FILM' if gray else
           'MOTION PICTURE FILM' if '电影' in art['type'] else 'COLOR NEGATIVE FILM')
    p.text(fmt, 809, 350, 29, ink, limit=370)
    p.text('135  /  35mm', 809, 394, 36, ink, limit=300)
    p.bars(1057, 165, 395, ink)
    return p, band


def trix_edition_label(edition):
    """森山特制版（IIIx 52）：TRI-X 400 的盒标样式，加一条黑底版本名。"""
    p = Label('#b0b0b0')
    ink = '#191919'
    p.block(554, 40, 1061, 116, '#e6e6e6')
    p.block(554, 117, 1061, 207, '#242424')
    p.block(1015, 208, 1078, 431, '#e6e6e6')
    p.text('KODAK PROFESSIONAL', 807, 97, 27, ink, limit=320)
    p.text('TRI-X 400', 807, 162, 68, '#f0f0f0', limit=342)
    p.text('400TX', 790, 243, 76, ink, limit=310)
    p.block(630, 279, 952, 329, '#242424')
    p.text(edition, 791, 304, 40, '#f0f0f0', limit=290)
    p.text('BLACK & WHITE NEGATIVE FILM', 790, 355, 22, ink, limit=340)
    p.text('135-36  /  B&W', 790, 394, 30, ink)
    p.bars(1021, 232, 400, ink)
    return p, '#aeaeae'


TRIX_GOLD = '#f9bf19'                   # 第 18 卷金色标签底色（和 GR1 V43 TRI-X 渲染图对色，见 trix_gold_check）


def trix_label():
    """第 18 卷 TRI-X 400（GR1 V43 的金标版）：V43 渲染图里 KODAK PROFESSIONAL 也压在上黑边里、135-36 / B&W 贴着下黑边，
    同样按露出区重排；配色、版式照 V43（白条品牌、黑条 TRI-X 400、金底 400TX、右侧浅条码区）。"""
    p = Label(TRIX_GOLD)
    ink = '#191919'
    p.block(554, 40, 1061, 116, '#e6e6e6')
    p.block(554, 117, 1061, 207, '#242424')
    p.block(1015, 208, 1078, 431, '#e6e6e6')
    p.text('KODAK PROFESSIONAL', 807, 97, 27, ink, limit=320)
    p.text('TRI-X 400', 807, 162, 68, '#f0f0f0', limit=342)
    p.text('400TX', 790, 252, 80, ink, limit=310)
    p.text('BLACK & WHITE', 790, 314, 35, ink, limit=330)
    p.text('NEGATIVE FILM', 790, 351, 31, ink, limit=330)
    p.text('135-36  /  B&W', 790, 396, 29, ink)
    p.bars(1021, 232, 400, ink)
    return p, '#aeaeae'


def check_layout(p, top, bottom):
    for s, y0, y1, x0, x1 in p.texts:
        assert y0 >= top + MARGIN and y1 <= bottom - MARGIN, (s, round(y0, 1), round(y1, 1), top, bottom)


def side_strip(code):
    """侧条：型号竖排在上、AWWW 标志在下（和 V7 各卷同一位置、同一字体）。"""
    strip = Image.new('RGB', (240, 1600), '#1c1d1d')
    f = ImageFont.truetype(str(FONT_DIR / 'Supplemental/DIN Condensed Bold.ttf'), 268)
    l, t, r, b = f.getbbox(code)
    letters = Image.new('RGBA', (r - l, b - t))
    ImageDraw.Draw(letters).text((-l, -t), code, font=f, fill='#efefeb')
    letters = letters.transpose(Image.Transpose.ROTATE_270)
    letters.thumbnail((197, 510), Image.Resampling.LANCZOS)
    strip.paste(letters, ((strip.width - letters.width) // 2, 105), letters)
    with Image.open(HERE / 'canister/awww-play-lockup.png') as src:
        lockup = src.transpose(Image.Transpose.ROTATE_270)
        lockup.thumbnail((180, 735), Image.Resampling.LANCZOS)
    strip.paste(lockup, ((strip.width - lockup.width) // 2, 790), lockup)
    return strip


def films_table():
    # 渲染键 = V49 编号 - 1：0–29 是 GR1 原有 30 卷（项目里的 camera-films.json 前 30 项，后面是 IIIx 自己加的），
    # 30–50 是 V49 新增 21 卷。渲染时只用片名选盖子材质（新卷都是黑盖）。
    base = json.loads((HERE / 'canister/camera-films.json').read_text())[:30]
    rows = json.loads(EXPANSION.read_text())
    assert len(rows) == 21 and base[29][0] == '电影绿'
    films = base + [[r['name'], 'gray' if '黑白' in r['type'] else 'red', 'none'] for r in rows]
    return films, {str(30 + i): r for i, r in enumerate(rows)}


def make_labels(directory, keys, art_of, films):
    top, bottom = visible_rows()
    y = lambda v: round(v * SCALE)
    gray = set()
    for key in keys:
        if key == '0':                                   # 裁切参照（与 GR1 V49 出图同一裁切框）
            paper, ink = R.CARTRIDGES[films[0][1]]
            R.cartridge_texture(directory / 'label-0.png', paper, ink, films[0][0])
            side_strip('POS').save(directory / 'strip-0.png')
            continue
        if key == TRIX_KEY:                              # 第 18 卷 TRI-X（彩色金标，不转灰）
            (p, trim), code, neutral = trix_label(), '400TX', False
        else:
            art = art_of[key]
            p, trim = trix_edition_label('森山特制版') if art['code'] == '400TX+' else expansion_label(art)
            code, neutral = art['code'], films[int(key)][1] == 'gray'
        check_layout(p, top, bottom)
        if neutral:
            gray.add(key)
        R.add_brand_trim(p.image, trim, y(R.CARTRIDGE_LABEL_TOP), y(R.CARTRIDGE_LABEL_BOTTOM), neutral=neutral)
        p.image.save(directory / f'label-{key}.png')
        side_strip(code).save(directory / f'strip-{key}.png')
    return gray, (top, bottom)


TRIX_KEY = '17'                         # 第 18 卷 TRI-X 400 的渲染键（camera-films 第 18 项，黑盖）


def keys_v8():
    return [TRIX_KEY] + [str(V49[n] - 1) for n in sorted(V49)]


def preview(directory, keys, dst):
    """平面桶标预览：露出区之外压暗，标出露出区边界。"""
    top, bottom = visible_rows()
    tiles = []
    for key in keys:
        im = Image.open(directory / f'label-{key}.png').convert('RGB').crop((500, 0, 1180, H))
        d = ImageDraw.Draw(im)
        for v in (top, bottom):
            d.line((0, round(v * SCALE), im.width, round(v * SCALE)), fill=(255, 0, 255), width=1)
        strip = Image.open(directory / f'strip-{key}.png').resize((70, 467))
        tile = Image.new('RGB', (im.width + 80, H), (40, 40, 40))
        tile.paste(strip, (0, (H - 467) // 2))
        tile.paste(im, (80, 0))
        tiles.append(tile.resize((tile.width // 2, H // 2), Image.Resampling.LANCZOS))
    cols = 6
    tw, th = tiles[0].size
    sheet = Image.new('RGB', (cols * (tw + 6), ((len(tiles) + cols - 1) // cols) * (th + 6)), (90, 0, 0))
    for i, t in enumerate(tiles):
        sheet.paste(t, ((i % cols) * (tw + 6), (i // cols) * (th + 6)))
    sheet.save(dst)


def render(keys):
    films, art_of = films_table()
    OUT.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='v49-canisters-') as tmp:
        directory = Path(tmp)
        (directory / 'films.json').write_text(json.dumps(films, ensure_ascii=False))
        gray, _ = make_labels(directory, ['0'] + keys, art_of, films)
        preview(directory, keys, OUT / '桶标平面预览.png')
        subprocess.run([str(R.BLENDER), '--background', '--factory-startup', '--threads', '6',
                        '--python', str(HERE / 'canister/render_reels.py'), '--', 'named-cartridges', tmp],
                       check=True, stdout=subprocess.DEVNULL)
        with Image.open(directory / '0.png') as ref:
            l, t, r, b = ref.getchannel('A').getbbox()
        frame = (l - 10, t - 10, r + 10, b + 10)
        for key in keys:
            with Image.open(directory / f'{key}.png') as image:
                sprite = image.crop(frame)
            if key in gray:                              # 去掉灯光暖色，保留橙色侧标和片头（同 render_reels.main）
                neutral = ImageOps.grayscale(sprite)
                r_, g_, b_, alpha = sprite.split()
                spread = ImageChops.subtract(ImageChops.lighter(ImageChops.lighter(r_, g_), b_),
                                             ImageChops.darker(ImageChops.darker(r_, g_), b_))
                keep = spread.point(lambda v: min(255, max(0, (v - 16) * 17)))
                sprite = Image.composite(sprite, Image.merge('RGBA', (neutral, neutral, neutral, alpha)), keep)
            assert sprite.size == (634, 649), sprite.size
            sprite.save(OUT / f'{key}.png')


def trix_gold_check():
    """新渲染的第 18 卷金底和 V43 原图在同一位置（标签上无字的几处）比颜色，返回平均差（RGB）。"""
    import numpy as np
    import canister_patch as C
    old = C.trix_sprite()[..., :3]
    new = np.asarray(Image.open(OUT / f'{TRIX_KEY}.png').convert('RGB'), float)
    spots = [(455, 468, 520, 540), (500, 512, 560, 575), (360, 372, 560, 575)]
    return [(new[a:b, c:d].reshape(-1, 3).mean(0) - old[a:b, c:d].reshape(-1, 3).mean(0)).round(1) for a, b, c, d in spots]


if __name__ == '__main__':
    keys = keys_v8()
    if '--only' in sys.argv:
        keys = sys.argv[sys.argv.index('--only') + 1].split(',')
    if '--labels' in sys.argv:
        films, art_of = films_table()
        OUT.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix='v49-labels-') as tmp:
            make_labels(Path(tmp), keys, art_of, films)
            preview(Path(tmp), keys, OUT / '桶标平面预览.png')
        print('桶标平面预览 →', OUT / '桶标平面预览.png', '露出区', [round(v, 1) for v in visible_rows()])
    else:
        render(keys)
        print('渲染', len(keys), '卷 →', OUT)
        if TRIX_KEY in keys:
            print('第 18 卷金底和 V43 原图的差（RGB）：', trix_gold_check())
