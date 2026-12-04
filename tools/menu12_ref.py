"""src/menu12.c 的电脑版（本机 clang 编成动态库，ctypes 调）：固件里跑的结果要和它逐像素相同；
另外拿它在卡上页面底版（work/pages720/v12 的 C2B、G1A…）上画出来，和定稿预览（tools/design_cam12.py 的画法）比，差别要小。
用法：.venv/bin/python -I tools/menu12_ref.py   → work/v12/AWWW相机/固件叠加_对照.png
"""
import ctypes
import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB

SRC = LAB / 'src/menu12.c'
PAGES = LAB / 'work/pages720/v12'
_lib = None


def lib():
    global _lib
    if _lib is None:
        so = Path(tempfile.mkdtemp()) / 'menu12.dylib'
        subprocess.run(['xcrun', 'clang', '-O2', '-shared', '-I', str(LAB / 'src'), '-o', str(so), str(SRC)], check=True)
        _lib = ctypes.CDLL(str(so))
    return _lib


def art():
    return (LAB / 'src/menu12_art.bin').read_bytes()


def canvas(page):
    a = np.asarray(Image.open(PAGES / f'{page}.png').convert('RGB')).astype(np.uint32)
    return np.ascontiguousarray(a[..., 0] | (a[..., 1] << 8) | (a[..., 2] << 16) | (255 << 24), dtype=np.uint32)


def to_img(px):
    return Image.fromarray(np.dstack([px & 255, (px >> 8) & 255, (px >> 16) & 255]).astype(np.uint8))


def ptr(a):
    return a.ctypes.data_as(ctypes.c_void_p)


def cam(page, count, wait, film=None):
    px = canvas(page)
    L, A = lib(), art()
    if film:
        c = (PAGES / f'K{film:02d}A.CAN').read_bytes()
        L.menu_blocks(ptr(px), 720, c, len(c))
    if page == 'C02B':
        L.menu_cam(ptr(px), 720, A, len(A), count, wait)
    return px


def sd(page, idx, total, conf, name=b'', thumb=None, left_sel=1):
    px = canvas(page)
    L, A = lib(), art()
    L.menu_sd_left(ptr(px), 720, A, len(A), conf, left_sel)
    if page.startswith('G01'):
        L.menu_sd(ptr(px), 720, A, len(A), idx, total, conf, name, len(name), thumb, len(thumb) if thumb else 0)
    return px


def thumb_file(key):
    import design_cam12 as C
    a = np.asarray(C.sd_photo(key, 300, 200).convert('RGB'))
    import struct
    return b'AWC1' + struct.pack('<4H', 312, 140, 300, 200) + a.tobytes() + bytes(8)


def main():
    import design_cam12 as C
    shots = [
        ('C2B 待拍摄 12', cam('C02B', 12, 0, 5), C.page(1, True, 'ready')),
        ('C2B 待过片 12', cam('C02B', 12, 1, 5), C.page(1, True, 'wait')),
        ('C2C 已拍满', cam('C02C', 36, 0, 5), C.page(1, True, 'full')),
        ('G1B 第 3 张（已配置）', sd('G01B', 3, 11, 3, b'R001251.JPG', thumb_file(C.SD_PICS[3 % 4])), C.sd_page(0, 3, 11, 3)),
        ('G1A 第 5 张', sd('G01A', 5, 11, 3, b'R001265.JPG', thumb_file(C.SD_PICS[5 % 4])), C.sd_page(0, 5, 11, 3)),
        ('G1A 原厂', sd('G01A', 0, 11, 3), C.sd_page(0, 0, 11, 3)),
        ('G1C 没有图', sd('G01C', 0, 1, 0), C.sd_page(0, 0, 1, 0)),
        ('G1A 长文件名', sd('G01A', 7, 21, 0, b'IMG_20240101_123456789_very_long_name.jpeg', thumb_file('aspect')), None),
        ('G2A 左栏', sd('G02A', 0, 0, 12, left_sel=0), None),
    ]
    sheet = Image.new('RGB', (1440, 516 * len(shots)), (10, 10, 10))
    d = ImageDraw.Draw(sheet)
    import design_v8 as D
    for k, (name, px, ref) in enumerate(shots):
        im = to_img(px)
        sheet.paste(im, (0, 516 * k + 36))
        msg = name
        if ref is not None:
            sheet.paste(ref, (720, 516 * k + 36))
            diff = np.abs(np.asarray(im).astype(int) - np.asarray(ref.convert('RGB')).astype(int))
            msg += f'   和预览平均差 {diff.mean():.2f}，差 > 40 的像素 {(diff.max(2) > 40).sum()}'
        d.text((10, 516 * k + 26), msg, font=D.font(20, 'Medium'), fill=(220, 210, 190), anchor='ls')
        print(msg)
    out = LAB / 'work/v12/AWWW相机/固件叠加_对照.png'
    sheet.save(out)
    print(out)


if __name__ == '__main__':
    main()
