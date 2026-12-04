"""仿真测试：第一版上机构建 V1（src/v1_test.s）。

和真机一致的布置：V1 代码装在 RTOS 末尾 0x540B5600；整个 RTOS 映像（含 V1）在仿真里设成**只读 + 可执行**，
任何往代码区的写都会直接报错（证明 V1 没有可写的全局变量）。入口照真机改法：0x53222838 → bl awww_on_action。
读卡、Canvas、AddChild、SetVisible、重绘、按键分发都是原厂代码；SD 卡底层和原厂取景按键处理换成记录桩。

检查：
  1. 卡上没有 AWWW\\TEST.ON：Fn 原样交给原厂，不建视图、不分配；
  2. 没插卡：同上；
  3. 有 TEST.ON：Fn 打开，原厂重绘后画布 = 测试卡（work/v1/testcard.png）逐像素相同，红绿蓝白四块颜色精确；
  4. 打开中：←→ OK ADJ Fn MENU 等全部吞掉，原厂收不到；DISP 关闭，画布清空；
  5. 再按 Fn：复用同一个视图（按虚表在根视图子视图表里找到），没有再分配；
  6. 取景控制器重建（新根视图）：Fn 在新根视图上挂新视图并显示，旧根视图不受影响；
  7. 关闭状态下其余按键全部交给原厂；
  8. 从原厂按键分发 0x53221A1C（调用点已改）走一遍 Fn / DISP；
  9. 代码区（只读）没有被写过，没有断言。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image
from unicorn import UC_PROT_READ, UC_PROT_EXEC, UC_PROT_ALL

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build
from emu import Emu, LAB, BASE as RTOS_BASE, align
from emu_sdcard import CARD, FakeCard
from emu_entry import ACT, APP_GET, CALL_SITE, CANVAS_CTOR, DISPATCH, LIVE_HANDLER, LVC_SLOT, REDRAW, RES_GET, SET_SURFACE, W, H, bl

ACT = dict(ACT, MENU=0x0A, 上=0x1A)
SRC = LAB / 'src/v1_test.s'


def main():
    folder = CARD / 'AWWW'
    folder.mkdir(parents=True, exist_ok=True)
    switch = folder / 'TEST.ON'
    if switch.exists():
        switch.unlink()

    e = Emu(verbose=False)
    base, code, syms = build(SRC)
    rtos_end = RTOS_BASE + len(e.rtos)
    mapped_end = RTOS_BASE + align(len(e.rtos))
    assert base >= rtos_end and base % 0x40 == 0
    end = base + len(code)
    if end > mapped_end:
        e.map(mapped_end, end - mapped_end)
    e.uc.mem_write(base, code)
    e.uc.mem_write(CALL_SITE, bl(CALL_SITE, syms['awww_on_action']))
    # 整个 RTOS 映像 + V1：只读可执行
    e.uc.mem_protect(RTOS_BASE, align(end) - RTOS_BASE, UC_PROT_READ | UC_PROT_EXEC)

    card = FakeCard(e)
    holder = e.alloc(8)
    e.w32(holder + 4, card.res)
    res_ok = [True]
    e.stub(RES_GET, lambda em: holder if res_ok[0] else 0)
    stock = []
    e.stub(LIVE_HANDLER, lambda em: stock.append(em.r(1)) or 1)
    news = []
    orig_new = 0x536AF2A8

    def make_root():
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
        return root, pixels

    root, pixels = make_root()
    am = e.alloc(0x800)
    card_px = np.asarray(Image.open(LAB / 'work/v1/testcard.png').convert('RGB'))
    ok = True

    def press(name):
        stock.clear()
        return e.call(syms['awww_on_action'], am, ACT[name])

    def screen(r=None, px=None, smear=True):
        r, px = r or root, px or pixels
        if smear:
            e.uc.mem_write(px, b'\x55' * (W * H * 4))
        e.call(REDRAW, r)
        return np.frombuffer(bytes(e.uc.mem_read(px, W * H * 4)), np.uint8).reshape(H, W, 4)

    def kids(r=None):
        r = r or root
        return [e.u32(a) for a in range(e.u32(r + 0xC), e.u32(r + 0x10), 4)]

    def ours(r=None):
        return [k for k in kids(r) if e.u32(k) == syms['awww_vtable']]

    def is_card(img):
        return np.array_equal(img[..., :3], card_px) and (img[..., 3] == 255).all()

    # 1 / 2
    for case, setup in (('卡上没有 TEST.ON', lambda: None), ('没插卡', lambda: res_ok.__setitem__(0, False))):
        setup()
        r = press('Fn')
        print(f'1. {case}：Fn 返回 {r}，原厂收到 {[hex(x) for x in stock]}，我们的视图 {ours()}，读卡分配 {card.allocs}')
        ok &= r == 1 and stock == [ACT['Fn']] and not ours() and not card.allocs
    res_ok[0] = True
    switch.write_bytes(b'')

    # 3
    r = press('Fn')
    got = screen()
    v = ours()
    blocks = {n: tuple(got[200, x, :3]) for n, x in (('红', 100), ('绿', 252), ('蓝', 404), ('白', 556))}
    print(f'3. 有 TEST.ON：Fn 返回 {r}，原厂收到 {stock}，视图 {[hex(x) for x in v]}，画布 = 测试卡 {is_card(got)}，色块 {blocks}')
    ok &= r == 1 and not stock and len(v) == 1 and is_card(got)
    ok &= blocks == {'红': (255, 0, 0), '绿': (0, 255, 0), '蓝': (0, 0, 255), '白': (255, 255, 255)}
    Image.fromarray(got[..., :3]).save(LAB / 'work/v1/emu_screen.png')
    view = v[0]

    # 4
    eaten = [(n, press(n), list(stock)) for n in ('左', '右', 'OK', 'ADJ右', 'ADJ按', 'ADJ左', '上', 'MENU', 'Fn')]
    still = is_card(screen(smear=False))
    r = press('DISP')
    cleared = not screen().any()
    print(f'4. 打开中各键吞掉={all(x == 1 and not s for _, x, s in eaten)}，画面不变={still}；DISP 返回 {r}，原厂收到 {stock}，画布清空={cleared}')
    ok &= all(x == 1 and not s for _, x, s in eaten) and still and r == 1 and not stock and cleared

    # 5
    heap0 = e.heap
    press('Fn')
    again = is_card(screen())
    print(f'5. 再按 Fn：画布 = 测试卡 {again}，视图还是同一个={ours() == [view]}，没有新分配={e.heap == heap0}')
    ok &= again and ours() == [view] and e.heap == heap0
    press('DISP')

    # 6
    old_root, old_px = root, pixels
    root, pixels = make_root()
    press('Fn')
    new_ok = is_card(screen())
    nv = ours()
    old_clean = ours(old_root) == [view] and e.uc.mem_read(view + 0x9E, 1)[0] == 0
    print(f'6. 控制器重建：新根视图上挂了新视图 {[hex(x) for x in nv]}，画布 = 测试卡 {new_ok}；旧根视图上旧视图仍隐藏 {old_clean}')
    ok &= len(nv) == 1 and nv[0] != view and new_ok and old_clean
    press('DISP')

    # 7
    passed = []
    for n in ('左', '右', 'OK', 'DISP', 'MENU', 'ADJ按', '上'):
        press(n)
        passed.append(stock == [ACT[n]])
    print(f'7. 关闭状态其余按键都交给原厂={all(passed)}')
    ok &= all(passed)

    # 8
    app = e.alloc(0x40)
    e.w32(app, 0x08000000)
    e.stub(APP_GET, lambda em: app)
    e.call(DISPATCH, am, ACT['Fn'], limit=2_000_000)
    via_open = is_card(screen())
    e.call(DISPATCH, am, ACT['DISP'], limit=2_000_000)
    via_close = not screen().any()
    print(f'8. 从原厂按键分发：Fn 打开 {via_open}，DISP 关闭 {via_close}')
    ok &= via_open and via_close

    # 9
    print(f'9. 代码区只读，全程没有写（写了仿真会直接报错停下）；V1 {len(code)} 字节，装在 {base:#x}..{end:#x}；断言={e.asserts}')
    ok &= not e.asserts
    switch.unlink()
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
