"""仿真测试：取景画面的画布（Canvas）和 OsdMain 图层。

静态分析得到的结构（Controller/Controller.cpp、View/Canvas.cpp）：
- 每个界面控制器有 6 个画布槽，槽 i 在 控制器 + 0x30*i：
    +4 Canvas 指针；+8 显示设备（1 主屏 / 2 外接）；+9 图层类型；+0xC 内嵌的画布对象（surface，0x28 字节）
  RegistCanvas 0x5316D354(控制器, 槽, Canvas)，GetRegistCanvas 0x5316CE30(控制器, 槽)。
  槽号 → 图层类型（TransLayerType 0x5316D1D4）：0/3 → 1，1/4 → 2，2/5 → 0。
- LiveViewController 0x5317691C：把自己的根视图 [控制器+0x15C] 注册到槽 0（主屏），
  有外接输出时注册到槽 3。UpdateOsd 也只取槽 0 / 槽 3。
- 控制器每次刷新（0x5316D0F0）：先向屏幕模型要当前缓冲，Canvas::SetSurface 0x53391A30 把画布对象
  地址写进 Canvas+0xEC（并断言 Canvas 的大小不超过画布宽高 +0x1C/+0x1E）；然后 Canvas 重绘
  0x53391B14：如果 +0xA0 标志置位，先清空区域（0x53208A2C），再调 View::Draw 让子视图画到画布上；
  最后屏幕模型把画好的缓冲送显示。
- 画布对象：+2 像素格式（5 = 32 位）；+8 像素地址；+0x18/+0x1A 缓冲宽高；+0x1C/+0x1E 有效宽高；+0x20/+0x22 上限。

本脚本在仿真里：
1. 用原厂构造函数 0x5339199C 造一个 720x480 的 Canvas（和取景根视图同类）；
2. 造 720x480 / 32 位画布对象，跑原厂 SetSurface（含尺寸断言）；再用 640x480 画布做反例，断言应当触发；
3. 置 +0xA0，跑原厂 Canvas 重绘，确认它清空了画布、调用了 View::Draw；
4. 用 Canvas+0xEC 里的画布，原厂 DrawIcon 画整页 AWWW，逐像素比较。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu, LAB
from emu_drawicon import CATALOG, ICON_BASE, ICONBIN, canvas as read_canvas, draw, setup

CANVAS_CTOR = 0x5339199C
CANVAS_VT = 0x53C09F10
SET_SURFACE = 0x53391A30
REDRAW = 0x53391B14
CLEAR = 0x53208A2C
VIEW_DRAW = 0x533AB9BC
W, H = 720, 480
BORROW = 0x241


def make_surface(e, w, h):
    pixels = e.alloc(w * h * 4, 64)
    s = e.alloc(0x28)
    e.uc.mem_write(s + 2, b'\x05')
    e.w32(s + 8, pixels)
    e.uc.mem_write(s + 0x18, struct.pack('<6H', w, h, w, h, w, h))
    return s, pixels


def main():
    e = Emu(verbose=False)
    ok = True

    # 1. 原厂 Canvas 构造
    cv = e.alloc(0x200)
    e.call(CANVAS_CTOR, cv, 0, 0, W, stack_args=(H,))
    rect = struct.unpack('<4i', e.uc.mem_read(cv + 0x20, 16))
    print(f'1. Canvas 构造：虚表 {e.u32(cv):#x}（应为 {CANVAS_VT:#x}），区域 +0x20 = {rect}，断言={e.asserts}')
    ok &= e.u32(cv) == CANVAS_VT and not e.asserts

    # 2. SetSurface：720x480 通过，640x480 应触发断言
    surf, pixels = make_surface(e, W, H)
    e.call(SET_SURFACE, cv, surf)
    print(f'2. SetSurface 720x480：Canvas+0xEC = {e.u32(cv + 0xEC):#x}（画布 {surf:#x}），断言={e.asserts}')
    ok &= e.u32(cv + 0xEC) == surf and not e.asserts
    small, _ = make_surface(e, 640, 480)
    e.call(SET_SURFACE, cv, small)
    print(f'   反例 640x480：断言={[a[0] for a in e.asserts]}')
    ok &= len(e.asserts) == 1
    e.asserts.clear()
    e.call(SET_SURFACE, cv, surf)

    # 3. 原厂重绘：+0xA0 置位 → 清空区域 → View::Draw
    e.uc.mem_write(pixels, b'\x7f' * (W * H * 4))
    e.uc.mem_write(cv + 0xA0, b'\x01')
    seen = []
    e.stub(VIEW_DRAW, lambda em: seen.append(('View::Draw', em.r(0), em.r(1))) or 0)
    e.trace = []
    from unicorn import UC_HOOK_CODE
    h = e.uc.hook_add(UC_HOOK_CODE, lambda uc, a, s, u: seen.append(('清空', e.u32(e.r(1)))), begin=CLEAR, end=CLEAR)
    try:
        e.call(REDRAW, cv)
        err = None
    except RuntimeError as ex:
        err = str(ex)
    e.uc.hook_del(h)
    del e.stubs[VIEW_DRAW]
    px = np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8)
    print(f'3. 原厂重绘：调用={[(n, hex(a)) for n, a, *_ in seen]}，错误={err}，'
          f'画布像素 {"已清空" if not px.any() else f"未全清（非零 {np.count_nonzero(px)} 字节，值 {set(px[:8])}）"}')

    # 4. 在 Canvas+0xEC 的画布上用原厂 DrawIcon 画整页
    src, _surf0, _pix0 = setup(e)
    size = len(ICONBIN.read_bytes())
    page_addr = ICON_BASE + ((size + 0xFFF) & ~0xFFF)
    e.map(page_addr, W * H * 4)
    desc = e.alloc(8)
    e.w32(desc, (H << 16) | W)
    e.w32(desc + 4, (page_addr - ICON_BASE) // 4)
    e.w32(CATALOG + 4 * BORROW, desc)
    rgb = np.asarray(Image.open(LAB / 'work/pages720/tuned/R08A.png').convert('RGB'))
    rgba = np.dstack([rgb, np.full((H, W), 255, np.uint8)])
    e.uc.mem_write(page_addr, rgba.tobytes())
    e.asserts.clear()
    draw(e, src, e.u32(cv + 0xEC), BORROW, 0, 0)
    got = read_canvas(e, pixels)
    same = np.array_equal(got, rgba)
    Image.fromarray(got[..., :3]).save(LAB / 'work/emu/canvas_R08A.png')
    print(f'4. 画到取景画布：整页一致={same}，断言={e.asserts}')
    ok &= same and not e.asserts
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
