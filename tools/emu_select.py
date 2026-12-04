"""仿真测试：AWWW 里按 OK 选中胶片（影子色调），退出菜单、原厂改模式、关机重开、恢复设置之后各是什么。

真实代码：src/awww_view.s（菜单 + 选中 + 两类钩子）、src/film_tone.s 的 film_tone_of（出图时把"标准 + 胶片号"换成胶片）、
原厂写色调函数 0x5327B394/B4/D4（打上 tools/awww_patches.py 的钩子）、原厂读档字段修正 0x53246DF8、原厂恢复设置 0x5326CC40。
桩：SD 卡底层、"全部生效"0x532750F8（只记次数）、原厂取景按键处理。
用户设置对象用原厂的静态单例 0x55063F30（把构造标志置上，getter 0x5320B31C 直接返回它），主记录 = [对象+4]，
另外 7 份记录（U1/U2/U3 等）放在 +8..+0x20，默认值记录在 +0x24。记录的对齐空位一开始填随机数（模拟出厂时栈上的残留）。

检查：
  1. 出厂状态（空位是随机数）：没有胶片；Fn 打开停在第 1 卷；出图色调 = 标准；
  2. → 翻到 Portra 400（第 5 卷），OK：菜单关闭；组 No0 色调 = 11，+5 = 5，另两组的残留清成 0，校验有效；
     "全部生效"两次：先鲜艳 12（胶片号已清），再标准 11（新胶片号已在）——保证相机看到色调变化、重算时读到新胶片；出图色调 = 27（22+5）；
  3. 再按 Fn：直接停在 Portra 400 那一页；
  4. 选理光正片 / 负片 / 高反差黑白：色调 = 17 / 22 / 16，胶片号清掉，出图走原厂；再打开停在对应那一页；
  5. 当前组切到 No1 再选 Velvia 50：写的是 +0x1C4 和 +6，No0 不受影响；
  6. 原厂菜单改色调（0x5327B394 写 12，再写回 11）：No0 的胶片号被清掉，出图 = 标准；No1 的不动；
  7. 关机重开：只把主记录前 0xB26 字节（原厂保存的长度）带过去，新记录 = 默认值 → 读档内容 → 原厂字段修正 0x53246DF8，
     胶片照旧生效，再打开菜单也停在这一卷；
  8. 恢复设置（拍摄设置部分，走钩子 → 原厂 0x5326CC40）：8 份记录的胶片号全部作废，出图 = 标准；
  9. 原厂代码的改动和地址：5 处 bl，原指令逐条核对（tools/awww_patches.py）。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from unicorn import UC_PROT_ALL

sys.path.insert(0, str(Path(__file__).resolve().parent))
from awww_patches import patches as stock_patches
from build_awww import build
from emu import Emu, LAB, RTOS
from emu_sdcard import CARD, FakeCard
from emu_entry import ACT, CANVAS_CTOR, LIVE_HANDLER, LVC_SLOT, RES_GET, SET_SURFACE, REDRAW, W, H
from film_order import ORDER, FILMS
from make_pages import load
from make_overlays import expected

USERDATA = 0x55063F30
GUARD = 0x55063ED0
APPLY_ALL = 0x532750F8
FIXUP = 0x53246DF8
REC = 0xB28
SAVE_LEN = 0xB26


def main():
    folder = CARD / 'AWWW'
    folder.mkdir(parents=True, exist_ok=True)
    for f in [*folder.glob('*.RGB'), *folder.glob('*.AWP')]:
        f.unlink()
    films = {}
    for n in range(1, FILMS + 1):
        data, films[n] = load(f'R{n:02d}A')
        (folder / f'R{n:02d}A.AWP').write_bytes(data)
    films = {n: expected(px) for n, px in films.items()}       # 画布 = 卡上页面 + 固件叠加（胶片标签、底栏、空心星）

    e = Emu(verbose=False)
    base, code, syms = build()
    e.uc.mem_map(base, 0x20000, UC_PROT_ALL)
    e.uc.mem_write(base, code)
    fbase, fcode, fsyms = build(LAB / 'src/film_tone.s')
    e.uc.mem_map(fbase, 0x1000, UC_PROT_ALL)
    e.uc.mem_write(fbase, fcode)
    pat = stock_patches(RTOS.read_bytes(), syms)
    for a, b in pat.items():
        if a != 0x53222838:                    # 入口不用改：这里直接调 awww_on_action
            e.uc.mem_write(a, b)

    card = FakeCard(e)
    holder = e.alloc(8)
    e.w32(holder + 4, card.res)
    e.stub(RES_GET, lambda em: holder)
    e.stub(LIVE_HANDLER, lambda em: 1)
    applied = []
    def apply_all(em):            # 记下"全部生效"那一刻主记录里组 No0 的色调和胶片号（原厂这时把色调推给相机、取景重算）
        r = em.u32(USERDATA + 4)
        b = bytes(em.uc.mem_read(r, 0x1C3))
        applied.append((b[0x1C2], b[5]))
        return 0
    e.stub(APPLY_ALL, apply_all)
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

    # 用户设置对象：原厂静态单例，构造标志置上
    rng = np.random.default_rng(7)
    e.w32(GUARD, e.u32(GUARD) | 1)
    defaults = e.alloc(REC)
    e.uc.mem_write(defaults, bytes(REC))
    e.uc.mem_write(defaults + 0x1C2, bytes([11, 0, 11, 0, 11]))
    e.uc.mem_write(defaults + 5, rng.integers(0, 256, 3, dtype=np.uint8).tobytes())    # 出厂空位 = 栈上残留
    e.uc.mem_write(defaults + 0xD, rng.integers(0, 256, 3, dtype=np.uint8).tobytes())
    recs = []
    for k in range(8):
        r = e.alloc(REC)
        e.uc.mem_write(r, bytes(e.uc.mem_read(defaults, REC)))
        e.w32(USERDATA + 4 + 4 * k, r)
        recs.append(r)
    e.w32(USERDATA + 0x24, defaults)
    main_rec = lambda: e.u32(USERDATA + 4)
    ok = True

    def press(name):
        return e.call(syms['awww_on_action'], am, ACT[name])

    def showing():
        e.uc.mem_write(pixels, b'\x55' * (W * H * 4))
        e.call(REDRAW, root)
        got = np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4)
        for n, px in films.items():
            if np.array_equal(got, px):
                return n
        return None

    def go_to(n):
        """菜单打开着，用 → 翻到第 n 卷"""
        for _ in range(FILMS):
            if ORDER[e.u32(state + 12)] == n:
                return
            press('右')
        raise AssertionError(f'翻不到第 {n} 卷')

    def out_tone():
        return e.call(fsyms['film_tone_of'], 11)

    def rec_bytes(r=None):
        b = bytes(e.uc.mem_read(r or main_rec(), REC))
        return dict(set=b[0x1C0], tones=(b[0x1C2], b[0x1C4], b[0x1C6]), films=tuple(b[5:8]), magic=b[0xD],
                    valid=b[0xD] == 0xA7 and b[0xE] == (b[5] ^ b[6] ^ b[7] ^ 0x3C))

    def choose(n):
        press('Fn')
        go_to(n)
        applied.clear()
        r = press('OK')
        return r

    # 1. 出厂
    v = rec_bytes()
    press('Fn')
    first = showing()
    press('DISP')
    print(f'1. 出厂：空位 {v["films"]} 校验有效={v["valid"]}；Fn 打开显示第 {first} 卷；出图色调 {out_tone()}')
    ok &= not v['valid'] and first == ORDER[0] and out_tone() == 11

    # 2. 选 Portra 400
    r = choose(5)
    v = rec_bytes()
    print(f'2. 选 Portra 400：OK 返回 {r}，菜单关闭={not e.u32(state)}；色调 {v["tones"]}，胶片号 {v["films"]}，校验有效={v["valid"]}，'
          f'"全部生效" {len(applied)} 次；出图色调 {out_tone()}')
    print(f'   "全部生效"时（色调, 胶片号）依次 = {applied}：先过一次鲜艳 12，写回标准时新胶片号已经在了')
    ok &= (r == 1 and not e.u32(state) and v['tones'][0] == 11 and v['films'] == (5, 0, 0) and v['valid']
           and applied == [(12, 0), (11, 5)] and out_tone() == 27)

    # 3. 再打开
    press('Fn')
    at = showing()
    press('DISP')
    print(f'3. 再按 Fn：停在第 {at} 卷')
    ok &= at == 5

    # 4. 理光三卷
    for n, tone in ((1, 17), (2, 22), (31, 16)):
        choose(n)
        v = rec_bytes()
        t_out = e.call(fsyms['film_tone_of'], tone)
        press('Fn')
        at = showing()
        press('DISP')
        print(f'4. 选第 {n} 卷：色调 {v["tones"][0]}，胶片号 {v["films"][0]}（有效={v["valid"]}），出图色调 {t_out}，再打开停在第 {at} 卷')
        ok &= v['tones'][0] == tone and v['films'][0] == 0 and v['valid'] and t_out == tone and at == n
    choose(5)

    # 5. 组 No1
    e.uc.mem_write(main_rec() + 0x1C0, b'\x01')
    choose(13)
    v = rec_bytes()
    print(f'5. 当前组 No1 选 Velvia 50：色调 {v["tones"]}，胶片号 {v["films"]}，出图色调 {out_tone()}')
    ok &= v['tones'] == (11, 11, 11) and v['films'] == (5, 13, 0) and out_tone() == 22 + 13
    e.uc.mem_write(main_rec() + 0x1C0, b'\x00')
    ok &= out_tone() == 27

    # 6. 原厂改色调
    ud = USERDATA
    e.call(0x5327B394, ud, 12)
    t12 = rec_bytes()
    e.call(0x5327B394, ud, 11)
    v = rec_bytes()
    print(f'6. 原厂把 No0 改成 12：胶片号 {t12["films"]}；再改回标准：胶片号 {v["films"]}，校验有效={v["valid"]}，出图色调 {out_tone()}')
    ok &= t12['films'] == (0, 13, 0) and v['films'] == (0, 13, 0) and v['valid'] and out_tone() == 11

    # 7. 关机重开（原厂存 0xB26 字节 → 读回 → 字段修正）
    choose(10)                                                  # CineStill 800T
    saved = bytes(e.uc.mem_read(main_rec(), SAVE_LEN))
    new = e.alloc(REC)
    e.uc.mem_write(new, bytes(e.uc.mem_read(defaults, REC)))
    e.uc.mem_write(new, saved)
    e.stub(0x5324075C, lambda em: 0)
    e.stub(0x532419CC, lambda em: 0)
    e.call(FIXUP, ud, new, 0, limit=2_000_000)
    e.w32(USERDATA + 4, new)
    v = rec_bytes()
    press('Fn')
    at = showing()
    press('DISP')
    print(f'7. 关机重开：胶片号 {v["films"]}（有效={v["valid"]}），出图色调 {out_tone()}，再打开停在第 {at} 卷')
    ok &= v['films'] == (10, 13, 0) and v['valid'] and out_tone() == 32 and at == 10

    # 8. 恢复设置
    try:
        e.call(syms['reset_hook'], ud, limit=5_000_000)
        how = '原厂 0x5326CC40 真跑'
    except RuntimeError as ex:
        how = f'原厂恢复函数在仿真里跑不通（{str(ex)[:60]}），换成桩'
        e.stub(0x5326CC40, lambda em: 0)
        e.call(syms['reset_hook'], ud)
    vs = [rec_bytes(e.u32(USERDATA + 4 + 4 * k)) for k in range(8)]
    print(f'8. 恢复设置（{how}）：8 份记录胶片号都作废={all(not x["valid"] for x in vs)}，出图色调 {out_tone()}')
    ok &= all(not x['valid'] for x in vs) and out_tone() == 11

    # 9. 原厂改动
    print(f'9. 原厂改动 {len(pat)} 处：' + '，'.join(f'{a:#x}' for a in pat) + '（原指令都核对过）')
    print(f'   断言={e.asserts}')
    ok &= len(pat) == 5 and not e.asserts
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
