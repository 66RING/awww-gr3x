import sys
from PIL import Image, ImageDraw, ImageFont
src, out = sys.argv[1], sys.argv[2]
F = '/System/Library/Fonts/Hiragino Sans GB.ttc'
f = lambda s, i=0: ImageFont.truetype(F, s, index=i)
im = Image.open(src); im.draft('RGB', (1500, 1000)); im = im.convert('RGB').resize((1500, 1000), Image.LANCZOS)
k = 1500 / 6000
CASES = [('2.35:1', (0, 720, 6000, 2560)), ('1:1', (1000, 0, 4000, 4000)), ('4:5（竖）', (1392, 0, 3200, 4000))]
W, H = 1900, 120 + len(CASES) * 560 + 140
c = Image.new('RGB', (W, H), (236, 236, 240)); d = ImageDraw.Draw(c)
d.text((60, 36), 'V23 照片画幅：遮幅 → 真裁切（对照图，未出固件）', font=f(44, 1), fill=(29, 29, 31))
cols = [(60, '现在 V22：尺寸不变，画幅外涂黑'), (990, 'V23：编码前直接裁成画幅尺寸')]
for x, t in cols:
    d.text((x, 120), t, font=f(30, 1), fill=(168, 130, 63))
BOX = (860, 470)
def fit(img):
    r = min(BOX[0] / img.width, BOX[1] / img.height)
    return img.resize((round(img.width * r), round(img.height * r)), Image.LANCZOS)
for i, (name, (x0, y0, w, h)) in enumerate(CASES):
    top = 180 + i * 560
    bx = [int(v * k) for v in (x0, y0, x0 + w, y0 + h)]
    bar = Image.new('RGB', im.size, (0, 0, 0)); bar.paste(im.crop(bx), bx[:2])
    crop = im.crop(bx)
    for (x, _), img, size in [(cols[0], bar, '6000×4000'), (cols[1], crop, f'{w}×{h}')]:
        t = fit(img); ox = x + (BOX[0] - t.width) // 2; oy = top + (BOX[1] - t.height) // 2
        d.rectangle([ox - 3, oy - 3, ox + t.width + 2, oy + t.height + 2], outline=(150, 150, 156), width=2)
        c.paste(t, (ox, oy))
        d.text((x, top + BOX[1] + 14), f'{name}　文件 {size}', font=f(26), fill=(66, 66, 69))
d.text((60, H - 110), '灰框 = 文件本身的边界。左边在电脑上看是一张 3:2 的图，黑边是图的一部分；右边文件就是画幅比例，没有黑边。', font=f(24), fill=(110, 110, 115))
d.text((60, H - 70), '时间戳会画在裁切后的画面右下角。相机回放时屏幕是 3:2，右边这种图会由相机自己在两侧或上下留黑显示。', font=f(24), fill=(110, 110, 115))
c.save(out, quality=92)
