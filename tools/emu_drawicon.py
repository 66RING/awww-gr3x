"""仿真测试：用原厂 DrawIcon（0x5320A7A8）往一块 720x480 画布上画图标，再和 ICONBIN 原始像素逐字节比对。

DrawIcon(src, params)
  src    [+0] ICONBIN 像素区基址（真机上第一次用时才映射，这里直接给）  [+7] 透明色键（透明度字节等于它就不画）
  params [+0x00] 画布指针  [+0x04] 可画区域 {x,y,w,h}  [+0x14] 图标位置 {x,y,w,h}
         [+0x24] u16 图标编号  [+0x28] 旋转角度（0 / 90 / -90 / 180）
画布     [+2] 格式字节，必须是 5   [+8] 像素区地址   [+0x18] u16 行宽（像素）
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu, LAB

DRAW_ICON = 0x5320A7A8
CATALOG = 0x550020FC
ICONBIN = LAB / 'work/v1.60/sections/11_ICONBIN.bin'
ICON_BASE = 0x68000000
W, H = 720, 480


def setup(e, key=0):
    data = ICONBIN.read_bytes()
    e.map(ICON_BASE, len(data))
    e.uc.mem_write(ICON_BASE, data)
    src = e.alloc(0x20)
    e.w32(src, ICON_BASE)
    e.uc.mem_write(src + 7, bytes([key]))
    pixels = e.alloc(W * H * 4)
    surf = e.alloc(0x40)
    e.uc.mem_write(surf + 2, b'\x05')
    e.w32(surf + 8, pixels)
    e.uc.mem_write(surf + 0x18, struct.pack('<HH', W, H))
    return src, surf, pixels


def icon_info(e, icon):
    desc = e.u32(CATALOG + 4 * icon)
    wh, off = e.u32(desc), e.u32(desc + 4)
    return wh & 0xFFFF, wh >> 16, off


def draw(e, src, surf, icon, x, y, area=None, degree=0):
    w, h, _ = icon_info(e, icon)
    p = e.alloc(0x30)
    e.w32(p, surf)
    ax, ay, aw, ah = area or (x, y, w, h)
    e.uc.mem_write(p + 4, struct.pack('<4i', ax, ay, aw, ah))
    e.uc.mem_write(p + 0x14, struct.pack('<4i', x, y, w, h))
    e.uc.mem_write(p + 0x24, struct.pack('<H', icon))
    e.uc.mem_write(p + 0x28, struct.pack('<i', degree))
    e.call(DRAW_ICON, src, p)


def canvas(e, pixels):
    a = np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4)
    return a


def main():
    e = Emu()
    src, surf, pixels = setup(e)
    data = ICONBIN.read_bytes()
    ok = True
    # 几个不同尺寸的原厂图标：40x40 的图像风格图标、选择条、大背景
    tests = [(0x166, 20, 20), (0x224, 100, 20), (0x015, 20, 100), (0x241, 20, 60)]
    for icon, x, y in tests:
        e.uc.mem_write(pixels, b'\0' * (W * H * 4))
        e.asserts.clear()
        w, h, off = icon_info(e, icon)
        draw(e, src, surf, icon, x, y)
        got = canvas(e, pixels)[y:y + h, x:x + w]
        ref = np.frombuffer(data[off * 4:off * 4 + w * h * 4], np.uint8).reshape(h, w, 4)
        drawn = ref[..., 3] != 0                       # 透明度字节等于色键 0 的像素不画
        same = np.array_equal(got[drawn], ref[drawn]) and not got[~drawn].any()
        outside = canvas(e, pixels).copy(); outside[y:y + h, x:x + w] = 0
        clean = not outside.any()
        print(f'图标 {icon:#05x} {w}x{h} 位置({x},{y})：像素一致={same} 区域外未改动={clean} 断言={e.asserts}')
        ok &= same and clean and not e.asserts
    # 整屏示意：把几个图标画到一张画布上导出看看
    e.uc.mem_write(pixels, b'\0' * (W * H * 4))
    for icon, x, y in [(0x241, 20, 40), (0x166, 40, 60), (0x224, 90, 60), (0x162, 140, 60), (0x015, 40, 120)]:
        draw(e, src, surf, icon, x, y)
    out = LAB / 'work/emu'
    out.mkdir(exist_ok=True)
    Image.fromarray(canvas(e, pixels)[..., :3]).save(out / 'drawicon_canvas.png')
    print('全部通过' if ok else '有失败', '；示意图', out / 'drawicon_canvas.png')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
