"""V11 开机加载页样图：开机初期按 OK、原厂还在重画时先显示这一页，等原厂画完自动换成菜单。
做在固件里（和拷贝页一样 16 色 RLE），不动画（只显示一下就换）。出两个方案给机主挑：
  甲：和拷贝页 / 提示页同一版式（左对齐，x=96）
  乙：居中，大字 AWWW + 小字"加载中"
用法：.venv/bin/python -I tools/design_loading11.py   → work/v11/开机加载页_样图.png
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from retext import font
from build_awww import LAB

W, H = 720, 480
BG = (16, 16, 15)
GREY, WHITE, DIM = (150, 150, 146), (236, 236, 232), (110, 110, 106)


def plan_a():
    im = Image.new('RGB', (W, H), BG)
    d = ImageDraw.Draw(im)
    d.rectangle((96, 108, 124, 109), fill=GREY)
    d.text((96, 118), 'AWWW', font=font(15, 'Semibold'), fill=GREY)
    d.text((96, 146), 'AWWW 加载中', font=font(30, 'Semibold'), fill=WHITE)
    d.text((96, 214), '相机刚开机，稍等一下就好。', font=font(19, 'Regular'), fill=(200, 200, 196))
    d.text((96, 266), '加载完会自动打开，不用再按 OK。', font=font(16, 'Regular'), fill=GREY)
    return im


def plan_b():
    im = Image.new('RGB', (W, H), BG)
    d = ImageDraw.Draw(im)
    f = font(46, 'Semibold')
    t = 'AWWW'
    tw = d.textlength(t, font=f)
    d.text(((W - tw) / 2, 178), t, font=f, fill=WHITE)
    f2 = font(17, 'Regular')
    s = '加载中'
    sw = d.textlength(s, font=f2)
    d.text(((W - sw) / 2, 250), s, font=f2, fill=GREY)
    S = 8                                            # 三个点，静态（一亮两暗，看着像在走）；放大画再缩小，边缘圆
    dots = Image.new('RGB', (60 * S, 16 * S), BG)
    dd = ImageDraw.Draw(dots)
    for k, c in enumerate((WHITE, GREY, DIM)):
        cx, cy, r = (12 + k * 18) * S, 8 * S, 3.5 * S
        dd.ellipse((cx - r, cy - r, cx + r, cy + r), fill=c)
    dots = dots.resize((60, 16), Image.LANCZOS)
    im.paste(dots, (int(W / 2 - 30), 284))
    return im


def main():
    a, b = plan_a(), plan_b()
    pad, top = 24, 56
    cv = Image.new('RGB', (W * 2 + pad * 3, H + top + pad), (40, 40, 38))
    d = ImageDraw.Draw(cv)
    for i, (im, cap) in enumerate(((a, '方案甲：和拷贝页同一版式'), (b, '方案乙：居中，只写 AWWW 加载中'))):
        x = pad + i * (W + pad)
        d.text((x, 16), cap, font=font(22, 'Medium'), fill=(230, 230, 226))
        cv.paste(im, (x, top))
    out = LAB / 'work/v11/开机加载页_样图.png'
    cv.save(out)
    print(out)


if __name__ == '__main__':
    main()
