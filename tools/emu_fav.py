"""仿真测试：胶片界面的收藏（src/awww_view.s 收藏部分 + tools/make_overlays.py 叠加图）。

SD 卡上放 35 个胶片页；主记录用原厂用户设置单例（构造标志置上），收藏的 7 个空位先填随机"出厂残留"。
画布逐像素和"卡上页面 + 应有的叠加"比（make_overlays.expected / empty_expected）。

检查：
  1. Fn 打开：胶片页，四个标签"胶片"亮，星是空心；
  2. ↑ 加星：星变实心；主记录 +0x1D 第 0 位 = 1，+0x37 = 0x5F，校验对，出厂残留清掉了；再按 ↑ 去星、再按 ↑ 加回；
  3. 再给第 6、21 个位置的卷加星；胶片页 ←→ 照常 35 卷都走；
  4. ADJ → 收藏页：当前这卷有星就留在原地，页码 = "03 / 03"，"收藏"亮；
  5. 收藏页 → / ←：只在三卷有星的之间转（循环）；
  6. 收藏页上 ↑ 去星：留在原页（空心星、页码 "00 / 02"），→ 跳到下一卷有星的；
  7. 星全去掉后 → ：收藏空页（整屏 = 固件提示，卡上页面还回内存池）；空页上 ←→ / ↑ / OK 不动，ADJ 回胶片页读回原来那卷；
  8. 关闭时停在收藏页，再按 Fn：直接回收藏页、落在有星的卷；收藏空着时 Fn 打开收藏空页、不读卡；
  9. 第 35 卷的星记在 +0x36 第 2 位；
 10. 关机重开：原厂存 0xB26 字节 → 读回 → 原厂字段修正 0x53246DF8（真跑），收藏原样还在；
 11. 内存：任何时刻最多 2 页，关闭后 0 页；没有断言。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from unicorn import UC_PROT_ALL

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build
from emu import Emu
from emu_sdcard import CARD, FakeCard
from emu_entry import ACT, CANVAS_CTOR, LIVE_HANDLER, LVC_SLOT, REDRAW, RES_GET, SET_SURFACE, W, H
from film_order import ORDER, FILMS
from make_pages import load
from make_overlays import expected, empty_expected

ACT = dict(ACT, 上=0x1A)
USERDATA = 0x55063F30
GUARD = 0x55063ED0
FIXUP = 0x53246DF8
REC = 0xB28
SAVE_LEN = 0xB26
FAV_BYTES = (0x1D, 0x1E, 0x1F, 0x35, 0x36)


def main():
    folder = CARD / 'AWWW'
    folder.mkdir(parents=True, exist_ok=True)
    for f in [*folder.glob('*.RGB'), *folder.glob('*.AWP')]:
        f.unlink()
    pages = {}
    for n in range(1, FILMS + 1):
        data, pages[n] = load(f'R{n:02d}A')
        (folder / f'R{n:02d}A.AWP').write_bytes(data)

    e = Emu(verbose=False)
    base, code, syms = build()
    e.uc.mem_map(base, 0x20000, UC_PROT_ALL)
    e.uc.mem_write(base, code)
    card = FakeCard(e)
    holder = e.alloc(8)
    e.w32(holder + 4, card.res)
    e.stub(RES_GET, lambda em: holder)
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

    # 用户设置：8 份记录 + 默认值；收藏空位里是随机残留
    rng = np.random.default_rng(11)
    e.w32(GUARD, e.u32(GUARD) | 1)
    defaults = e.alloc(REC)
    e.uc.mem_write(defaults + 0x1C2, bytes([11, 0, 11, 0, 11]))
    for off in FAV_BYTES + (0x37, 0x3D):
        e.uc.mem_write(defaults + off, bytes([int(rng.integers(0, 256))]))
    for k in range(8):
        r = e.alloc(REC)
        e.uc.mem_write(r, bytes(e.uc.mem_read(defaults, REC)))
        e.w32(USERDATA + 4 + 4 * k, r)
    e.w32(USERDATA + 0x24, defaults)
    rec = lambda: e.u32(USERDATA + 4)
    ok = True
    peak = [0]

    def track():
        a = sum(1 for x in card.allocs if x[0] == '分配')
        return a - sum(1 for x in card.allocs if x[0] == '释放')

    def press(name):
        stock.clear()
        r = e.call(syms['awww_on_action'], am, ACT[name])
        peak[0] = max(peak[0], track())
        return r

    def screen(smear=True):
        if smear:                                      # 先涂脏，确认真的重画了
            e.uc.mem_write(pixels, b'\x55' * (W * H * 4))
        e.call(REDRAW, root)
        return np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4)

    pos = lambda: e.u32(state + 12)
    tab = lambda: e.u32(state + 20)
    film = lambda: ORDER[pos()]

    def fav_bytes():
        b = bytes(e.uc.mem_read(rec(), 0x40))
        data = [b[o] for o in FAV_BYTES]
        s = 0x6B
        for v in data:
            s ^= v
        return data, b[0x37] == 0x5F and b[0x3D] == s

    def starred():
        data, valid = fav_bytes()
        if not valid:
            return set()
        return {n for n in range(1, FILMS + 1) if data[(n - 1) // 8] >> ((n - 1) % 8) & 1}

    def shows(star, k=None, m=None):
        want = expected(pages[film()], tab(), star, k, m)
        return np.array_equal(screen(), want)

    # 1
    press('Fn')
    s1 = shows(False)
    print(f'1. Fn 打开：第 {film()} 卷，标签={tab()}，画布 = 页面 + 胶片标签 + 空心星：{s1}')
    ok &= s1 and pos() == 0 and tab() == 0

    # 2
    junk = fav_bytes()[0]
    press('上')
    d, v = fav_bytes()
    s2 = shows(True)
    press('上')
    off = starred()
    s2b = shows(False)
    press('上')
    print(f'2. ↑ 加星：画布实心星 {s2}；记录 {[hex(x) for x in d]}（残留 {[hex(x) for x in junk]}）有效={v}；'
          f'再 ↑ 去星 {off == set() and s2b}；再 ↑ 加回 {starred() == {1}}')
    ok &= s2 and v and d == [1, 0, 0, 0, 0] and off == set() and s2b and starred() == {1}

    # 3
    seen = []
    for k in range(FILMS):
        press('右')
        seen.append(film())
        if pos() in (5, 20):
            press('上')
    want3 = {1, ORDER[5], ORDER[20]}
    print(f'3. 胶片页 → 走完 35 卷={seen == ORDER[1:] + ORDER[:1]}，收藏 = {sorted(starred())}（应为 {sorted(want3)}）')
    ok &= seen == ORDER[1:] + ORDER[:1] and starred() == want3
    for _ in range(FILMS - 20):
        press('左')                                    # 回到第 21 个位置
    at = pos()

    # 4
    press('ADJ右')
    s4 = shows(True, 3, 3)
    print(f'4. ADJ → 收藏页：位置 {at} → {pos()}，标签={tab()}，页码 03 / 03、实心星：{s4}')
    ok &= at == 20 and pos() == 20 and tab() == 1 and s4

    # 5
    seq = []
    for name in ('右', '右', '右', '左', '左'):
        press(name)
        seq.append(pos())
    s5 = shows(True, 1, 3)
    print(f'5. 收藏页 →→→←←：位置 {seq}（应为 [0, 5, 20, 5, 0]），停在第 1 卷、页码 01 / 03：{s5}')
    ok &= seq == [0, 5, 20, 5, 0] and s5

    # 6
    press('上')
    s6 = shows(False, 0, 2)
    press('右')
    s6b = pos() == 5 and shows(True, 1, 2)
    print(f'6. 收藏页 ↑ 去星：留在原页、空心星、页码 00 / 02：{s6}；→ 到下一卷有星的（位置 5、01 / 02）：{s6b}')
    ok &= s6 and s6b

    # 7
    press('上')                                        # 去掉位置 5 的星
    press('右')                                        # → 位置 20（最后一卷有星的）
    press('上')
    n0 = len(card.allocs)
    press('右')
    empty = np.array_equal(screen(), empty_expected())
    page_ptr = e.u32(state + 8)
    freed = [a[0] for a in card.allocs[n0:]] == ['释放']
    stay = []
    for name in ('右', '左', '上', 'OK'):
        press(name)
        stay.append(e.u32(state + 8) == 2 and np.array_equal(screen(smear=False), empty_expected()))   # 没东西要重画：画布保持空页
    back_pos = pos()
    press('ADJ左')
    s7 = tab() == 0 and shows(False)
    print(f'7. 星全去掉后 →：收藏空页 {empty}（页面指针 {page_ptr}，旧页还回去 {freed}，在用 {track()} 页）；'
          f'空页上 →←↑OK 不动 {all(stay)}；ADJ 回胶片页第 {film()} 卷（位置 {back_pos}）：{s7}')
    ok &= empty and page_ptr == 2 and freed and all(stay) and s7 and pos() == back_pos

    # 8
    press('上')                                        # 当前这卷加星
    keep = film()
    press('右')
    press('右')                                        # 停在没星的卷
    press('ADJ右')                                     # 收藏页：跳回唯一有星的那卷
    jumped = film()
    press('DISP')
    closed = track()
    press('Fn')
    s8 = tab() == 1 and film() == keep and shows(True, 1, 1)
    press('上')                                        # 去掉唯一一颗星，再关、再开
    press('DISP')
    n0 = len(card.allocs)
    press('Fn')
    s8b = e.u32(state + 8) == 2 and np.array_equal(screen(), empty_expected()) and len(card.allocs) == n0
    print(f'8. ADJ 进收藏页落在有星的第 {jumped} 卷；关闭（在用 {closed} 页）再 Fn：收藏页第 {film()} 卷 {s8}；'
          f'收藏空着时 Fn：收藏空页、不读卡 {s8b}')
    ok &= jumped == keep and closed == 0 and s8 and s8b
    press('ADJ左')

    # 9
    while film() != 35:
        press('右')
    press('上')
    d, v = fav_bytes()
    print(f'9. 第 35 卷加星：+0x36 = {d[4]:#x}（应为 0x4），有效={v}，收藏 = {sorted(starred())}')
    ok &= d[4] == 0x4 and v and starred() == {35}
    for p in (0, 5):
        while pos() != p:
            press('右')
        press('上')
    before = starred()

    # 10
    press('DISP')
    saved = bytes(e.uc.mem_read(rec(), SAVE_LEN))
    new = e.alloc(REC)
    e.uc.mem_write(new, bytes(e.uc.mem_read(defaults, REC)))
    e.uc.mem_write(new, saved)
    e.call(FIXUP, USERDATA, new, 0, limit=3_000_000)
    e.w32(USERDATA + 4, new)
    after = starred()
    print(f'10. 关机重开（原厂字段修正真跑）：收藏 {sorted(before)} → {sorted(after)}')
    ok &= after == before == {35, ORDER[0], ORDER[5]}

    # 11
    print(f'11. 最多同时 {peak[0]} 页，关闭后在用 {track()} 页，断言={e.asserts}')
    ok &= peak[0] <= 2 and track() == 0 and not e.asserts
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
