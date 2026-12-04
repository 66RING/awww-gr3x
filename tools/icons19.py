"""V19 图标库（方案稿）：线描图标，金色描边，和质感页同一套视觉。
每个图标在 100×100 的格子里画，4 倍超采样后缩到要的尺寸，返回 RGBA。
icon(name, size, color=GOLD, no=False)：no=True 叠一条斜杠（= 不能 / 关掉）。
"""
from PIL import Image, ImageDraw, ImageFont

GOLD = (240, 198, 128)
INK = (248, 244, 236)
SUB = (164, 156, 145)
RED = (226, 84, 62)
DIN = '/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf'
SS = 4


def _can(d, k, c, w, x0=18, y0=16, x1=56, y1=86, leader=True):
    """135 胶卷：卷身 + 顶上轴头 + 右侧拉出一截带齿孔的片头（和电池区分开）"""
    cx = (x0 + x1) / 2
    d.rectangle((k * (cx - 7), k * (y0 - 8), k * (cx + 7), k * y0), outline=c, width=w)          # 轴头
    d.rounded_rectangle((k * x0, k * y0, k * x1, k * y1), k * 5, outline=c, width=w)
    if leader:
        ly0, ly1 = y0 + 14, y0 + 40
        d.line((k * x1, k * ly0, k * 94, k * ly0), fill=c, width=w)
        d.line((k * x1, k * ly1, k * 86, k * ly1), fill=c, width=w)
        d.line((k * 94, k * ly0, k * 86, k * ly1), fill=c, width=w)                       # 片头斜切
        for xx in range(x1 + 6, 86, 9):
            d.rectangle((k * xx, k * (ly0 + 5), k * (xx + 4), k * (ly0 + 9)), fill=c)
            d.rectangle((k * xx, k * (ly1 - 9), k * (xx + 4), k * (ly1 - 5)), fill=c)


def _txt(d, k, xy, s, size, c):
    d.text((k * xy[0], k * xy[1]), s, font=ImageFont.truetype(DIN, int(k * size)), fill=c, anchor='mm')


def _arrow(d, k, x0, y, x1, c, w, head=8):
    d.line((k * x0, k * y, k * x1, k * y), fill=c, width=w)
    d.line((k * (x1 - head), k * (y - head), k * x1, k * y), fill=c, width=w)
    d.line((k * (x1 - head), k * (y + head), k * x1, k * y), fill=c, width=w)


