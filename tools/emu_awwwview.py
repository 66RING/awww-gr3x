"""仿真测试：AWWW 视图挂到取景根视图下，由原厂重绘画出来。

src/awww_view.s 汇编成真正的 ARM 代码装进仿真内存；根视图、原厂子视图、AddChild、SetVisible、
Canvas 重绘、View::Draw 全部是原厂代码。流程：
  1. 原厂 Canvas（720x480，和取景根视图同类）+ SetSurface 挂 720x480 画布；
  2. 原厂 GroupView 作为"原厂已有的子视图"先加进去；
  3. awww_attach(根视图, 页面)：建视图、AddChild、默认隐藏；
  4. 打开：SetVisible(视图, 1) → 根视图应被标脏 → 原厂重绘 → 画布 = 整页；
  5. 关闭：SetVisible(视图, 0) → 原厂重绘 → 画布被清空、没有 AWWW；
  6. 每次重绘原厂子视图都照常被画到。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image
from unicorn import UC_HOOK_CODE, UC_PROT_ALL

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build
from emu import Emu, LAB
from make_pages import load
from make_overlays import expected

CANVAS_CTOR = 0x5339199C
GROUPVIEW_CTOR = 0x53393CB4
SET_SURFACE = 0x53391A30
REDRAW = 0x53391B14
SET_VISIBLE = 0x533AD3C0
GROUP_DRAW = 0x53393D28
W, H = 720, 480


def main():
    e = Emu(verbose=False)
    e.w32(0x55063ED0, e.u32(0x55063ED0) | 1)        # 用户设置单例已构造（画星要查收藏；主记录为空 = 没有收藏）
    base, code, syms = build()
    e.uc.mem_map(base, 0x20000, UC_PROT_ALL)
    e.uc.mem_write(base, code)
    ok = True

    root = e.alloc(0x100)
    e.call(CANVAS_CTOR, root, 0, 0, W, stack_args=(H,))
    pixels = e.alloc(W * H * 4, 64)
    surf = e.alloc(0x28)
    e.uc.mem_write(surf + 2, b'\x05')
    e.w32(surf + 8, pixels)
    e.uc.mem_write(surf + 0x18, struct.pack('<6H', W, H, W, H, W, H))
    e.call(SET_SURFACE, root, surf)

    stock = e.alloc(0xF0)
    e.call(GROUPVIEW_CTOR, stock, 0, 0, 40, stack_args=(40,))
    e.call(e.u32(e.u32(root) + 0x30), root, stock)          # 原厂 AddChild

    data, page = load('R08A')                                # 卡上 .AWP 文件原样放进内存（读卡之后的样子）
    page = expected(page)                                    # 画完之后盖固件叠加（胶片标签、底栏、空心星）
    page_buf = e.alloc(len(data), 64)
    e.uc.mem_write(page_buf, data)

    view = e.call(syms['awww_attach'], root, page_buf)
    kids = [e.u32(a) for a in range(e.u32(root + 0xC), e.u32(root + 0x10), 4)]
    print(f'1. awww_attach：视图 {view:#x}，虚表 {e.u32(view):#x}（应为 {syms["awww_vtable"]:#x}），'
          f'父 {e.u32(view + 4):#x}，可见={e.uc.mem_read(view + 0x9E, 1)[0]}，根的子视图={[hex(k) for k in kids]}，断言={e.asserts}')
    ok &= (e.u32(view) == syms['awww_vtable'] and e.u32(view + 4) == root and kids == [stock, view]
           and e.uc.mem_read(view + 0x9E, 1)[0] == 0 and not e.asserts)

    drawn = []
    e.uc.hook_add(UC_HOOK_CODE, lambda uc, a, s, u: drawn.append(e.r(0)), begin=GROUP_DRAW, end=GROUP_DRAW)

    def redraw(tag):
        e.uc.mem_write(pixels, b'\x55' * (W * H * 4))        # 先弄脏，确认原厂清空过
        dirty = bytes(e.uc.mem_read(root + 0xA0, 3))
        drawn.clear()
        e.call(REDRAW, root)
        got = np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4)
        Image.fromarray(got[..., :3]).save(LAB / f'work/emu/awwwview_{tag}.png')
        return dirty, got

    # 2. 打开
    e.call(SET_VISIBLE, view, 1)
    dirty, got = redraw('open')
    same = np.array_equal(got, page)
    print(f'2. 打开：根视图脏标志 +A0..A2={dirty.hex()}，画布=整页 {same}，原厂子视图被画={stock in drawn}，断言={e.asserts}')
    ok &= dirty[0] == 1 and same and stock in drawn and not e.asserts

    # 3. 关闭
    e.call(SET_VISIBLE, view, 0)
    dirty, got = redraw('close')
    clear = not got.any()
    print(f'3. 关闭：根视图脏标志 +A0..A2={dirty.hex()}（A2=局部重绘），画布已清空、没有 AWWW={clear}，原厂子视图被画={stock in drawn}，断言={e.asserts}')
    ok &= (dirty[0] or dirty[2]) and clear and stock in drawn and not e.asserts

    # 4. 再打开一次（反复开关不出错）
    e.call(SET_VISIBLE, view, 1)
    dirty, got = redraw('reopen')
    print(f'4. 再打开：画布=整页 {np.array_equal(got, page)}')
    ok &= np.array_equal(got, page)

    # 5. 安全检查：画布太小时不画（只调基类）
    small = e.alloc(0x28)
    e.uc.mem_write(small + 2, b'\x05')
    e.w32(small + 8, pixels)
    e.uc.mem_write(small + 0x18, struct.pack('<6H', 640, 480, 640, 480, 640, 480))
    e.uc.mem_write(pixels, b'\0' * (W * H * 4))
    e.call(e.u32(e.u32(view) + 0x4C), view, small)
    untouched = not np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).any()
    print(f'5. 640 宽画布：AWWW 不画={untouched}')
    ok &= untouched

    # 6. 文件坏了：只会少画，不会写出画布
    guard = e.alloc(W * H * 4 + 0x1000, 64)
    cv = e.alloc(0x28)
    e.uc.mem_write(cv + 2, b'\x05')
    e.w32(cv + 8, guard)
    e.uc.mem_write(cv + 0x18, struct.pack('<6H', W, H, W, H, W, H))
    rng = np.random.default_rng(1)
    bad = {
        '文件头不对': b'XXXX' + data[4:],
        '个数为 0': data[:0x404] + b'\0\0' + data[0x406:],
        '一行超过 720': data[:0x404] + b'\xff\x00' * 4 + data[0x40C:],
        '随机乱码': data[:0x404] + rng.integers(0, 256, len(data) - 0x404, dtype=np.uint8).tobytes(),
        '全是 255（游程不结束）': data[:0x404] + b'\xff' * (len(data) - 0x404),
    }
    safe = True
    for tag, b in bad.items():
        e.uc.mem_write(guard, b'\xAA' * (W * H * 4 + 0x1000))
        e.uc.mem_write(page_buf, b)
        e.asserts.clear()
        e.call(e.u32(e.u32(view) + 0x4C), view, cv)
        tail = bytes(e.uc.mem_read(guard + W * H * 4, 0x1000))
        safe &= tail == b'\xAA' * 0x1000 and not e.asserts
    print(f'6. 坏文件 {list(bad)}：画布之后一个字节都没写={safe}')
    ok &= safe
    e.uc.mem_write(page_buf, data)
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
