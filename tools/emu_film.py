"""仿真测试：AWWW 打开后用 ← / → 换胶片。

SD 卡上放 35 个胶片页 C:\\AWWW\\R01A.AWP … R35A.AWP（256 色游程，tools/make_pages.py）。显示顺序（胶片号）见 tools/film_order.py：
  理光 1, 2, 31, 29, 30 → 正片 13, 12, 20, 28, 16, 19 → 负片 15, 5, 21, … , 24, 25, 18
→ 下一卷，← 上一卷，首尾循环。换页时先读新页、换上、标脏让原厂重画，最后把旧页还给原厂内存池。

检查：
  1. Fn 打开显示第 1 卷；
  2. 连按 → 35 次：每一步原厂重绘后的画布都等于预期那一卷，最后回到第 1 卷；
  3. ← 从第 1 卷回到最后一卷（18），再 ← 到 25；
  4. 内存：每次换页"分配 1 次 + 释放旧页 1 次"，任何时刻最多 2 页、关闭后 0 页；
  5. 卡上缺某一卷（删掉新加的 R31A）：从第 2 卷按 → 停在第 2 卷，不报断言；
  6. DISP 关闭后再按 Fn：回到上次停留的那一卷；
  7. 从原厂按键分发 0x53221A1C（调用点改成 bl awww_on_action）进来按 →，也能换页。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image
from unicorn import UC_PROT_ALL

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build
from emu import Emu, LAB
from emu_sdcard import CARD, FakeCard
from emu_entry import (ACT, APP_GET, CALL_SITE, CANVAS_CTOR, DISPATCH, LIVE_HANDLER, LVC_SLOT, REDRAW, RES_GET,
                       SET_SURFACE, W, H, bl)

from film_order import ORDER, FILMS
from make_pages import load
from make_overlays import expected


def main():
    folder = CARD / 'AWWW'
    folder.mkdir(parents=True, exist_ok=True)
    for f in [*folder.glob('*.RGB'), *folder.glob('*.AWP')]:
        f.unlink()
    files, films = {}, {}
    for n in range(1, FILMS + 1):
        files[n], films[n] = load(f'R{n:02d}A')
        (folder / f'R{n:02d}A.AWP').write_bytes(files[n])
    films = {n: expected(px) for n, px in films.items()}       # 画布 = 卡上页面 + 固件叠加（胶片标签、底栏、空心星）

    e = Emu(verbose=False)
    base, code, syms = build()
    e.uc.mem_map(base, 0x20000, UC_PROT_ALL)
    e.uc.mem_write(base, code)
    card = FakeCard(e)
    holder = e.alloc(8)
    e.w32(holder + 4, card.res)
    e.stub(RES_GET, lambda em: holder)
    e.w32(0x55063ED0, e.u32(0x55063ED0) | 1)        # 用户设置单例已构造、主记录为空：没有选中的胶片（选中另见 emu_select）
    stock = []
    e.stub(LIVE_HANDLER, lambda em: stock.append(em.r(1)) or 1)
    root = e.alloc(0x100)
    e.call(CANVAS_CTOR, root, 0, 0, W, stack_args=(H,))
    pixels = e.alloc(W * H * 4, 64)
    surf = e.alloc(0x28)
    e.uc.mem_write(surf + 2, b'\x05')
    e.w32(surf + 8, pixels)
    e.uc.mem_write(surf + 0x18, struct.pack('<6H', W, H, W, H, W, H))
    e.call(SET_SURFACE, root, surf)
    lvc = e.alloc(0x6A0)
    e.w32(lvc + 0x15C, root)
    e.w32(LVC_SLOT, lvc)
    am = e.alloc(0x800)
    state = syms['awww_state']
    ok = True

    def press(name):
        stock.clear()
        return e.call(syms['awww_on_action'], am, ACT[name])

    def screen():
        e.uc.mem_write(pixels, b'\x55' * (W * H * 4))
        e.call(REDRAW, root)
        return np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4)

    def showing():
        """画布上是哪一卷（逐像素比对），不是任何一卷就返回 None"""
        got = screen()
        for n, px in films.items():
            if np.array_equal(got, px):
                return n
        return None

    def track():
        """还没还回内存池的页面数"""
        n_alloc = sum(1 for a in card.allocs if a[0] == '分配')
        n_free = sum(1 for a in card.allocs if a[0] == '释放')
        return n_alloc - n_free

    # 1. 打开
    press('Fn')
    first = showing()
    print(f'1. Fn 打开：显示第 {first} 卷，位置 {e.u32(state + 12)}，在用页面 {track()}')
    ok &= first == 1 and track() == 1

    # 2. → 转一整圈
    seq, peak = [], 0
    for k in range(FILMS):
        before = len(card.allocs)
        r = press('右')
        seq.append(showing())
        new = card.allocs[before:]
        ok &= r == 1 and not stock and [a[0] for a in new] == ['分配', '释放']
        peak = max(peak, track() + 1)          # 换页瞬间：新页已分配、旧页还没释放
    want = ORDER[1:] + ORDER[:1]
    print(f'2. → {FILMS} 次：依次显示 {seq}')
    print(f'   与显示顺序一致={seq == want}，每步都是"分配新页→释放旧页"，换页瞬间最多 {peak} 页，之后在用 {track()} 页，断言={e.asserts}')
    ok &= seq == want and track() == 1 and not e.asserts

    # 3. ←
    a = press('左') and showing()
    b = press('左') and showing()
    print(f'3. ← 两次：{a} → {b}（应为 {ORDER[-1]} → {ORDER[-2]}）')
    ok &= (a, b) == (ORDER[-1], ORDER[-2])

    # 4/5. 缺 R29A：先回到第 2 卷，再按 →
    for _ in range(3):
        press('右')                                    # 倒数第二 → 最后 → 第 1 → 第 2
    at = showing()
    missing = ORDER[2]
    (folder / f'R{missing:02d}A.AWP').unlink()
    n0 = len(card.allocs)
    press('右')
    pos = e.u32(state + 12)
    page_same = e.u32(e.u32(state + 4) + 0xF0) == e.u32(state + 8)
    print(f'4. 卡上缺 R{missing:02d}A：在第 {at} 卷按 →，位置仍是 {pos}（第 {ORDER[pos]} 卷），没有新分配={len(card.allocs) == n0}，'
          f'页面没换={page_same}，断言={e.asserts}')
    ok &= at == 2 and ORDER[pos] == 2 and len(card.allocs) == n0 and page_same and not e.asserts
    (folder / f'R{missing:02d}A.AWP').write_bytes(files[missing])

    # 6. 关闭再打开
    press('右')                                        # 第 2 卷 → 第 3 个位置
    press('DISP')
    closed_pages = track()
    press('Fn')
    again = showing()
    print(f'5. 换到第 {missing} 卷后 DISP 关闭：在用页面 {closed_pages}；再按 Fn：显示第 {again} 卷')
    ok &= closed_pages == 0 and again == missing

    # 7. 从原厂按键分发进来
    orig = bytes(e.uc.mem_read(CALL_SITE, 4))
    e.uc.mem_write(CALL_SITE, bl(CALL_SITE, syms['awww_on_action']))
    app = e.alloc(0x40)
    e.w32(app, 0x08000000)
    e.stub(APP_GET, lambda em: app)
    e.call(DISPATCH, am, ACT['右'], limit=2_000_000)
    via = showing()
    e.call(DISPATCH, am, ACT['DISP'], limit=2_000_000)
    e.uc.mem_write(CALL_SITE, orig)
    print(f'6. 从原厂按键分发按 →：显示第 {via} 卷（应为 {ORDER[3]}），DISP 后在用页面 {track()}')
    ok &= via == ORDER[3] and track() == 0
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
