"""AWWW 提示页：卡上没有 AWWW 文件（或没插卡）时按 Fn 显示。这一页放在固件里（卡被格式化后也能显示）。

格式（src/awww_hint.bin，由 awww_view.s 用 .incbin 带进去）：
  16 个调色板项（每项 4 字节 R,G,B,A，和卡上页面的像素格式一样）
  480 行，每行若干 (个数 1..255, 调色板下标) 字节对，每行个数加起来正好 720
画的时候直接解到画布上，不另外分配内存。
另存 work/hint/hint.png（解码后的样子，给仿真比对和人看）。
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from retext import font
from build_awww import LAB

W, H = 720, 480
BG = (16, 16, 15)
LINES = [   # (文字, 字重, 字号, 颜色, 左, 顶)
    ('AWWW', 'Semibold', 15, (150, 150, 146), 96, 118),
    ('没有找到 AWWW 文件', 'Semibold', 30, (236, 236, 232), 96, 146),
    ('请把电脑上的 AWWW 文件夹拷到 SD 卡根目录，', 'Regular', 19, (200, 200, 196), 96, 214),
    ('拷好后按 Fn 再打开。', 'Regular', 19, (200, 200, 196), 96, 246),
    ('已经选好的胶片效果不受影响，可以照常拍摄。', 'Regular', 16, (140, 140, 136), 96, 298),
    ('DISP 返回', 'Medium', 15, (150, 150, 146), 96, 356),
]


def render():
    im = Image.new('RGB', (W, H), BG)
    d = ImageDraw.Draw(im)
    d.rectangle((96, 108, 96 + 28, 109), fill=(150, 150, 146))        # 标题上方一小道短线
    for text, face, size, color, x, y in LINES:
        d.text((x, y), text, font=font(size, face), fill=color)
    q = im.quantize(colors=16, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = np.array(q.getpalette()[:48], np.uint8).reshape(16, 3)
    idx = np.asarray(q)
    return idx, pal


def encode(idx, pal):
    out = bytearray(np.hstack([pal, np.full((16, 1), 255, np.uint8)]).tobytes())
    for row in idx:
        x = 0
        while x < W:
            v, n = row[x], 1
            while x + n < W and row[x + n] == v and n < 255:
                n += 1
            out += bytes((n, v))
            x += n
    return bytes(out)


def decode(data):
    pal = np.frombuffer(data[:64], np.uint8).reshape(16, 4)
    rows, i = [], 64
    for _ in range(H):
        row = []
        while len(row) < W:
            n, v = data[i], data[i + 1]
            row += [v] * n
            i += 2
        assert len(row) == W
        rows.append(row)
    assert i == len(data)
    return pal[np.array(rows)]


# V10（2026-11-28，机主选"自动拷进相机"）：提示页改文字，另加"正在拷进相机"、"没能拷进相机"两页，都放在固件里
V10_PAGES = {
    'hint': [
        ('AWWW', 'Semibold', 15, (150, 150, 146), 96, 118),
        ('没有找到 AWWW 页面', 'Semibold', 30, (236, 236, 232), 96, 146),
        ('请把电脑上的 AWWW 文件夹拷到 SD 卡根目录，', 'Regular', 19, (200, 200, 196), 96, 214),
        ('拷好后按 OK 再打开；第一次打开会自动拷进相机。', 'Regular', 19, (200, 200, 196), 96, 246),
        ('已经选好的胶片效果不受影响，可以照常拍摄。', 'Regular', 16, (140, 140, 136), 96, 298),
        ('DISP 返回', 'Medium', 15, (150, 150, 146), 96, 356),
    ],
    'copy': [
        ('AWWW', 'Semibold', 15, (150, 150, 146), 96, 118),
        ('正在把页面拷进相机', 'Semibold', 30, (236, 236, 232), 96, 146),
        ('只需要这一次，大约 10 秒，请不要关机、不要拔卡。', 'Regular', 19, (200, 200, 196), 96, 214),
        ('拷好以后换卡、格式化 SD 卡都不影响 AWWW。', 'Regular', 19, (200, 200, 196), 96, 246),
        ('如果一直停在这一页，按一下 OK。', 'Regular', 16, (140, 140, 136), 96, 298),
    ],
    'fail': [
        ('AWWW', 'Semibold', 15, (150, 150, 146), 96, 118),
        ('没能拷进相机', 'Semibold', 30, (236, 236, 232), 96, 146),
        ('机内存储空间可能不够（需要约 36 MB），或者卡被拔出了。', 'Regular', 19, (200, 200, 196), 96, 214),
        ('这次先从 SD 卡上读；下次开机再打开时会重试。', 'Regular', 19, (200, 200, 196), 96, 246),
        ('OK 继续　　DISP 返回', 'Medium', 15, (150, 150, 146), 96, 356),
    ],
}


# V11（2026-11-28，机主选方案甲）：开机加载页，开机初期原厂还在重画时按 OK 先显示，原厂画完自动换成菜单
V11_PAGES = {
    'loading': [
        ('AWWW', 'Semibold', 15, (150, 150, 146), 96, 118),
        ('AWWW 加载中', 'Semibold', 30, (236, 236, 232), 96, 146),
        ('相机刚开机，稍等一下就好。', 'Regular', 19, (200, 200, 196), 96, 214),
        ('加载完会自动打开，不用再按 OK。', 'Regular', 16, (150, 150, 146), 96, 266),
    ],
}


if __name__ == '__main__' and '--v11' in sys.argv:
    for key, lines in V11_PAGES.items():
        LINES[:] = lines
        idx, pal = render()
        data = encode(idx, pal)
        (LAB / f'src/awww11_{key}.bin').write_bytes(data)
        Image.fromarray(decode(data)[..., :3]).save(LAB / f'work/hint/{key}11.png')
        print(key, len(data), '字节')
    sys.exit(0)


if __name__ == '__main__' and '--v10' in sys.argv:
    for key, lines in V10_PAGES.items():
        LINES[:] = lines
        idx, pal = render()
        data = encode(idx, pal)
        (LAB / f'src/awww10_{key}.bin').write_bytes(data)
        Image.fromarray(decode(data)[..., :3]).save(LAB / f'work/hint/{key}10.png')
        print(key, len(data), '字节')
    sys.exit(0)


if __name__ == '__main__':
    # --v9：V9 起 OK 打开菜单（机主 V8 真机："不应该是按 Fn 再打开，是按 OK"），另存 src/awww9_hint.bin，V8 那份不动
    v9 = '--v9' in sys.argv
    if v9:
        LINES[3] = ('拷好后按 OK 再打开。',) + LINES[3][1:]
    idx, pal = render()
    data = encode(idx, pal)
    (LAB / ('src/awww9_hint.bin' if v9 else 'src/awww_hint.bin')).write_bytes(data)
    rgba = decode(data)
    Image.fromarray(rgba[..., :3]).save(LAB / ('work/hint/hint9.png' if v9 else 'work/hint/hint.png'))
    print('提示页', len(data), '字节')
