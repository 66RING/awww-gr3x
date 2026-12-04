"""V11 开机加载页（方案甲）+ 标题后三个点的小动画预览。
三帧：亮点依次走到第 1、2、3 个点，每帧 400 ms；另两个点是暗灰。
固件里做法：整页 RLE 只画一次，之后只重画标题右边那一小块（三个点），见 reports/v11-plan.md 19.z。
用法：.venv/bin/python -I tools/design_loading11b.py → work/v11/开机加载页_三点动画.gif、开机加载页_三点.png
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from retext import font
from build_awww import LAB
import make_hint as MH

ON, OFF = (236, 236, 232), (78, 78, 75)
S = 8


def dots_box():
    f = font(30, 'Semibold')
    d = ImageDraw.Draw(Image.new('RGB', (10, 10)))
    x0 = 96 + d.textlength('AWWW 加载中', font=f) + 3
    b = d.textbbox((96, 146), '中', font=f)
    cy = b[3] - 5                      # 点落在字的底线附近（像省略号）
    return int(x0), int(cy)


def dots(frame, w=48, h=14):
    im = Image.new('RGB', (w * S, h * S), MH.BG)
    d = ImageDraw.Draw(im)
    for k in range(3):
        cx, cy, r = (5 + k * 15) * S, (h - 5) * S, 3 * S
        d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=ON if k == frame else OFF)
    return im.resize((w, h), Image.LANCZOS)


def page(frame):
    MH.LINES[:] = MH.V11_PAGES['loading']
    idx, pal = MH.render()
    im = Image.fromarray(MH.decode(MH.encode(idx, pal))[..., :3])
    x0, cy = dots_box()
    im.paste(dots(frame), (x0, cy - 9))
    return im


def main():
    frames = [page(k) for k in range(3)]
    out = LAB / 'work/v11/开机加载页_三点动画.gif'
    frames[0].save(out, save_all=True, append_images=frames[1:], duration=400, loop=0)
    frames[0].save(LAB / 'work/v11/开机加载页_三点.png')
    x0, cy = dots_box()
    print(out, '点区域左上', x0, cy - 9, '48x14')


def firmware():
    """固件数据：src/awww11_dots.bin = 3 帧 x 48x14 像素（R,G,B,A，和画布一样），src/awww11_dots.inc = 点区域左上角"""
    import numpy as np
    x0, cy = dots_box()
    out = bytearray()
    for k in range(3):
        a = np.asarray(dots(k), np.uint8)
        out += np.dstack([a, np.full(a.shape[:2], 255, np.uint8)]).tobytes()
    (LAB / 'src/awww11_dots.bin').write_bytes(bytes(out))
    (LAB / 'src/awww11_dots.inc').write_text(f'    .equ DOTS_X, {x0}\n    .equ DOTS_Y, {cy - 9}\n    .equ DOTS_W, 48\n    .equ DOTS_H, 14\n')
    print('点', len(out), '字节，左上', x0, cy - 9)


if __name__ == '__main__':
    if '--fw' in sys.argv:
        firmware()
    else:
        main()
