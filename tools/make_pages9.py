"""V9 卡上页面：work/pages720/v9/*.png → C:\\AWWW\\xxxx.AWP（AWP2 格式），work/awww_card_v9/AWWW。

AWP1（V7 / V8，tools/make_pages.py）整页 256 色、不抖动：桶图和样片这种写实画面出色带、颜色偏（机主 V8 真机："看着比较脏，
桶的清晰度感觉都有点低"）。AWP2 = AWP1 + 原色块：
  0x000  "AWP2"
  0x004  256 个调色板项（R,G,B,A=255）
  0x404  480 行游程（同 AWP1：每行若干 (个数 1..255, 下标)，每行加起来正好 720）——原色块那几块在这里填成页面底色
  之后   原色块若干：u16 x, y, w, h，再 w*h*3 字节 R,G,B（逐行）；w = 0 结束（文件末尾补的 0 正好就是结束）
  之后补 0 到 PAGE_FILE（所有页一样大，固件按这个大小一次读进来）
固件 awww_draw：先解游程，再按块原样复制（每块检查 x+w ≤ 720、y+h ≤ 480、数据不超出文件），再盖叠加图。
PAGE_FILE 写进 src/awww9_pages.inc。
用法：.venv/bin/python -I tools/make_pages9.py
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from make_pages import quantize, W, H, STEP

MAGIC = b'AWP2'
HEADER = 4 + 256 * 4
SRC = LAB / 'work/pages720/v9'
DST = LAB / 'work/awww_card_v9/AWWW'
INC = LAB / 'src/awww9_pages.inc'
PREVIEW = LAB / 'work/pages_awp_v9'
PAGE_BG = (16, 15, 14)
HEADROOM = 8 * 1024
LIMIT = 512 * 1024              # 原厂 TryLoadBytes 用的小内存池单块上限（V9 方案）


def rle(idx):
    out = bytearray()
    for row in idx:
        cut = np.flatnonzero(np.diff(row)) + 1
        for s, e in zip(np.r_[0, cut], np.r_[cut, W]):
            v, n = int(row[s]), int(e - s)
            while n:
                k = min(n, 255)
                out += bytes((k, v))
                n -= k
    return out


def encode(rgb, blocks):
    flat = rgb.copy()
    for x, y, w, h in blocks:
        flat[y:y + h, x:x + w] = PAGE_BG
    idx, pal = quantize(flat)
    out = bytearray(MAGIC)
    out += np.hstack([pal, np.full((256, 1), 255, np.uint8)]).tobytes()
    out += rle(idx)
    for x, y, w, h in blocks:
        out += struct.pack('<4H', x, y, w, h) + rgb[y:y + h, x:x + w].tobytes()
    return bytes(out)


def decode(data):
    """→ 720x480x4（R,G,B,A），和固件画到画布上的一样；坏文件按固件的规矩少画（这里直接断言）"""
    magic = data[:4]
    assert magic in (b'AWP1', MAGIC)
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
    img = pal[out].copy()
    if magic == MAGIC:
        while i + 8 <= len(data):
            x, y, w, h = struct.unpack_from('<4H', data, i)
            if w == 0:
                break
            i += 8
            assert x + w <= W and y + h <= H and i + w * h * 3 <= len(data)
            img[y:y + h, x:x + w, :3] = np.frombuffer(data, np.uint8, w * h * 3, i).reshape(h, w, 3)
            i += w * h * 3
    assert not any(data[i:]), '数据之后应该全是补零'
    return img


def load(name, card=DST):
    data = (card / f'{name}.AWP').read_bytes()
    return data, decode(data)


def build():
    blocks = json.loads((SRC / 'blocks.json').read_text())
    DST.mkdir(parents=True, exist_ok=True)
    for p in DST.glob('*.AWP'):
        p.unlink()
    PREVIEW.mkdir(parents=True, exist_ok=True)
    enc = {}
    for name in sorted(blocks):
        rgb = np.asarray(Image.open(SRC / f'{name}.png').convert('RGB'))
        enc[name] = encode(rgb, [tuple(b) for b in blocks[name]])
    biggest = max(len(b) for b in enc.values())
    size = -(-(biggest + HEADROOM) // STEP) * STEP
    assert size <= LIMIT, (size, LIMIT)
    INC.write_text('@ tools/make_pages9.py 生成，别手改；改了要重新汇编固件，卡上的页面也要一起换\n'
                   f'    .equ PAGE_FILE, {size}          @ 卡上每页 .AWP 文件的大小（AWP2）\n')
    stats = []
    for name, b in enc.items():
        data = b + bytes(size - len(b))
        (DST / f'{name}.AWP').write_bytes(data)
        rgba = decode(data)
        Image.fromarray(rgba[..., :3]).save(PREVIEW / f'{name}.png')
        src = np.asarray(Image.open(SRC / f'{name}.png').convert('RGB')).astype(int)
        err = np.abs(rgba[..., :3].astype(int) - src)
        stats.append((name, len(b), err.mean(), err.max()))
    return size, stats


if __name__ == '__main__':
    size, stats = build()
    for name, n, me, mx in stats:
        print(f'{name}  {n:7d} 字节  平均误差 {me:.2f}  最大 {mx}')
    print(f'{len(stats)} 页，每页文件 {size} 字节；数据 {min(s[1] for s in stats)}–{max(s[1] for s in stats)}，'
          f'平均误差最大 {max(s[2] for s in stats):.2f}')
