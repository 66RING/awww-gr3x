"""V2（一卷胶片）的两张卡片（固件里，16 色游程，格式同 tools/make_hint.py）：src/v2_off.bin（没选用）、src/v2_on.bin（已选用）。
预览在 work/v2/。调色板：底色、强调色（Portra 暖橙）、选中绿、白，其余 12 级灰给文字抗锯齿。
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
ACCENT = (232, 150, 60)
GREEN = (70, 200, 110)
FIXED = [BG, ACCENT, GREEN, (255, 255, 255)]
GRAYS = [tuple([int(v)] * 3) for v in np.linspace(40, 236, 12)]
PAL = np.array(FIXED + GRAYS, np.uint8)


def render(on):
    im = Image.new('RGB', (W, H), BG)
    d = ImageDraw.Draw(im)
    d.text((60, 40), 'AWWW 上机测试 2 · 一卷胶片', font=font(26, 'Semibold'), fill=(236, 236, 236))
    d.rectangle((60, 96, 66, 176), fill=ACCENT)
    d.text((84, 96), 'Kodak Portra 400', font=font(40, 'Semibold'), fill=(255, 255, 255))
    d.text((86, 148), '人像、肤色、柔和暖调', font=font(18, 'Regular'), fill=(190, 190, 190))
    if on:
        d.rounded_rectangle((60, 206, 340, 256), 10, fill=GREEN)
        d.line((80, 232, 90, 243, 110, 218), fill=BG, width=5)
        d.text((122, 216), '已选用', font=font(24, 'Semibold'), fill=BG)
        d.text((60, 280), '现在回到取景拍一张，颜色应该和"标准"不同。', font=font(18, 'Regular'), fill=(210, 210, 210))
        d.text((60, 310), '相机菜单和照片信息里仍显示"标准"，这是正常的。', font=font(18, 'Regular'), fill=(170, 170, 170))
        d.text((60, 370), 'OK  取消选用（回到标准）', font=font(20, 'Medium'), fill=(236, 236, 236))
    else:
        d.rounded_rectangle((60, 206, 340, 256), 10, outline=(120, 120, 120), width=2)
        d.text((80, 216), '未选用', font=font(24, 'Semibold'), fill=(170, 170, 170))
        d.text((60, 280), '按 OK 选用这卷胶片，之后拍的照片都带它的色调。', font=font(18, 'Regular'), fill=(210, 210, 210))
        d.text((60, 310), '在相机菜单里换任何图像模式，胶片会自动取消。', font=font(18, 'Regular'), fill=(170, 170, 170))
        d.text((60, 370), 'OK  选用', font=font(20, 'Medium'), fill=(236, 236, 236))
    d.text((60, 410), 'DISP 返回', font=font(16, 'Medium'), fill=(150, 150, 150))
    a = np.asarray(im).astype(int)
    dist = ((a[:, :, None, :] - PAL[None, None].astype(int)) ** 2).sum(-1)
    return dist.argmin(-1).astype(np.uint8)


if __name__ == '__main__':
    out = LAB / 'work/v2'
    out.mkdir(parents=True, exist_ok=True)
    for name, on in (('v2_off', False), ('v2_on', True)):
        data = encode(render(on), PAL)
        (LAB / f'src/{name}.bin').write_bytes(data)
        Image.fromarray(decode(data)[..., :3]).save(out / f'{name}.png')
        print(name, len(data), '字节')
