"""V19 方向 B 样张：AWWW 相机四页照质感页版式（左边小行、右边一张黑白样片讲效果、下面一句话）。
样片用质感页那四张黑白图（design_v8.V49_TEX）。只出预览，不进固件。
输出 work/v19/方案B_AWWW相机.png
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageOps

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import design_v11 as D11
import design_cam13 as C
from build_awww import LAB

SW, SH = D.SAMPLE                       # 364 x 242
SX, SY = 332, 76
DIN = D.STAMP_FONT
AMBER = (232, 150, 60)


def sample(key):
    with Image.open(D.V49_TEX / f'{key}.png') as im:
        return ImageOps.fit(im.convert('L'), (SW, SH), Image.LANCZOS).convert('RGB')


def sprockets(d, x0, x1, y, h, pitch=14, w=8):
    for x in range(x0 + 6, x1 - w, pitch):
        d.rounded_rectangle((x, y, x + w, y + h), 2, fill=(200, 192, 180))


def film_frame(photo, num, w=SW, h=SH, edge=True):
    """一格 135 胶片：上下黑边带齿孔，下边橙色片边字（像柯达片边）"""
    band = 32
    im = Image.new('RGB', (w, h), (10, 9, 8))
    inner = ImageOps.fit(photo, (w - 12, h - 2 * band), Image.LANCZOS)
    im.paste(inner, (6, band))
    d = ImageDraw.Draw(im)
    sprockets(d, 0, w, 4, 10)                          # 齿孔贴外边
    sprockets(d, 0, w, h - 14, 10)
    if edge:                                           # 片边字：齿孔和画面之间那条窄缝里
        f = ImageFont.truetype(DIN, 12)
        d.text((12, band - 4), f'{num}', font=f, fill=AMBER, anchor='ls')
        d.text((w - 12, band - 4), 'AWWW 400', font=f, fill=AMBER, anchor='rs')
        d.text((w // 2, h - band + 14), f'{num}A', font=f, fill=AMBER, anchor='ms')
    return im


def page(item):
    im, d = D.new_page()
    C.header(d, 0)
    for k, name in enumerate(C.ITEMS):
        y = D11.ROW_Y0 + k * D11.ROW_PITCH
        D11.small_row(d, (D.M, y, 304, y + D11.ROW_H), name, k == item, '开' if (k == item == 0) else None)
    if item == 0:                                       # 相机开关：取景变成一格胶片
        pic = film_frame(sample('stamp'), 12)
        note, sub = '打开后，每一张都是胶片上的一格。', '一卷 36 张，拍一张过一张。'
    elif item == 1:                                     # 当前胶卷：卷盒 + 进度
        pic = sample('grain')
        a = np.asarray(pic, float)
        ramp = np.clip((np.arange(SW) - 60) / 200, 0, 1)[None, :, None]
        pic = Image.fromarray((a * (.35 + .65 * ramp)).astype(np.uint8))
        can = C.can_img(5, 190)
        pic.paste(can, (18, (SH - can.height) // 2 + 4), can)
        dd = ImageDraw.Draw(pic)
        big, small = ImageFont.truetype(DIN, 64), ImageFont.truetype(DIN, 28)
        tw = big.getlength('12')
        dd.text((SW - 24 - small.getlength(' / 36'), SH - 22), ' / 36', font=small, fill=(220, 212, 200), anchor='ls')
        dd.text((SW - 24 - small.getlength(' / 36') - tw, SH - 22), '12', font=big, fill=(248, 244, 236), anchor='ls')
        note, sub = '已拍 12 张，还剩 24 张。', '拍满 36 张，这一卷就能回看了。'
    elif item == 2:                                     # 怎么拍：拍完这一格 → 右拨 ADJ → 下一格空着
        src = sample('hdf')
        strip = Image.new('RGB', (SW, SH), (10, 9, 8))
        fw = 236
        f1 = film_frame(src, 12, fw, SH)
        f2 = film_frame(Image.new('RGB', (10, 10), (34, 32, 29)), 13, fw, SH, edge=False)
        strip.paste(f1, (-60, 0))
        strip.paste(f2, (-60 + fw + 4, 0))
        dd = ImageDraw.Draw(strip)
        cx = -60 + fw + 4 + fw // 2 - 50
        f = D.font(20, 'Semibold')
        dd.text((cx + 50, SH // 2 - 6), 'ADJ', font=ImageFont.truetype(DIN, 30), fill=D.GOLD, anchor='ms')
        dd.line((cx + 14, SH // 2 + 14, cx + 80, SH // 2 + 14), fill=D.GOLD, width=3)
        dd.polygon([(cx + 88, SH // 2 + 14), (cx + 76, SH // 2 + 7), (cx + 76, SH // 2 + 21)], fill=D.GOLD)
        pic = strip
        note, sub = '拍一张，右拨 ADJ 过一张。', '没过片时快门按不下去。'
    else:                                               # 拍摄规则：没拍满 = 还是一卷没冲的底片
        y = np.asarray(sample('aspect').convert('L'), float) / 255
        neg = 1 - y
        rgb = np.stack([neg * .86 + .10, neg * .62 + .07, neg * .42 + .04], -1)   # 负片的橙色片基
        pic = Image.fromarray((np.clip(rgb, 0, 1) * 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(.6))
        dd = ImageDraw.Draw(pic)
        dd.rounded_rectangle((SW // 2 - 110, SH // 2 - 30, SW // 2 + 110, SH // 2 + 30), 8, fill=(16, 15, 14))
        dd.text((SW // 2, SH // 2 + 8), '拍满 36 张才冲洗', font=D.font(20, 'Semibold'), fill=D.GOLD, anchor='ms')
        note, sub = '拍满之前不能回放，进不了原厂菜单。', '连拍、自拍定时、录像都会关掉。'
    im.paste(pic, (SX, SY))
    d = ImageDraw.Draw(im)
    d.rectangle((SX - 1, SY - 1, SX + SW, SY + SH), outline=D.PANEL_LINE)
    d.text((D.M, 360), note, font=D.font(D11.NOTE_FONT, 'Medium'), fill=D.GOLD, anchor='ls')
    d.text((D.M, 388), sub, font=D.font(D11.NOTE2_FONT, 'Medium'), fill=D.TEXT2, anchor='ls')
    foot = [('↑↓', '选条目'), ('ADJ', '切页'), ('DISP', '返回')]
    if item == 0:
        foot.insert(1, ('←→', '开 / 关'))
    D.footer(d, foot)
    return im


def main():
    pages = [page(k) for k in range(4)]
    W, H = 720, 480
    sheet = Image.new('RGB', (W * 2 + 24, H * 2 + 24), (12, 11, 10))
    for k, p in enumerate(pages):
        sheet.paste(p, ((k % 2) * (W + 24), (k // 2) * (H + 24)))
    out = LAB / 'work/v19/方案B_AWWW相机.png'
    sheet.save(out)
    print(out.relative_to(LAB))


if __name__ == '__main__':
    main()
