"""胶片页右侧文字栏（厂牌 / 名称 / 类型 / 分隔线 / 描述 / 适合）整栏重写。

参数从 R04A（Superia 400）原文拟合：中文和小字是苹方 Semibold（retext.fit）；标题是 Helvetica Neue Bold 32.5、
字距 −2（逐字排，4 倍超采样，和原文外形误差 16%），版式按 GR1 页面：
  标题一行时 厂牌 y=125、标题 152、类型 196、分隔线 229、描述 238 起每行 24、适合 = 最后一行描述 + 34（R04 / R18 实测）；
  整块在竖直方向居中：标题多一行（+32）整块上移 15（R18 实测），描述多一行（+24）上移 12。
描述按宽度 ≤ 140 像素断行（GR1 页面大约 8 个字一行），行首不放标点。
"""
import numpy as np
from PIL import Image, ImageDraw

import retext as R

BG = np.array([16, 16, 15], float)
COL = (480, 100, 716, 345)                 # 整栏抹成底色的范围
DASH = (493, 136, 504, 138)                # 厂牌前的短横（R04 实测 x 493–503、y 136–137）
DASH_RGB = (255, 216, 152)
TITLE_FONT, TITLE_SIZE, TITLE_TRACK = '/System/Library/Fonts/HelveticaNeue.ttc', 32.5, -2.0
P = {
    'maker': dict(size=15.5, face='Semibold', x=510, color=(255, 216, 152)),
    'title': dict(size=28.5, face='Semibold', x=493, color=(248, 246, 238)),
    'type': dict(size=13.5, face='Semibold', x=494, color=(196, 188, 176)),
    'desc': dict(size=17.0, face='Semibold', x=493, color=(255, 252, 244)),
    'fit': dict(size=16.0, face='Semibold', x=493, color=(255, 222, 150)),
    'subj': dict(size=15.0, face='Semibold', x=531, color=(198, 190, 176)),
}
LINE = (54, 50, 44)
NOPUNCT = set('，。、；：！？）》」')


def width(text, key):
    f = R.font(P[key]['size'], P[key]['face'])
    l, _, r, _ = f.getbbox(text)
    return r - l


def title_font(scale=1):
    from PIL import ImageFont
    return ImageFont.truetype(TITLE_FONT, TITLE_SIZE * scale, index=1)


def title_width(text):
    f = title_font()
    return sum(f.getlength(c) for c in text) + TITLE_TRACK * (len(text) - 1)


def title_mask(text, w, h, x, y, big=4):
    f = title_font(big)
    im = Image.new('L', (w * big, h * big), 0)
    d = ImageDraw.Draw(im)
    cx = x * big
    for ch in text:
        d.text((cx, y * big), ch, font=f, fill=255)
        cx += f.getlength(ch) + TITLE_TRACK * big
    return np.asarray(im.resize((w, h), Image.BOX)).astype(float) / 255


def wrap_words(text, limit):
    lines, cur = [], ''
    for word in text.split(' '):
        t = (cur + ' ' + word).strip()
        if cur and title_width(t) > limit:
            lines.append(cur)
            cur = word
        else:
            cur = t
    return lines + [cur]


def wrap(text, key, limit):
    """按宽度断行；标点不能放行首（像浏览器一样，把上一行最后一个字一起带下来）"""
    lines, cur = [], ''
    for ch in text:
        if cur and width(cur + ch, key) > limit:
            if ch in NOPUNCT:
                lines.append(cur[:-1])
                cur = cur[-1] + ch
            else:
                lines.append(cur)
                cur = ch
        else:
            cur += ch
    return lines + [cur] if cur else lines


def draw(page, brand, title, kind, character, subjects, bold=.35):
    out = page.copy()
    x0, y0, x1, y1 = COL
    out[y0:y1, x0:x1] = BG
    titles = wrap_words(title, 200)          # R18 原文 "Kodak TRI-X 400" 放不下一行
    if '\n' in character:                    # 手动断行（自己写的说明都这样，断在逗号后面）
        descs = character.split('\n')
    else:
        descs = wrap(character, 'desc', 168)  # R18 一行 10 个字放得下，R04 第 10 个是逗号时断行
    shift = -15 * (len(titles) - 1) - 12 * (len(descs) - 2)
    y = {'maker': 125 + shift}
    y['title'] = 152 + shift
    y['type'] = 196 + shift + 32 * (len(titles) - 1)
    line_y = 229 + shift + 32 * (len(titles) - 1)
    y['desc'] = 238 + shift + 32 * (len(titles) - 1)
    y['fit'] = y['desc'] + 24 * (len(descs) - 1) + 34
    out[DASH[1] + shift:DASH[3] + shift, DASH[0]:DASH[2]] = DASH_RGB
    out[line_y, 493:696] = LINE
    texts = [('maker', brand, y['maker']), ('type', kind, y['type']), ('fit', '适合', y['fit']),
             ('subj', subjects, y['fit'])]
    texts += [('desc', t, y['desc'] + 24 * i) for i, t in enumerate(descs)]
    h, w = out.shape[:2]
    acc = out.astype(float)
    for key, t, yy in texts:
        p = P[key]
        m = R.mask(t, p['size'], w, h, p['x'], yy, p['face'])
        m = np.clip(m + bold * np.roll(m, 1, axis=1), 0, 1)[..., None]
        acc = acc * (1 - m) + np.array(p['color'], float) * m
    for i, t in enumerate(titles):
        m = title_mask(t, w, h, 492.5, y['title'] + .5 + 32 * i)[..., None]
        acc = acc * (1 - m) + np.array(P['title']['color'], float) * m
    return np.clip(acc, 0, 255).round().astype(np.uint8)
