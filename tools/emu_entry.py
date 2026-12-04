"""仿真测试：AWWW 入口 / 退出整条串起来。

按键链路（静态 + 仿真查明）：
  SwitchModel 按键事件 {AppEvent 编号, 按下/松开} → UI 队列 → ActionModel::OnEvent 0x532231E4
  → 翻译成动作号（Fn 按下 0x16、DISP 按下 0x36、OK 0x32、左 0x20、右 0x23、ADJ 右/按/左 0x10/0x0E/0x0B）
  → 0x53221A1C 按"当前界面编号"分发；当前界面是取景（0x08000000 / 0x08000002）时，在 0x53222838
    调用取景专用处理 0x5320C844(ActionModel, 动作号)。
入口只改这一条调用：bl 0x5320C844 → bl awww_on_action，不处理的按键原样尾调用 0x5320C844。

测试内容（AWWW 代码是 src/awww_view.s 汇编出来的真实代码；Resource 读卡、Canvas、AddChild、SetVisible、
Canvas 重绘全是原厂代码；只有 SD 卡底层、原厂取景按键处理 0x5320C844 换成记录桩）：
  1. 卡上没有 AWWW 文件 / 没插卡：Fn → 打开固件里的提示页（画布 = work/hint/hint.png），不读卡、不分配内存；
     提示页上 ←、→、OK、ADJ 都吞掉、页面不变；DISP 关闭，画布清空，不调释放；
  2. 有文件：OK → 原厂；Fn → 打开，原厂重绘后画布 = 整页；
  3. 打开中：左、右、Fn、ADJ 都被吞掉，原厂收不到（OK 是选中，见 emu_select.py；ADJ 切收藏页见 emu_fav.py）；
  4. DISP → 关闭，原厂重绘后画布清空，页面内存还给原厂内存池；
  5. 关闭后：DISP 回到原厂；再按 Fn 能再次打开（复用同一个视图）；
  6. 在仿真内存里把 0x53222838 改成 bl awww_on_action，从原厂按键分发 0x53221A1C 进来，Fn 能打开、DISP 能关闭。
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
from make_pages import load
from make_overlays import expected

CANVAS_CTOR = 0x5339199C
SET_SURFACE = 0x53391A30
REDRAW = 0x53391B14
LIVE_HANDLER = 0x5320C844
LVC_SLOT = 0x55063918
RES_GET = 0x53627BDC
DISPATCH = 0x53221A1C
CALL_SITE = 0x53222838
APP_GET = 0x5320AEFC
W, H = 720, 480
ACT = {'Fn': 0x16, 'DISP': 0x36, 'OK': 0x32, '左': 0x20, '右': 0x23, 'ADJ右': 0x10, 'ADJ按': 0x0E, 'ADJ左': 0x0B}


def bl(frm, to):
    off = (to - frm - 8) >> 2
    assert -(1 << 23) <= off < (1 << 23), 'bl 够不到'
    return struct.pack('<I', 0xEB000000 | (off & 0xFFFFFF))


def main():
    page_file = CARD / 'AWWW/R01A.AWP'          # 显示位置 0 = 胶片 1
    page_file.parent.mkdir(parents=True, exist_ok=True)
    for f in [*page_file.parent.glob('*.RGB'), *page_file.parent.glob('*.AWP')]:
        f.unlink()
    data, page = load('R01A')
    page = expected(page)                                    # 画完之后盖固件叠加（胶片标签、底栏、空心星）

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

    # 取景控制器（只放根视图）+ 原厂 Canvas 根视图 + 720x480 画布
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
    am = e.alloc(0x800)          # ActionModel（入口函数只把它原样传回原厂）
    state = syms['awww_state']
    ok = True

    def press(name, via=None):
        stock.clear()
        if via:
            return via(name)
        return e.call(syms['awww_on_action'], am, ACT[name])

    def screen(smear=True):
        if smear:                                            # 先涂脏，确认原厂真的重画了
            e.uc.mem_write(pixels, b'\x55' * (W * H * 4))
        e.call(REDRAW, root)
        return np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4)

    def opened():
        return e.u32(state)

    # 1. 卡上没有文件 → 提示页；没插卡（Resource 为空）→ 同样是提示页
    hint = np.asarray(Image.open(LAB / 'work/hint/hint.png').convert('RGB'))
    hint = np.dstack([hint, np.full((H, W), 255, np.uint8)])
    for case in ('卡上没有 AWWW 文件', '没插卡'):
        if case == '没插卡':
            res_backup = e.u32(holder + 4)
            e.w32(holder + 4, 0)
        card.allocs.clear()
        r = press('Fn')
        got = screen()
        is_hint = np.array_equal(got, hint)
        Image.fromarray(got[..., :3]).save(LAB / 'work/emu/entry_hint.png')
        side = []
        for n in ('左', '右', 'OK', 'ADJ右', 'Fn'):
            side.append((press(n), list(stock)))
        still = np.array_equal(screen(smear=False), hint)      # 没有要重画的：画布保持提示页
        r_disp = press('DISP')
        cleared = not screen().any()
        print(f'1. {case}，按 Fn：返回 {r}，AWWW 打开后画布=提示页 {is_hint}；←→/OK/ADJ/Fn 吞掉={all(x == 1 and not s for x, s in side)}，'
              f'提示页不变={still}；DISP 关闭={r_disp == 1 and not opened()}，画布清空={cleared}；读卡/释放={card.allocs}，断言={e.asserts}')
        ok &= (r == 1 and is_hint and all(x == 1 and not s for x, s in side) and still and r_disp == 1
               and not opened() and cleared and not card.allocs and not e.asserts)
        if case == '没插卡':
            e.w32(holder + 4, res_backup)

    # 2. 放上文件
    page_file.write_bytes(data)
    r = press('OK')
    print(f'2. 有 R01A，按 OK：原厂收到 {[hex(a) for a in stock]}')
    ok &= stock == [0x32]
    card.allocs.clear()
    r = press('Fn')
    got = screen()
    same = np.array_equal(got, page)
    Image.fromarray(got[..., :3]).save(LAB / 'work/emu/entry_open.png')
    print(f'   按 Fn：返回 {r}，原厂收到 {stock}，AWWW 打开={opened()}，读卡分配={card.allocs}，重绘后画布=整页 {same}，断言={e.asserts}')
    ok &= r == 1 and stock == [] and opened() == 1 and same and not e.asserts
    view = e.u32(state + 4)

    # 3. 打开中按其他键
    eaten = []
    for n in ('Fn', 'ADJ右', 'ADJ左', '左', '右'):   # 卡上只有 R01A：左右读不到新页，停在原地（OK = 选中，见 emu_select）；
                                                    # ADJ 两次 = 切到收藏（空着 → 收藏空页，R01A 先还回去）再切回胶片（重读 R01A）
        r = press(n)
        eaten.append((n, r, list(stock)))
    print(f'3. 打开中：{[(n, r) for n, r, s in eaten]}，原厂收到 {[s for *_, s in eaten if s]}')
    still = np.array_equal(screen(smear=False), page) and e.u32(state + 12) == 0   # 没有要重画的，画布保持原页、位置不变
    print(f'   左右找不到别的胶片页：仍显示原页={still}')
    ok &= all(r == 1 and not s for _, r, s in eaten) and opened() == 1 and still

    # 4. DISP 关闭
    card.allocs.clear()
    r = press('DISP')
    got = screen()
    print(f'4. 按 DISP：返回 {r}，原厂收到 {stock}，AWWW 打开={opened()}，释放={card.allocs}，'
          f'重绘后画布已清空={not got.any()}，页面指针={e.u32(view + 0xF0):#x}')
    ok &= r == 1 and stock == [] and not opened() and not got.any() and card.allocs and card.allocs[-1][0] == '释放'

    # 5. 关闭后
    press('DISP')
    s1 = list(stock)
    press('Fn')
    got = screen()
    print(f'5. 关闭后按 DISP：原厂收到 {[hex(a) for a in s1]}；再按 Fn：AWWW 打开={opened()}，'
          f'复用视图={e.u32(state + 4) == view}，画布=整页 {np.array_equal(got, page)}')
    ok &= s1 == [0x36] and opened() == 1 and e.u32(state + 4) == view and np.array_equal(got, page)
    press('DISP')

    # 6. 从原厂按键分发进来（调用点在仿真内存里改成 bl awww_on_action）
    orig = bytes(e.uc.mem_read(CALL_SITE, 4))
    assert orig == bl(CALL_SITE, LIVE_HANDLER), '原厂调用点和预期不一致'
    e.uc.mem_write(CALL_SITE, bl(CALL_SITE, syms['awww_on_action']))
    app = e.alloc(0x40)
    e.w32(app, 0x08000000)       # 当前界面 = 取景
    e.stub(APP_GET, lambda em: app)

    def via(name):
        return e.call(DISPATCH, am, ACT[name], limit=2_000_000)
    r_ok = press('OK', via)
    s_ok = list(stock)
    press('Fn', via)
    o1 = opened()
    got = screen()
    press('DISP', via)
    o2 = opened()
    e.w32(app, 0x04000000)       # 当前界面 = 回放：根本走不到这个调用点
    press('Fn', via)
    o3 = opened()
    print(f'6. 原厂分发 0x53221A1C → 改过的调用点：OK 交给原厂 {[hex(a) for a in s_ok]}；Fn 打开={o1}（画布=整页 {np.array_equal(got, page)}）；'
          f'DISP 后打开={o2}；回放界面按 Fn 打开={o3}，原厂取景处理收到 {stock}')
    ok &= s_ok == [0x32] and o1 == 1 and np.array_equal(got, page) and o2 == 0 and o3 == 0 and stock == []
    e.uc.mem_write(CALL_SITE, orig)
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
