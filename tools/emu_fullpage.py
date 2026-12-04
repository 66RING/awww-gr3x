"""仿真测试：用原厂 DrawIcon 画一整页 AWWW 页面（720x480）。

做法：页面像素（R,G,B,A 每像素 4 字节，A=255）放在 ICONBIN 后面的内存里，造一个
720x480 的图标描述 {h<<16|w, 像素偏移/4}，在仿真内存里临时把一个原厂图标编号的目录项指向它，
再让 DrawIcon 按这个编号画。只改仿真内存，固件文件不动。

这证明"把一页当成一个大图标来画"在原厂绘制代码里走得通；真正实现时编号要放在 0x29E 之后
（gr3-film-mods 在 GR III 上验证过的做法），不会占用原厂图标。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu, LAB
from emu_drawicon import CATALOG, ICON_BASE, ICONBIN, W, H, canvas, draw, setup

BORROW = 0x241          # 临时借用的编号（680x400 背景框），只在仿真内存里改


def main(pages=('R08A', 'S05D', 'A01A')):
    e = Emu()
    src, surf, pixels = setup(e)
    size = len(ICONBIN.read_bytes())
    page_addr = ICON_BASE + ((size + 0xFFF) & ~0xFFF)
    e.map(page_addr, W * H * 4)
    desc = e.alloc(8)
    e.w32(desc, (H << 16) | W)
    e.w32(desc + 4, (page_addr - ICON_BASE) // 4)
    e.w32(CATALOG + 4 * BORROW, desc)
    out = LAB / 'work/emu'
    ok = True
    for name in pages:
        rgb = np.asarray(Image.open(LAB / f'work/pages720/tuned/{name}.png').convert('RGB'))
        rgba = np.dstack([rgb, np.full((H, W), 255, np.uint8)])
        e.uc.mem_write(page_addr, rgba.tobytes())
        e.uc.mem_write(pixels, b'\0' * (W * H * 4))
        e.asserts.clear()
        n0 = len(e.calls)
        draw(e, src, surf, BORROW, 0, 0)
        got = canvas(e, pixels)
        same = np.array_equal(got, rgba)
        print(f'{name}：整页一致={same} 断言={e.asserts}')
        Image.fromarray(got[..., :3]).save(out / f'fullpage_{name}.png')
        ok &= same and not e.asserts
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
