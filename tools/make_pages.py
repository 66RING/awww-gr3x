"""AWWW 卡上页面：720x480 PNG → 256 色 + 逐行游程编码的定长文件 C:\\AWWW\\RnnA.AWP。

为什么：原来每页是 720x480x4 = 1,382,400 字节的原始像素，翻一页要读 1.35MB、占 1.35MB 内存。
GR1 的胶片页是 16 色，所以翻得快；我们的页面是写实渲染（渐变多），16 色会出色带、桶身颜色丢失，
256 色肉眼看不出差别，每页约 145KB（约小 9 倍）。

文件格式（小端）：
  0x000  "AWP1"
  0x004  256 个调色板项，每项 4 字节 R,G,B,A（A=255，和画布像素格式一样）
  0x404  480 行，每行若干 (个数 1..255, 调色板下标) 字节对，每行个数加起来正好 720
  之后补 0 到 PAGE_FILE 字节（所有页一样大，固件按这个大小一次读进来）
画的时候 awww_draw 直接解到画布上，不另外解出整页。解码器对每一行、每一对都检查边界，
文件坏了只会少画，不会写出画布。

PAGE_FILE 写进 src/awww_pages.inc（.equ），汇编时带进去；页面变大超过它时这里会报错，需要改 HEADROOM 再生成。
用法：.venv/bin/python -I tools/make_pages.py [输出目录，默认 work/awww_card]
      .venv/bin/python -I tools/make_pages.py --v8   （V8 新版式：work/pages720/v8 → work/awww_card_v8/AWWW、src/awww8_pages.inc、work/pages_awp_v8）
输出：<目录>/AWWW/RnnA.AWP、AnnA.AWP；work/pages_awp/RnnA.png（解码后的样子，给仿真比对和人看）
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

W, H = 720, 480
MAGIC = b'AWP1'
HEADER = 4 + 256 * 4
SRC = LAB / 'work/pages720/tuned'
PREVIEW = LAB / 'work/pages_awp'
INC = LAB / 'src/awww_pages.inc'
STEP = 4096
HEADROOM = 16 * 1024        # 给以后改页面留的余量


def quantize(rgb):
    im = Image.fromarray(rgb)
    q = im.quantize(colors=256, method=Image.Quantize.MEDIANCUT, kmeans=4, dither=Image.Dither.NONE)
    pal = np.array(q.getpalette()[:768], np.uint8).reshape(-1, 3)
    pal = np.vstack([pal, np.zeros((256 - len(pal), 3), np.uint8)])
    return np.asarray(q), pal


def encode(idx, pal):
    out = bytearray(MAGIC)
    out += np.hstack([pal, np.full((256, 1), 255, np.uint8)]).tobytes()
    for row in idx:
        # 每行切成等值段，长段再按 255 切
        cut = np.flatnonzero(np.diff(row)) + 1
        starts = np.r_[0, cut]
        ends = np.r_[cut, W]
        for s, e in zip(starts, ends):
            v = int(row[s])
            n = int(e - s)
            while n:
                k = min(n, 255)
                out += bytes((k, v))
                n -= k
    return bytes(out)


def decode(data):
    assert data[:4] == MAGIC
    pal = np.frombuffer(data[4:HEADER], np.uint8).reshape(256, 4)
    out = np.empty((H, W), np.uint8)
    i = HEADER
    for y in range(H):
        x = 0
        while x < W:
            n, v = data[i], data[i + 1]
            assert 0 < n <= W - x
            out[y, x:x + n] = v
            x += n
            i += 2
    assert not any(data[i:]), '游程之后应该全是补零'
    return pal[out]


CARD_OUT = LAB / 'work/awww_card/AWWW'
V8 = dict(dst=LAB / 'work/awww_card_v8', src=LAB / 'work/pages720/v8', inc=LAB / 'src/awww8_pages.inc',
          preview=LAB / 'work/pages_awp_v8')
CARD_OUT_V8 = V8['dst'] / 'AWWW'


def load(name, card=CARD_OUT):
    """给仿真用：(卡上文件字节, 解码后应出现在画布上的 720x480x4 像素)"""
    data = (card / f'{name}.AWP').read_bytes()
    return data, decode(data)


def page_names(src=SRC):
    return sorted(p.stem for p in src.glob('[RAS][0-9][0-9][A-H].png'))


def build(dst=LAB / 'work/awww_card', src=SRC, inc=INC, preview=PREVIEW):
    SRC, INC, PREVIEW = src, inc, preview
    folder = Path(dst) / 'AWWW'
    folder.mkdir(parents=True, exist_ok=True)
    PREVIEW.mkdir(parents=True, exist_ok=True)
    enc, stats = {}, []
    for name in page_names(SRC):
        rgb = np.asarray(Image.open(SRC / f'{name}.png').convert('RGB'))
        enc[name] = encode(*quantize(rgb))
    biggest = max(len(b) for b in enc.values())
    size = -(-(biggest + HEADROOM) // STEP) * STEP
    INC.write_text('@ tools/make_pages.py 生成，别手改；改了要重新汇编固件，卡上的页面也要一起换\n'
                   f'    .equ PAGE_FILE, {size}          @ 卡上每页 .AWP 文件的大小\n')
    for name, b in enc.items():
        data = b + bytes(size - len(b))
        (folder / f'{name}.AWP').write_bytes(data)
        rgba = decode(data)
        Image.fromarray(rgba[..., :3]).save(PREVIEW / f'{name}.png')
        src = np.asarray(Image.open(SRC / f'{name}.png').convert('RGB')).astype(int)
        err = np.abs(rgba[..., :3].astype(int) - src)
        stats.append((name, len(b), err.mean(), err.max()))
    return size, stats


if __name__ == '__main__':
    size, stats = build(**V8) if '--v8' in sys.argv else build(*sys.argv[1:])
    for name, n, me, mx in stats:
        print(f'{name}  游程 {n:7d} 字节  平均误差 {me:.2f}  最大 {mx}')
    sizes = [s[1] for s in stats]
    print(f'{len(stats)} 页，每页文件 {size} 字节（原来 {W * H * 4}，小 {W * H * 4 / size:.1f} 倍）；'
          f'游程 {min(sizes)}–{max(sizes)}，平均误差中位 {np.median([s[2] for s in stats]):.2f}')