def draw(name, d, k, c, w):
    if name == 'can':                                   # 胶卷
        _can(d, k, c, w)
    elif name == 'can36':                               # 一卷 36 张
        _can(d, k, c, w)
        _txt(d, k, (37, 60), '36', 24, c)
    elif name == 'can_empty':                           # 空卷位（虚线）
        for y in range(20, 88, 10):
            d.line((k * 30, k * y, k * 30, k * (y + 5)), fill=c, width=w)
            d.line((k * 70, k * y, k * 70, k * (y + 5)), fill=c, width=w)
        for x in range(30, 70, 10):
            d.line((k * x, k * 20, k * (x + 5), k * 20), fill=c, width=w)
            d.line((k * x, k * 88, k * (x + 5), k * 88), fill=c, width=w)
    elif name == 'can_lock':                            # 卷没拍完不能换
        _can(d, k, c, w)
        d.rounded_rectangle((k * 60, k * 66, k * 90, k * 92), k * 3, fill=(16, 15, 14), outline=c, width=w)
        d.arc((k * 66, k * 52, k * 84, k * 76), 180, 360, fill=c, width=w)
    elif name == 'shutter':                             # 快门（按一下）
        d.ellipse((k * 22, k * 22, k * 78, k * 78), outline=c, width=w)
        d.ellipse((k * 36, k * 36, k * 64, k * 64), fill=c)
    elif name == 'half':                                # 半按（对焦）
        d.ellipse((k * 22, k * 22, k * 78, k * 78), outline=c, width=w)
        d.pieslice((k * 36, k * 36, k * 64, k * 64), 90, 270, fill=c)
        d.arc((k * 36, k * 36, k * 64, k * 64), 270, 90, fill=c, width=w)
    elif name == 'advance':                             # 过片：一格 → 下一格
        d.rectangle((k * 14, k * 32, k * 44, k * 68), outline=c, width=w)
        d.rectangle((k * 56, k * 32, k * 86, k * 68), outline=c, width=w)
        for x in (14, 56):
            for xx in range(x + 4, x + 30, 9):
                d.rectangle((k * xx, k * 24, k * (xx + 4), k * 28), fill=c)
                d.rectangle((k * xx, k * 72, k * (xx + 4), k * 76), fill=c)
        _arrow(d, k, 26, 50, 74, c, w, 7)
    elif name == 'adj':                                 # ADJ 拨轮往右拨
        d.rounded_rectangle((k * 14, k * 22, k * 42, k * 78), k * 12, outline=c, width=w)
        for y in range(32, 72, 8):
            d.line((k * 20, k * y, k * 36, k * y), fill=c, width=max(1, w // 2))
        _arrow(d, k, 50, 50, 90, c, w, 9)
    elif name == 'strip36':                             # 一整条胶片（拍满）
        d.rectangle((k * 6, k * 26, k * 94, k * 74), outline=c, width=w)
        for x in range(10, 92, 8):
            d.rectangle((k * x, k * 30, k * (x + 4), k * 34), fill=c)
            d.rectangle((k * x, k * 66, k * (x + 4), k * 70), fill=c)
        for x in (12, 39, 66):
            d.rectangle((k * x, k * 39, k * (x + 22), k * 61), fill=c)
    elif name == 'play':                                # 回放
        d.rounded_rectangle((k * 16, k * 24, k * 84, k * 76), k * 6, outline=c, width=w)
        d.polygon([(k * 42, k * 36), (k * 42, k * 64), (k * 64, k * 50)], fill=c)
    elif name == 'menu':                                # 原厂菜单
        d.rounded_rectangle((k * 16, k * 24, k * 84, k * 76), k * 6, outline=c, width=w)
        _txt(d, k, (50, 51), 'MENU', 18, c)
    elif name == 'power':                               # 开关
        d.arc((k * 24, k * 24, k * 76, k * 76), 300, 240, fill=c, width=w)
        d.line((k * 50, k * 14, k * 50, k * 50), fill=c, width=w)
    elif name == 'movie':                               # 录像
        d.rounded_rectangle((k * 12, k * 32, k * 64, k * 70), k * 5, outline=c, width=w)
        d.polygon([(k * 68, k * 51), (k * 88, k * 36), (k * 88, k * 66)], outline=c, width=w)
    elif name == 'burst':                               # 连拍
        for o in (0, 9, 18):
            d.rectangle((k * (14 + o), k * (24 + o), k * (62 + o), k * (58 + o)), outline=c, width=w, fill=(16, 15, 14))
    elif name == 'timer':                               # 自拍定时
        d.ellipse((k * 22, k * 26, k * 78, k * 82), outline=c, width=w)
        d.line((k * 44, k * 16, k * 56, k * 16), fill=c, width=w)
        d.line((k * 50, k * 16, k * 50, k * 26), fill=c, width=w)
        d.line((k * 50, k * 54, k * 50, k * 38), fill=c, width=w)
        d.line((k * 50, k * 54, k * 62, k * 60), fill=c, width=w)
    elif name == 'udial':                               # U1–U3 档
        d.ellipse((k * 18, k * 18, k * 82, k * 82), outline=c, width=w)
        _txt(d, k, (50, 52), 'U', 40, c)
    elif name == 'pasm':                                # P / Av / Tv / M
        d.ellipse((k * 18, k * 18, k * 82, k * 82), outline=c, width=w)
        _txt(d, k, (50, 52), 'P', 40, c)
    elif name == 'raw':                                 # RAW
        d.rounded_rectangle((k * 12, k * 30, k * 88, k * 70), k * 6, outline=c, width=w)
        _txt(d, k, (50, 51), 'RAW', 26, c)
    elif name == 'jpg':
        d.rounded_rectangle((k * 12, k * 30, k * 88, k * 70), k * 6, outline=c, width=w)
        _txt(d, k, (50, 51), 'JPG', 26, c)
    elif name == 'trash':                               # 删照片
        d.line((k * 20, k * 28, k * 80, k * 28), fill=c, width=w)
        d.rectangle((k * 40, k * 18, k * 60, k * 28), outline=c, width=w)
        d.polygon([(k * 28, k * 28), (k * 32, k * 86), (k * 68, k * 86), (k * 72, k * 28)], outline=c, width=w)
        for x in (42, 58):
            d.line((k * x, k * 40, k * x, k * 74), fill=c, width=w)
    elif name == 'card':                                # SD 卡
        d.polygon([(k * 28, k * 14), (k * 62, k * 14), (k * 76, k * 28), (k * 76, k * 86), (k * 28, k * 86)], outline=c, width=w)
        for x in (36, 46, 56):
            d.rectangle((k * x, k * 22, k * (x + 5), k * 34), fill=c)
    elif name == 'folder':
        d.polygon([(k * 12, k * 26), (k * 40, k * 26), (k * 48, k * 34), (k * 88, k * 34), (k * 88, k * 78), (k * 12, k * 78)], outline=c, width=w)
    elif name == 'image':                               # 一张图
        d.rounded_rectangle((k * 12, k * 24, k * 88, k * 76), k * 5, outline=c, width=w)
        d.polygon([(k * 20, k * 70), (k * 42, k * 44), (k * 58, k * 62), (k * 66, k * 52), (k * 82, k * 70)], fill=c)
        d.ellipse((k * 64, k * 32, k * 74, k * 42), fill=c)
    elif name == 'stack':                               # 机内最多 20 张
        for o in (12, 6, 0):
            d.rounded_rectangle((k * (14 + o), k * (34 - o), k * (74 + o), k * (80 - o)), k * 4, outline=c, width=w, fill=(16, 15, 14))
        _txt(d, k, (56, 58), '20', 24, c)
    elif name == 'chip':                                # 存在机内
        d.rounded_rectangle((k * 26, k * 26, k * 74, k * 74), k * 5, outline=c, width=w)
        for t in range(34, 70, 10):
            for a, b in (((t, 14), (t, 26)), ((t, 74), (t, 86)), ((14, t), (26, t)), ((74, t), (86, t))):
                d.line((k * a[0], k * a[1], k * b[0], k * b[1]), fill=c, width=w)
    elif name == 'frame32':                             # 3:2 横图
        d.rectangle((k * 14, k * 26, k * 86, k * 74), outline=c, width=w)
        _txt(d, k, (50, 51), '3:2', 26, c)
    elif name == 'resume':                              # 关机进度保留
        d.arc((k * 18, k * 18, k * 82, k * 82), 40, 340, fill=c, width=w)
        d.polygon([(k * 76, k * 10), (k * 88, k * 34), (k * 64, k * 32)], fill=c)
        _txt(d, k, (50, 52), 'N', 30, c)
    elif name == 'films':                               # 所有胶片都能用
        for o, cc in ((-18, c), (18, c)):
            pass
        _can(d, k, c, w, x0=10, y0=22, x1=44, y1=86, leader=False)
        _can(d, k, c, w, x0=56, y0=22, x1=90, y1=86, leader=False)
    elif name == 'check':
        d.line((k * 22, k * 52, k * 42, k * 72), fill=c, width=w)
        d.line((k * 42, k * 72, k * 80, k * 30), fill=c, width=w)
    elif name == 'ok':
        d.rounded_rectangle((k * 18, k * 30, k * 82, k * 70), k * 20, outline=c, width=w)
        _txt(d, k, (50, 51), 'OK', 26, c)
    elif name == 'disp':
        d.rounded_rectangle((k * 12, k * 30, k * 88, k * 70), k * 20, outline=c, width=w)
        _txt(d, k, (50, 51), 'DISP', 22, c)
    elif name == 'tab_film':                            # 胶片页
        d.rounded_rectangle((k * 12, k * 30, k * 88, k * 70), k * 6, outline=c, width=w)
        d.text((k * 50, k * 51), '胶片', font=__import__('design_v8').font(int(k * 22)), fill=c, anchor='mm')
    else:
        raise KeyError(name)


def icon(name, size, color=GOLD, no=False, width=None):
    width = width or (7 if size < 50 else 6 if size < 70 else 5)   # 小图标笔画加粗
    k = SS * size / 100
    im = Image.new('RGBA', (SS * size, SS * size), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    w = max(1, int(round(width * k)))
    draw(name, d, k, color + (255,), w)
    if no:                                              # 斜杠：先挖一道暗缝，再画红线
        d.line((k * 14, k * 86, k * 86, k * 14), fill=(16, 15, 14, 255), width=w * 3)
        d.line((k * 14, k * 86, k * 86, k * 14), fill=RED + (255,), width=w)
    return im.resize((size, size), Image.LANCZOS)


NAMES = ['can', 'can36', 'can_empty', 'can_lock', 'shutter', 'half', 'advance', 'adj', 'strip36', 'play', 'menu',
         'power', 'movie', 'burst', 'timer', 'udial', 'pasm', 'raw', 'jpg', 'trash', 'card', 'folder', 'image',
         'stack', 'chip', 'frame32', 'resume', 'films', 'check', 'ok', 'disp', 'tab_film']
