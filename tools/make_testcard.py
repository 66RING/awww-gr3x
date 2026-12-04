"""第一版上机测试卡（固件里，16 色游程，格式同 tools/make_hint.py）：src/v1_card.bin，预览 work/v1/testcard.png。

用来在真机上确认两件事：画面能不能出来；画布字节 R,G,B 的顺序到屏幕上对不对（红绿蓝三块要按标签显示成红、绿、蓝）。
调色板固定：底色、纯红、纯绿、纯蓝、白，其余 11 级灰给文字抗锯齿——色块颜色不经过量化，一个字节都不偏。
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from make_hint import encode, decode
from retext import font

W, H = 720, 480
BG = (16, 16, 15)
FIXED = [BG, (255, 0, 0), (0, 255, 0), (0, 0, 255), (255, 255, 255)]
GRAYS = [tuple([int(v)] * 3) for v in np.linspace(40, 236, 11)]
PAL = np.array(FIXED + GRAYS, np.uint8)


def render():
    im = Image.new('RGB', (W, H), BG)
    d = ImageDraw.Draw(im)
    d.text((60, 46), 'AWWW 上机测试 1', font=font(30, 'Semibold'), fill=(236, 236, 236))
    d.text((60, 92), '能看到这一页，说明菜单能在取景画面上显示。', font=font(18, 'Regular'), fill=(200, 200, 200))
    blocks = [('红 R', 1), ('绿 G', 2), ('蓝 B', 3), ('白', 4)]
    for k, (label, ci) in enumerate(blocks):
        x = 60 + k * 152
        d.rectangle((x, 150, x + 132, 282), fill=FIXED[ci])
        d.text((x, 292), label, font=font(20, 'Semibold'), fill=(236, 236, 236))
    d.text((60, 344), '请对照：上面四块应依次是 红、绿、蓝、白。', font=font(18, 'Regular'), fill=(200, 200, 200))
    d.text((60, 374), '如果红和蓝对调了，拍一张照片发回来。', font=font(18, 'Regular'), fill=(200, 200, 200))
    d.text((60, 424), 'DISP 返回', font=font(16, 'Medium'), fill=(150, 150, 150))
    a = np.asarray(im).astype(int)
    # 最近色：色块区域先按固定色精确匹配，其余（文字）按亮度最近的灰
    dist = ((a[:, :, None, :] - PAL[None, None].astype(int)) ** 2).sum(-1)
    idx = dist.argmin(-1).astype(np.uint8)
    return idx


if __name__ == '__main__':
    idx = render()
    data = encode(idx, PAL)
    (LAB / 'src/v1_card.bin').write_bytes(data)
    out = LAB / 'work/v1'
    out.mkdir(parents=True, exist_ok=True)
    rgba = decode(data)
    Image.fromarray(rgba[..., :3]).save(out / 'testcard.png')
    for name, (x, y) in {'红': (100, 200), '绿': (252, 200), '蓝': (404, 200), '白': (556, 200)}.items():
        assert tuple(rgba[y, x, :3]) == FIXED[['红', '绿', '蓝', '白'].index(name) + 1], name
    print('测试卡', len(data), '字节，色块颜色精确')
