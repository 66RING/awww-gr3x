"""仿真测试：V8 完整固件（src/v8_film.s + 52 卷出图 + 质感出图 + 图标改动），按真机布置：
整个追加区装在 RTOS 末尾，RTOS 映像设成只读 + 可执行（往代码区写会直接报错），原厂代码按 tools/build_v8.py 的改动打好。
真实代码：V8 界面和挂点、质感出图（tex_fx.c 编出来的汇编）、原厂写色调函数（带钩子）、原厂读档修正、原厂恢复设置、原厂视图
（GroupView / Canvas / 重画 / SetVisible）、一级页表（RTOS 映像里的静态表）。
桩：SD 卡底层（tools/emu_sdcard.py 的 FakeCard，卡上放 work/awww_card_v8/AWWW 的 74 页）、"全部生效"、原厂取景按键处理；
出图那边：本地时间、毫秒时钟、刷缓存、DramController 实例、operator new / delete（记下来核对）。

界面（画布逐像素和"卡上页面 + 应有的叠加图"比）：
  1. 关闭状态：OK 以外的键原样交给原厂；
  2. 主记录里有 V5D 的诊断记录（+0x76 = 0xD4）：第一次按键就整组清零，其余字节不动；
  3. 没插卡：OK 打开提示页，别的键不动，OK 关闭并吞掉松开；
  4. V7 留下的主记录（选着第 5 卷、V7 格式的收藏和质感）：OK 打开落在第 5 卷，画布 = 页面 + 空心星 + 已装卷；V7 的收藏、质感原样有效；
  5. → / ← 走完 52 卷（循环）；同时最多 2 页在内存；未装卷的卷显示灰标签；
  6. OK 装卷：胶片号、校验、"全部生效" (12,n) → (11,n)、出图色调；菜单不关、标签变绿；再按 OK 卸卷：回标准，标签变灰，菜单还开着；
     装着 A 卷时在 B 卷上 OK 直接换成 B；
  7. 理光正片 / 负片 / 高反差：OK 装卷 = 原厂色调 17 / 22 / 16，标签变绿；再 OK 卸卷 → 标准；
  8. ↑ 加星；ADJ 右 → 质感页，四项 ↑↓ 循环、档位 ←→ 循环，写进主记录 +0x55/56/61/62 并有校验；OK 不关菜单；
  9. 关于页 ↑↓ 循环；OK 不关；本机信息页盖诊断数字（16 个字，逐位核对）；ADJ 右循环到收藏页（顶栏、页码 01 / 01、星、标签）；
 10. 收藏页：←→ 只在有星的卷之间走，页码跟着变；收藏页 OK 也是装卷 / 卸卷；去掉所有星 → 收藏空页，只认 ADJ / DISP；
 11. DISP 关闭：吞掉随后的长按 / 松开，别的键清标志照常；
 12. 打开时把视图挪到根视图子表最后（另有子视图加在后面也一样）；
 13. 原厂 SetVisible 从外面把菜单藏起来：记次数和调用者，自己关不记；
 14. 半按 / 全按快门、MENU、PLAY 按下：菜单开着就先关（记下消息），松开和别的消息不管；菜单关着不管；路由挂点寄存器原样交回；
 15. 原厂菜单改色调清胶片号；关机重开胶片、收藏、质感都还在；恢复设置只作废胶片号；
 16. 质感设置被破坏（校验不对）：显示第 0 档，换档时先清零再写；
 17. 代码区只读、全程没被写；没有断言；页面全部释放。
质感出图（JPEG 编码前挂点，逐字节和 tools/tex_model.py 比）：
 18. 挂点：除 r1（+0xF8，原厂那条）外寄存器和标志原样交回；
 19. 四项全关 / 录像 / 没有主记录：一个字节都不动，不刷缓存、不申请内存、不计数；
 20. 各档组合（主图 4:2:2 / 4:2:0、行宽大于宽）：主图和同比例预览图 = 模型，比例不同的小图不动，行尾空白不动；
     每张图读前、写后各刷一遍 Y 和 CbCr；HDF 开着才申请 96KB 工作区并释放；诊断计数、结果、耗时、描述符；
 21. 安全检查：回放编辑标志、请求 / 输出标志、描述符格式 / 尺寸 / 对齐 / 只读地址 / 平面重叠、预览图和主图重叠、拍摄属性在只读区：
     整张不动（或只跳过那张预览图），结果码对；工作区申请失败：HDF 跳过、别的照做；
 22. 全尺寸 6000x4000（四项全开、HDF 强）：和模型逐字节相同，记下仿真耗时。
出图调色（tools/emu_tuning.py，拍照和取景各一遍）：
 23. V8 补丁、没有主记录：原厂色调 0–24 逐字节相同；
 24. 第 3 / 5 / 13 / 24 / 35 / 36 / 44 / 52 卷：和完整版（默认装载地址）同条件输出逐字节相同，且和标准不同；
 25. 录像（主记录 +0x44 ≠ 0）也用胶片色（V8 的 FILM_IN_MOVIE）。
用法：.venv/bin/python -I tools/emu_v8.py [--quick]（--quick 跳过 22 的全尺寸；--ui 只跑界面）
"""
import shutil
import struct
import sys
import time
from pathlib import Path

import numpy as np
from unicorn import UC_PROT_READ, UC_PROT_EXEC
from unicorn import arm_const as A

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_v8 import blob_and_patches, ICON_DIR
from emu import Emu, LAB, BASE as RTOS_BASE, align
from emu_sdcard import CARD, FakeCard
from emu_entry import CANVAS_CTOR, LIVE_HANDLER, LVC_SLOT, RES_GET, SET_SURFACE, REDRAW, W, H
from make_pages import decode as decode_page
from make_hint import decode as decode_hint
from design_v8 import decode_sprite
from film_order import ORDER8 as ORDER, FILMS8 as FILMS, FITTED8
import emu_tuning as T
from emu_film_tone import user_record
from film_tables import build_patch
import tex_model as TM

ACT = {'Fn': 0x16, 'DISP': 0x36, 'OK': 0x32, '左': 0x20, '右': 0x23, '上': 0x1A, '下': 0x1D,
       'ADJ右': 0x10, 'ADJ按': 0x0E, 'ADJ左': 0x0B, 'MENU': 0x0A}
USERDATA, GUARD, APPLY_ALL, FIXUP, REC, SAVE_LEN = 0x55063F30, 0x55063ED0, 0x532750F8, 0x53246DF8, 0xB28, 0xB26
DIAG = [0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x37, 0x3D, 0x3E, 0x3F, 0x55, 0x56, 0x57, 0x61, 0x62, 0x63, 0x69, 0x6A, 0x6B, 0x75, 0x76, 0x77]
TEX_OFFS, TEX_LEVELS = (0x55, 0x56, 0x61, 0x62), (4, 4, 3, 8)
V7_TEX_OFFS = (0x55, 0x56, 0x57, 0x61, 0x62)
FAV_BYTES = (0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x3E, 0x3F)
CARD_SRC = LAB / 'work/awww_card_v8/AWWW'
OVBLOB = (LAB / 'src/awww8_overlay.bin').read_bytes()
OV_TAB_FAV, OV_STAR_ON, OV_STAR_OFF, OV_BADGE_ON, OV_BADGE_OFF, OV_FAV_EMPTY, OV_DIG, OV_HEX = 0, 1, 2, 3, 4, 5, 6, 46
HEX_W, DIAG_X, DIAG_Y, DIAG_DX, DIAG_DY = 10, 252, 328, 8 * 10 + 12, 20
# 视图字段（v8_film.s）
V_TAB, V_POS, V_ITEM, V_ABOUT = 0xF4, 0xF8, 0xFC, 0x100
D_HIDES, D_LR1, D_LR2, D_MSG, J_CNT, J_FLAG, J_A, J_B = 0x104, 0x108, 0x10C, 0x110, 0x114, 0x118, 0x11C, 0x138
DIAG_OFFS = (D_HIDES, D_LR1, D_LR2, D_MSG, J_CNT, J_FLAG, J_A, J_A + 4, J_A + 8, J_A + 0xC, J_A + 0x10, J_A + 0x14,
             J_A + 0x18, J_B + 4, J_B + 0x10, J_B + 0x14)
SET_VISIBLE, ROUTE, ROUTE_CONT, NEEDS_DISPLAY = 0x533AD3C0, 0x5316F3B8, 0x5316F3BC, 0x533AD308
GROUPVIEW_CTOR = 0x53393CB4
# 出图那边的原厂函数（桩）
USERDATA_GET, DT_INST, LOCAL_TIME, NOW_MS = 0x5320B31C, 0x536BD838, 0x536B6510, 0x536AFBE4
DRAM_INST, CACHE_FLUSH, OP_NEW, OP_DELETE = 0x536BBC30, 0x536BBC3C, 0x536AF2A8, 0x536AF2E4
WORK_LEN = TM.WORK_LEN


def load_v8(e):
    """V8 追加区 + 全部补丁装进仿真，RTOS 映像设成只读 + 可执行。"""
    base, blob, pt, syms, finfo = blob_and_patches()
    end = base + len(blob)
    mapped_end = RTOS_BASE + align(len(e.rtos))
    if end > mapped_end:
        e.map(mapped_end, align(end) - mapped_end)
    e.uc.mem_write(base, blob)
    for a, b in pt.items():
        e.uc.mem_write(a, b)
    e.uc.mem_protect(RTOS_BASE, align(end) - RTOS_BASE, UC_PROT_READ | UC_PROT_EXEC)
    return base, blob, pt, syms, finfo


def put(out, k, at=None):
    x, y, rgb = decode_sprite(OVBLOB, k)
    if at:
        x, y = at
    out[y:y + rgb.shape[0], x:x + rgb.shape[1], :3] = rgb
    out[y:y + rgb.shape[0], x:x + rgb.shape[1], 3] = 255


# =====================================================================================================================
def ui_checks(report):
    folder = CARD / 'AWWW'
    if folder.exists():
        shutil.rmtree(folder)
    e = Emu(verbose=False, fast=True)
    base, blob, pt, syms, finfo = load_v8(e)
    end = base + len(blob)
    fsyms = finfo['syms']

    card = FakeCard(e)
    holder = e.alloc(8)
    e.w32(holder + 4, card.res)
    e.stub(RES_GET, lambda em: holder)
    stock = []
    e.stub(LIVE_HANDLER, lambda em: stock.append(em.r(1)) or 1)
    applied = []

    def apply_all(em):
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

    rng = np.random.default_rng(8)
    e.w32(GUARD, e.u32(GUARD) | 1)
    defaults = e.alloc(REC)
    e.uc.mem_write(defaults, bytes(REC))
    e.uc.mem_write(defaults + 0x1C2, bytes([11, 0, 11, 0, 11]))
    for k in range(8):
        r = e.alloc(REC)
        e.uc.mem_write(r, bytes(e.uc.mem_read(defaults, REC)))
        e.w32(USERDATA + 4 + 4 * k, r)
    e.w32(USERDATA + 0x24, defaults)
    rec = lambda: e.u32(USERDATA + 4)
    rbyte = lambda o: bytes(e.uc.mem_read(rec() + o, 1))[0]
    wbyte = lambda o, v: e.uc.mem_write(rec() + o, bytes([v]))
    r0 = rec()
    for o in DIAG:
        e.uc.mem_write(r0 + o, bytes([int(rng.integers(1, 256))]))
    e.uc.mem_write(r0 + 0x76, b'\xD4')
    e.uc.mem_write(r0 + 5, bytes([5, 0, 0]))
    e.uc.mem_write(r0 + 0xD, bytes([0xA7, 5 ^ 0x3C, 0]))

    pages = {}

    def page(name):
        if name not in pages:
            pages[name] = decode_page((CARD_SRC / f'{name}.AWP').read_bytes())
        return pages[name]
    hint = decode_hint((LAB / 'src/awww_hint.bin').read_bytes())

    def live():
        a = sum(1 for x in card.allocs if x[0] == '分配')
        return a - sum(1 for x in card.allocs if x[0] == '释放')
    peak = [0]

    def press(name_or_act):
        stock.clear()
        applied.clear()
        a = ACT.get(name_or_act, name_or_act)
        r = e.call(syms['awww_on_action'], am, a)
        peak[0] = max(peak[0], live())
        return r

    def screen():
        e.uc.mem_write(pixels, b'\x55' * (W * H * 4))
        e.call(REDRAW, root)
        return np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4).copy()

    def blank():
        return not screen().any()                        # 原厂重画先把画布清零；我们不画 = 全 0

    def kids():
        k0, k1 = e.u32(root + 0xC), e.u32(root + 0x10)
        return [e.u32(p) for p in range(k0, k1, 4)]

    def view():
        for v in kids():
            if v and e.u32(v) == syms['awww_vtable']:
                return v
        return 0
    vf = lambda o: e.u32(view() + o)
    pos = lambda: vf(V_POS)
    tab = lambda: vf(V_TAB)
    film = lambda: ORDER[pos()]
    is_open = lambda: view() != 0 and bytes(e.uc.mem_read(view() + 0x9E, 1))[0] != 0
    out_tone = lambda: e.call(fsyms['film_tone_of'], 11)

    def films():
        b = bytes(e.uc.mem_read(rec(), 0x10))
        return tuple(b[5:8]), b[0xD] == 0xA7 and b[0xE] == (b[5] ^ b[6] ^ b[7] ^ 0x3C)

    def starred():
        b = bytes(e.uc.mem_read(rec(), 0x40))
        s = 0x6B
        for o in FAV_BYTES:
            s ^= b[o]
        if b[0x37] != 0x5F or b[0x3D] != s:
            return set()
        return {n for n in range(1, FILMS + 1) if b[FAV_BYTES[(n - 1) // 8]] >> ((n - 1) % 8) & 1}

    def tex():
        b = bytes(e.uc.mem_read(rec(), 0x70))
        s = 0x51
        for o in TEX_OFFS:
            s ^= b[o]
        return tuple(b[o] for o in TEX_OFFS), b[0x63] == 0x3E and b[0x69] == s

    def cur():
        (f, _, _), ok = films()
        t = rbyte(0x1C2)
        return {17: 1, 22: 2, 16: 31}.get(t, f if (t == 11 and ok and f >= 3) else 0)

    def film_exp(n=None, fav=False, k=None, m=None):
        n = n or film()
        out = page(f'R{n:02d}A').copy()
        if fav:
            put(out, OV_TAB_FAV)
            for s, v in enumerate((k // 10, k % 10, m // 10, m % 10)):
                put(out, OV_DIG + 10 * s + v)
        put(out, OV_STAR_ON if n in starred() else OV_STAR_OFF)
        put(out, OV_BADGE_ON if cur() == n else OV_BADGE_OFF)
        return out

    def about_exp(k):
        out = page(f'A0{k + 1}A').copy()
        if k == 0:
            v = view()
            for i, o in enumerate(DIAG_OFFS):
                val = e.u32(v + o)
                x, y = DIAG_X + (i & 3) * DIAG_DX, DIAG_Y + (i >> 2) * DIAG_DY
                for d in range(8):
                    put(out, OV_HEX + ((val >> (28 - 4 * d)) & 15), (x + d * HEX_W, y))
        return out

    def tex_exp():
        i = vf(V_ITEM)
        return page(f'S0{i + 1}{chr(65 + tex()[0][i] if tex()[1] else 65)}')

    def fav_empty_exp():
        out = np.full((H, W, 4), 0x55, np.uint8)
        put(out, OV_FAV_EMPTY)
        return out
    same = lambda want: np.array_equal(screen(), want)

    def idle(want):
        """什么都没变：原厂不重画（画布保持填进去的 0x55）；强制标脏重画以后仍是原来那页"""
        quiet = (screen() == 0x55).all()
        e.call(NEEDS_DISPLAY, view())
        return quiet and same(want)

    # 1
    before = bytes(e.uc.mem_read(rec(), REC))
    for name in ('Fn', '左', '右', '上', '下', 'DISP', 'MENU', 'ADJ按', 'ADJ右', 'ADJ左'):
        r = press(name)
        report(r == 1 and stock == [ACT[name]], f'1. 关闭状态 {name} 交给原厂 {[hex(x) for x in stock]}：')
    after = bytes(e.uc.mem_read(rec(), REC))
    changed = {i for i in range(REC) if before[i] != after[i]}
    # 2
    report(changed == {o for o in DIAG if before[o]} and all(after[o] == 0 for o in DIAG) and films() == ((5, 0, 0), True),
           f'2. 诊断记录整组清零：改过的字节 {sorted(hex(i) for i in changed)}，胶片号仍 {films()}：')

    # 3 没插卡
    r = press('OK')
    s3 = np.array_equal(screen()[..., :3], hint[..., :3])
    moves = []
    for name in ('左', '右', '上', '下', 'ADJ右', 'ADJ左'):
        moves.append((press(name), list(stock), e.u32(view() + 0xF0)))
    press('OK')
    closed = not is_open() and blank()
    eat = rbyte(0x2F)
    rel = (press(0x35), list(stock))
    after_rel = (press('左'), list(stock))
    report(r == 1 and s3 and all(m == (1, [], 1) for m in moves) and closed and eat == 0xE8 and rel == (1, []) and after_rel == (1, [0x20])
           and live() == 0,
           f'3. 没插卡：OK 打开提示页 {s3}，其余键不动 {all(m == (1, [], 1) for m in moves)}，OK 关闭 {closed}（吞键标志 {eat:#x}），'
           f'松开吞掉 {rel}，之后 ← 照常 {after_rel}：')

    # 插卡
    folder.mkdir(parents=True)
    for f in CARD_SRC.glob('*.AWP'):
        shutil.copy(f, folder / f.name)
    # 4：V7 留下的收藏（5 个字节 + 校验，+0x3E/3F 是 0）和质感（5 项，漏光 0）
    r = rec()
    for o in FAV_BYTES + (0x37, 0x3D, 0x57, 0x63, 0x69):
        e.uc.mem_write(r + o, b'\0')
    e.uc.mem_write(r + 0x1F, bytes([1 << 7]))                # V7 收藏第 24 卷：第 23 位 = +0x1F 的第 7 位
    s = 0x6B ^ (1 << 7)
    e.uc.mem_write(r + 0x37, bytes([0x5F]))
    e.uc.mem_write(r + 0x3D, bytes([s]))
    v7tex = dict(zip(V7_TEX_OFFS, (2, 1, 0, 1, 0)))           # 颗粒中、HDF 弱、漏光关、日期、3:2
    t = 0x51
    for o, v in v7tex.items():
        e.uc.mem_write(r + o, bytes([v]))
        t ^= v
    e.uc.mem_write(r + 0x63, bytes([0x3E]))
    e.uc.mem_write(r + 0x69, bytes([t]))
    press('OK')
    s4 = film() == 5 and tab() == 1 and is_open() and same(film_exp())
    report(s4 and live() == 1 and starred() == {24} and tex() == ((2, 1, 1, 0), True),
           f'4. V7 的记录：OK 打开第 {film()} 卷（位置 {pos()}），画布 = 页面 + 空心星 + 已装卷 {s4}；收藏 {starred()}，质感 {tex()}：')

    # 5
    seen = []
    for _ in range(FILMS):
        press('右')
        seen.append(film())
    i5 = ORDER.index(5)
    want = ORDER[i5 + 1:] + ORDER[:i5 + 1]
    back = []
    for _ in range(3):
        press('左')
        back.append(film())
    s5 = same(film_exp())
    report(seen == want and back == [ORDER[i5 - 1], ORDER[i5 - 2], ORDER[i5 - 3]] and peak[0] <= 2 and s5 and cur() == 5,
           f'5. → 走完 52 卷（循环）{seen == want}，← 往回 {back}，未装卷标签 {s5}，最多同时 {peak[0]} 页：')

    # 6
    n = film()
    press('OK')
    f6, v6 = films()
    ap = list(applied)
    t6 = out_tone()
    s6a = is_open() and same(film_exp()) and cur() == n
    press('OK')
    f6b = films()
    t6b = out_tone()
    s6b = is_open() and same(film_exp()) and cur() == 0 and rbyte(0x2F) == 0
    press('OK')                                          # 再装上 n，然后到 n+1 那卷直接换
    press('右')
    n2 = film()
    press('OK')
    s6c = films()[0] == (n2, 0, 0) and out_tone() == 22 + n2 and same(film_exp()) and is_open()
    report(f6 == (n, 0, 0) and v6 and ap == [(12, n), (11, n)] and t6 == 22 + n and s6a and f6b[0] == (0, 0, 0) and t6b == 11 and s6b
           and s6c and live() == 1,
           f'6. OK 装第 {n} 卷：胶片号 {f6} 有效={v6}，"全部生效" {ap}，出图色调 {t6}，菜单开着、绿标签 {s6a}；再 OK 卸卷 {f6b[0]} '
           f'色调 {t6b}、灰标签 {s6b}；在第 {n2} 卷上 OK 直接换 {s6c}：')

    # 7
    modes = []
    for want_film, want_tone in ((1, 17), (2, 22), (31, 16)):
        while film() != want_film:
            press('右')
        press('OK')
        a = (rbyte(0x1C2), cur(), same(film_exp()), is_open())
        press('OK')
        b = (rbyte(0x1C2), cur(), is_open())
        modes.append((want_film, a, b))
    ok7 = all(a == (wt, wf, True, True) and b == (11, 0, True) for (wf, a, b), wt in zip(modes, (17, 22, 16)))
    report(ok7 and out_tone() == 11, f'7. 原厂模式（卷, 装卷后 (色调, 当前, 画面, 开着), 卸卷后 (色调, 当前, 开着)）{modes}：')

    # 8
    while film() != 13:
        press('右')
    press('上')
    star8 = starred() == {13, 24} and same(film_exp())
    press('ADJ右')
    s8 = [tab() == 2 and same(tex_exp()) and vf(V_ITEM) == 0]
    press('下')
    press('右')
    s8.append(same(page('S02C')) and tex() == ((2, 2, 1, 0), True))          # HDF 弱 → 中
    press('右'); press('右')
    s8.append(same(page('S02A')) and tex() == ((2, 0, 1, 0), True))          # 中 → 强 → 关（循环）
    press('左')
    s8.append(same(page('S02D')) and tex() == ((2, 3, 1, 0), True))          # 关 ← 强（循环）
    press('下'); press('下')
    for _ in range(9):
        press('右')                                    # 8 档循环一圈多一格 → 4:3
    s8.append(vf(V_ITEM) == 3 and same(page('S04B')) and tex() == ((2, 3, 1, 1), True))
    press('下')
    s8.append(vf(V_ITEM) == 0 and same(page('S01C')))  # 4 项循环回颗粒（中）
    press('上')
    s8.append(vf(V_ITEM) == 3 and same(page('S04B')))
    press('OK')
    s8.append(is_open() and idle(page('S04B')) and tex() == ((2, 3, 1, 1), True) and vf(V_ITEM) == 3 and stock == [])
    report(star8 and all(s8), f'8. ↑ 加星 {star8}；质感页 四项 / 档位循环、记录、OK 不关 {s8}：')

    # 9
    press('ADJ右')
    s9 = [tab() == 3 and same(about_exp(0))]
    for name, k in (('下', 1), ('下', 2), ('下', 0), ('上', 2)):
        press(name)
        s9.append(vf(V_ABOUT) == k and same(about_exp(k)))
    press('OK')
    s9.append(is_open() and idle(about_exp(2)) and vf(V_ABOUT) == 2 and stock == [])
    press('下')
    e.w32(view() + D_LR2, 0x89ABCDEF)                     # 诊断数字逐位核对：随便放一个
    s9.append(same(about_exp(0)))
    e.w32(view() + D_LR2, 0)
    press('ADJ右')
    order_fav = [x for x in ORDER if x in (13, 24)]
    k13 = order_fav.index(13) + 1
    s9.append(tab() == 0 and film() == 13 and same(film_exp(fav=True, k=k13, m=2)))
    press('ADJ左')
    s9.append(tab() == 3 and same(about_exp(0)))
    press('ADJ按')
    s9.append(tab() == 0)
    report(all(s9), f'9. 关于页 ↑↓ 循环、OK 不关、本机信息诊断数字、ADJ 右到收藏页（页码 {k13:02d} / 02）、ADJ 左回关于、ADJ 按 = 下一个：{s9}：')

    # 10
    s10 = []
    press('右')
    s10.append(film() == order_fav[k13 % 2] and same(film_exp(fav=True, k=k13 % 2 + 1, m=2)))
    press('右')
    s10.append(film() == 13 and same(film_exp(fav=True, k=k13, m=2)))
    press('OK')                                          # 收藏页装卷 13
    s10.append(films()[0] == (13, 0, 0) and same(film_exp(fav=True, k=k13, m=2)) and is_open())
    press('OK')
    s10.append(films()[0] == (0, 0, 0) and is_open())
    press('上')                                          # 去掉 13 的星：留在这页、空心星
    s10.append(starred() == {24} and film() == 13 and same(film_exp(fav=True, k=0, m=1)))
    press('右')
    s10.append(film() == 24 and same(film_exp(fav=True, k=1, m=1)))
    press('上')
    s10.append(starred() == set() and same(film_exp(fav=True, k=0, m=0)))
    press('右')                                          # 一卷都没了 → 收藏空页
    s10.append(e.u32(view() + 0xF0) == 2 and same(fav_empty_exp()))
    acts = [(press(nm), list(stock)) for nm in ('上', 'OK', '左', '右', '下')]
    s10.append(all(a == (1, []) for a in acts) and e.u32(view() + 0xF0) == 2 and is_open() and starred() == set())
    press('ADJ按')
    s10.append(tab() == 1 and film() == 24 and same(film_exp()))
    press('上')                                          # 加回 24、13 的星，后面用
    while film() != 13:
        press('右')
    press('上')
    s10.append(starred() == {13, 24})
    report(all(s10) and live() == 1, f'10. 收藏页 ←→ / 页码 / OK 装卸 / 去星 / 收藏空页 / 只认 ADJ、DISP：{s10}：')

    # 11
    r = press('DISP')
    eat = rbyte(0x2F)
    rel = [(press(a), list(stock)) for a in (0x38, 0x38, 0x37)]
    nxt = (press('左'), list(stock))
    press('OK'); press('DISP')
    other = (press('右'), list(stock), rbyte(0x2F))
    report(r == 1 and eat == 0xE7 and all(x == (1, []) for x in rel) and nxt == (1, [0x20]) and other == (1, [0x23], 0) and live() == 0
           and not is_open(),
           f'11. DISP 关闭（标志 {eat:#x}），吞掉 0x38/0x38/0x37 {rel}，之后 ← 照常 {nxt}；标志下按 → 清标志并照常 {other}；在用 {live()} 页：')

    # 12 另一个子视图加在我们后面，再打开时挪回最后
    other_v = e.alloc(0x100)
    e.call(GROUPVIEW_CTOR, other_v, 0, 0, 16, stack_args=(16,))
    vt = e.u32(root)
    e.call(e.u32(vt + 0x30), root, other_v)
    order_before = kids()
    press('OK')
    order_after = kids()
    s12 = order_before[-1] == other_v and order_after[-1] == view() and sorted(order_before) == sorted(order_after) and same(film_exp())
    report(s12, f'12. 打开时挪到最上层：之前 {[hex(x) for x in order_before]} → 之后 {[hex(x) for x in order_after]}：')

    # 13 原厂 SetVisible 从外面藏起来
    stk = e.alloc(16)
    e.w32(stk, 0x5320ABCD)
    e.uc.reg_write(A.UC_ARM_REG_R11, stk + 4)
    e.call(SET_VISIBLE, view(), 0)
    d13 = (vf(D_HIDES), vf(D_LR1), vf(D_LR2), is_open())
    press('OK')                                          # 重新打开（菜单是被别人关的，没有吞键标志）
    press('DISP')                                        # 自己关：不记
    press(0x37)
    press('OK')
    d13b = vf(D_HIDES)
    report(d13 == (1, 0x7FFF0000, 0x5320ABCD, False) and d13b == 1 and is_open(),
           f'13. 外面 SetVisible(0)：次数 {d13[0]}、调用者 {d13[1]:#x}、上一层 {d13[2]:#x}、关了 {not d13[3]}；自己关之后次数仍 {d13b}：')

    # 14 快门等消息
    rc = lambda msg: e.call(syms['route_check'], msg)
    s14 = []
    for msg, closes in ((0x01000101, False), (0x02000105, False), (0x02000101, True)):
        rc(msg)
        s14.append((hex(msg), is_open() != closes))
    s14.append(('记下', vf(D_MSG) == 0x02000101 and rbyte(0x2F) == 0 and live() == 0 and blank()))
    for msg in (0x02000102, 0x02000104, 0x0200011B):
        press('OK')
        rc(msg)
        s14.append((hex(msg), not is_open() and vf(D_MSG) == msg))
    rc(0x02000101)                                       # 关着：不管
    s14.append(('关着', not is_open()))
    regs = {}

    def cont(em):
        regs.update({k: em.r(k) for k in (0, 1, 2, 3)}, ip=em.uc.reg_read(A.UC_ARM_REG_IP))
        return None
    e.stub(ROUTE_CONT, cont)
    e.uc.reg_write(A.UC_ARM_REG_IP, 0x1234)
    e.call(ROUTE, 0x11111111, 0x02000101, 0x22222222)
    s14.append(('寄存器', regs == {0: 0x11111111, 1: 0x02000101, 2: 0x22222222, 3: 0x13B, 'ip': 0x1234}))
    report(all(ok for _, ok in s14), f'14. 快门 / MENU / PLAY 关菜单，别的消息不管，路由挂点寄存器 {s14}：')

    # 15
    press('OK')
    while film() != 24:
        press('右')
    press('OK')
    press('DISP'); press(0x37)
    sel = films()
    e.call(0x5327B394, USERDATA, 12)
    e.call(0x5327B394, USERDATA, 11)
    cleared = films()
    press('OK')
    while film() != 44:
        press('右')
    press('OK')
    press('DISP'); press(0x37)
    fav_b, tex_b, films_b = starred(), tex(), films()
    saved = bytes(e.uc.mem_read(rec(), SAVE_LEN))
    new = e.alloc(REC)
    e.uc.mem_write(new, bytes(e.uc.mem_read(defaults, REC)))
    e.uc.mem_write(new, saved)
    e.stub(0x5324075C, lambda em: 0)
    e.stub(0x532419CC, lambda em: 0)
    e.call(FIXUP, USERDATA, new, 0, limit=2_000_000)
    e.w32(USERDATA + 4, new)
    kept = (starred() == fav_b, tex() == tex_b, films() == films_b == ((44, 0, 0), True), out_tone() == 22 + 44)
    try:
        e.call(syms['reset_hook'], USERDATA, limit=5_000_000)
        how = '原厂真跑'
    except RuntimeError as ex:
        how = f'原厂恢复函数跑不通（{str(ex)[:40]}），换桩'
        e.stub(0x5326CC40, lambda em: 0)
        e.call(syms['reset_hook'], USERDATA)
    reset = (films()[1] is False, out_tone() == 11, starred() == fav_b, tex() == tex_b)
    report(sel == ((24, 0, 0), True) and cleared[0] == (0, 0, 0) and all(kept) and all(reset),
           f'15. 原厂改色调清胶片号 {cleared}；关机重开（收藏, 质感, 第 44 卷, 出图）都在 {kept}；恢复设置（{how}）'
           f'（胶片作废, 出图标准, 收藏在, 质感在）{reset}：')

    # 16
    wbyte(0x69, rbyte(0x69) ^ 0xFF)
    press('OK')
    while tab() != 2:
        press('ADJ右')
    while vf(V_ITEM) != 1:
        press('下')
    s16a = same(page('S02A'))
    press('右')
    t16 = tex()
    press('DISP')
    report(s16a and t16 == ((0, 1, 0, 0), True), f'16. 质感校验不对：显示第 0 档 {s16a}；换档先清零再写 {t16}：')

    report(not e.asserts and live() == 0,
           f'17. 代码区只读全程没被写；追加 {len(blob)} 字节（{base:#x}..{end:#x}），出图调色在 {finfo["base"]:#x}；断言={e.asserts}，在用 {live()} 页：')
    return syms, finfo


# =====================================================================================================================
class TexRig:
    """质感出图：一台只跑 JPEG 编码前挂点的仿真机。"""

    def __init__(self):
        self.e = e = Emu(verbose=False, fast=True, cpu=A.UC_CPU_ARM_CORTEX_A7)
        self.base, self.blob, _, self.syms, _ = load_v8(e)
        self.tabs = TM.load_tables()
        self.flushes, self.news, self.dels = [], [], []
        self.fail_new = False
        self.time = (2026, 11, 27, 21, 7, 42, 315)
        self.ms = [100000, 100000 + 437]
        self.rec = e.alloc(REC)
        self.ud = e.alloc(0x40)
        e.w32(self.ud + 4, self.rec)
        self.has_rec = True
        e.stub(USERDATA_GET, lambda em: self.ud if self.has_rec else 0)
        dt = e.alloc(16)
        e.w32(dt + 4, 0xC10C)
        e.stub(DT_INST, lambda em: dt)

        def local_time(em):
            assert em.r(0) == 0xC10C
            y, mo, d, h, mi, s, ms = self.time
            em.uc.mem_write(em.r(1), struct.pack('<HBBBBBBH', y, mo, d, h, mi, s, 0, ms))
            return 0
        e.stub(LOCAL_TIME, local_time)
        self.ms_i = 0

        def now_ms(em):
            em.uc.mem_write(em.r(0), struct.pack('<Q', self.ms[min(self.ms_i, 1)]))
            self.ms_i += 1
            return None
        e.stub(NOW_MS, now_ms)
        inst = e.alloc(16)
        e.stub(DRAM_INST, lambda em: inst)

        def flush(em):
            assert em.r(0) == inst
            self.flushes.append((em.r(1), em.r(2)))
            return None
        e.stub(CACHE_FLUSH, flush)

        def new(em):
            if self.fail_new:
                self.news.append((em.r(0), 0))
                return 0
            a = em.alloc(em.r(0))
            self.news.append((em.r(0), a))
            return a
        e.stub(OP_NEW, new)
        e.stub(OP_DELETE, lambda em: self.dels.append(em.r(0)) or 0)
        # 根视图里挂一个我们的视图（诊断写在这里）
        self.view = e.alloc(0x160)
        e.w32(self.view, self.syms['awww_vtable'])
        root = e.alloc(0x40)
        kids = e.alloc(8)
        e.w32(kids, self.view)
        e.w32(root + 0xC, kids)
        e.w32(root + 0x10, kids + 4)
        lvc = e.alloc(0x200)
        e.w32(lvc + 0x15C, root)
        e.w32(LVC_SLOT, lvc)
        # 配置、拍摄属性、请求、输出结构
        self.cfg = e.alloc(0x60)
        self.prop = e.alloc(0xB50)
        self.req = e.alloc(0x20)
        self.out = e.alloc(0x20)
        e.uc.mem_write(self.req + 0xC, b'\1\5')
        e.uc.mem_write(self.out + 0x10, b'\1')
        e.w32(self.cfg + 0x34, self.prop)
        e.w32(self.cfg + 0x38, self.req)
        e.w32(self.cfg + 0x4C, self.out)
        self.set_levels((0, 0, 0, 0))
        self.mark = e.heap                               # 之后的图每轮从这里重新分配（仿真堆只有 128MB）

    def clear(self):
        self.e.heap = self.mark

    def set_levels(self, lv, movie=0, valid=True):
        e = self.e
        b = bytearray(e.uc.mem_read(self.rec, 0x70))
        s = 0x51
        for o, v in zip(TEX_OFFS, lv):
            b[o] = v
            s ^= v
        b[0x63] = 0x3E
        b[0x69] = s if valid else s ^ 1
        b[0x44] = movie
        e.uc.mem_write(self.rec, bytes(b))

    def image(self, w, h, fmt, stride=None, seed=0, kind='photo'):
        """在仿真堆里放一张图：描述符 + Y + CbCr；行尾空白和两头填花样，用来查有没有写出界。"""
        e = self.e
        s = stride or w
        ch = h if fmt == 1 else h // 2
        rng = np.random.default_rng(seed)
        yy, xx = np.mgrid[0:h, 0:w]
        Y = (40 + 150 * (xx / w) * (0.5 + 0.5 * np.sin(yy / max(h, 1) * 6.3)) + rng.normal(0, 6, (h, w)))
        for _ in range(12):                              # 亮点，给 HDF
            cx, cy, r = rng.integers(0, w), rng.integers(0, h), rng.integers(4, max(6, w // 25))
            Y += 120 * np.exp(-((xx - cx) ** 2 + (yy - cy) ** 2) / (2.0 * r * r))
        Y = np.clip(Y, 0, 255).astype(np.uint8)
        C = np.clip(128 + rng.normal(0, 18, (ch, w)), 0, 255).astype(np.uint8)
        pad = 64
        ya = e.alloc(s * h + 2 * pad, 16) + pad
        ca = e.alloc(s * ch + 2 * pad, 16) + pad
        fill = bytes(rng.integers(0, 256, 4096, dtype=np.uint8))
        e.uc.mem_write(ya - pad, (fill * (1 + (s * h + 2 * pad) // 4096))[:s * h + 2 * pad])
        e.uc.mem_write(ca - pad, (fill * (1 + (s * ch + 2 * pad) // 4096))[:s * ch + 2 * pad])
        for r in range(h):
            e.uc.mem_write(ya + r * s, Y[r].tobytes())
        for r in range(ch):
            e.uc.mem_write(ca + r * s, C[r].tobytes())
        d = e.alloc(0x20)
        e.uc.mem_write(d, bytes([fmt]))
        e.w32(d + 4, ya)
        e.w32(d + 8, ca)
        e.uc.mem_write(d + 0x10, struct.pack('<3H', w, h, s))
        return dict(d=d, y=ya, c=ca, w=w, h=h, s=s, fmt=fmt, ch=ch, pad=pad,
                    Y=Y, C=C, rawY=self.raw(ya - pad, s * h + 2 * pad), rawC=self.raw(ca - pad, s * ch + 2 * pad))

    def raw(self, a, n):
        return bytes(self.e.uc.mem_read(a, n))

    def planes(self, im):
        """→ (Y, C, 行尾和两头是否原样)"""
        s, h, ch, w, pad = im['s'], im['h'], im['ch'], im['w'], im['pad']
        ry = np.frombuffer(self.raw(im['y'] - pad, s * h + 2 * pad), np.uint8)
        rc = np.frombuffer(self.raw(im['c'] - pad, s * ch + 2 * pad), np.uint8)
        oy = np.frombuffer(im['rawY'], np.uint8)
        oc = np.frombuffer(im['rawC'], np.uint8)
        Y = ry[pad:pad + s * h].reshape(h, s)
        C = rc[pad:pad + s * ch].reshape(ch, s)
        keep = (np.array_equal(ry[:pad], oy[:pad]) and np.array_equal(ry[pad + s * h:], oy[pad + s * h:])
                and np.array_equal(rc[:pad], oc[:pad]) and np.array_equal(rc[pad + s * ch:], oc[pad + s * ch:])
                and np.array_equal(Y[:, w:], oy[pad:pad + s * h].reshape(h, s)[:, w:])
                and np.array_equal(C[:, w:], oc[pad:pad + s * ch].reshape(ch, s)[:, w:]))
        return Y[:, :w].copy(), C[:, :w].copy(), keep

    def unchanged(self, im):
        return self.raw(im['y'] - im['pad'], len(im['rawY'])) == im['rawY'] and self.raw(im['c'] - im['pad'], len(im['rawC'])) == im['rawC']

    def model(self, im, lv, main_w, work_ok=True):
        Y, C = im['Y'].copy(), im['C'].copy()
        a = 256 if im['w'] == main_w else TM.a256_of(im['w'], main_w)
        TM.process(Y, C, im['fmt'], lv, self.time, a, TM.seed_of(self.time), self.tabs, work_ok=work_ok)
        return Y, C

    def run(self, imgs, limit=3_000_000_000):
        """imgs = [主图, +0x40, +0x44, +0x48]（None = 0）；走挂点 jpeg_hook（r4 = 配置）。→ (寄存器前后, 标志前后)"""
        e = self.e
        for k, im in enumerate(imgs):
            e.w32(self.cfg + 0x3C + 4 * k, im['d'] if im else 0)
        self.flushes.clear()
        self.news.clear()
        self.dels.clear()
        self.ms_i = 0
        vals = {k: 0x10101010 * (k + 1) & 0xFFFFFFFF for k in range(13)}
        vals[4] = self.cfg
        for k, v in vals.items():
            if k > 3:
                e.uc.reg_write(getattr(A, f'UC_ARM_REG_R{k}'), v)
        cpsr = e.uc.reg_read(A.UC_ARM_REG_CPSR)
        e.uc.reg_write(A.UC_ARM_REG_CPSR, (cpsr & 0x0FFFFFFF) | 0xA0000000)
        flags_in = e.uc.reg_read(A.UC_ARM_REG_CPSR) >> 28
        e.call(self.syms['jpeg_hook'], vals[0], vals[1], vals[2], vals[3], limit=limit)
        got = {k: e.r(k) for k in range(13)}
        flags_out = e.uc.reg_read(A.UC_ARM_REG_CPSR) >> 28
        want = dict(vals)
        want[1] = (vals[1] + 0xF8) & 0xFFFFFFFF
        return got == want, (flags_in, flags_out)

    def vf(self, o):
        return self.e.u32(self.view + o)


def tex_checks(report, full=True):
    rig = TexRig()
    e = rig.e
    tabs = rig.tabs
    main = rig.image(960, 640, 1, stride=976, seed=1)
    sub = rig.image(480, 320, 1, seed=2)
    thumb = rig.image(320, 240, 1, seed=3)              # 4:3，和主图比例不同：不动
    imgs = [main, sub, thumb, None]

    # 18 + 19：全关
    regs_ok, flags = rig.run(imgs)
    untouched = all(rig.unchanged(i) for i in (main, sub, thumb))
    report(regs_ok and flags == (0xA, 0xA), f'18. 挂点寄存器原样（r1 + 0xF8）{regs_ok}，标志 {flags}：')
    s19 = [untouched and not rig.flushes and not rig.news and rig.vf(J_CNT) == 0]
    rig.set_levels((3, 3, 2, 3), movie=1)
    rig.run(imgs)
    s19.append(all(rig.unchanged(i) for i in (main, sub, thumb)) and not rig.flushes and not rig.news and rig.vf(J_CNT) == 0)
    rig.set_levels((3, 3, 2, 3))
    rig.has_rec = False
    rig.run(imgs)
    rig.has_rec = True
    s19.append(all(rig.unchanged(i) for i in (main, sub, thumb)) and not rig.flushes and not rig.news and rig.vf(J_CNT) == 0)
    rig.set_levels((3, 3, 2, 3), valid=False)          # 校验不对 = 全关
    rig.run(imgs)
    s19.append(all(rig.unchanged(i) for i in (main, sub, thumb)) and not rig.flushes and rig.vf(J_CNT) == 0)
    report(all(s19), f'19. 四项全关 / 录像 / 没有主记录 / 质感校验不对：一个字节都不动、不刷、不申请、不计数 {s19}：')

    # 20：各档组合
    combos = [(1, 0, 0, 0), (2, 0, 0, 0), (3, 0, 0, 0), (0, 1, 0, 0), (0, 2, 0, 0), (0, 3, 0, 0), (0, 0, 1, 0), (0, 0, 2, 0)]
    combos += [(0, 0, 0, a) for a in range(1, 8)]
    combos += [(3, 3, 2, 3), (2, 1, 1, 5), (1, 2, 2, 7), (3, 3, 2, 0), (2, 2, 1, 6)]
    bad, cnt = [], 0
    t0 = time.time()
    for ci, lv in enumerate(combos):
        rig.clear()
        rig.set_levels(lv)
        rig.time = (2026, 1 + ci % 12, 1 + ci, ci % 24, (7 * ci) % 60, (13 * ci) % 60, (97 * ci) % 1000)
        main = rig.image(960, 640, 1, stride=976, seed=10 + ci)
        sub = rig.image(480, 320, 1, seed=100 + ci)
        thumb = rig.image(320, 240, 1, seed=200 + ci)
        regs_ok, flags = rig.run([main, sub, thumb, None])
        cnt += 1
        why = []
        for im in (main, sub):
            Y, C, keep = rig.planes(im)
            mY, mC = rig.model(im, lv, 960)
            if not (np.array_equal(Y, mY) and np.array_equal(C, mC)):
                why.append(f'{im["w"]} 和模型不同 Y {int((Y != mY).sum())} C {int((C != mC).sum())}')
            if not keep:
                why.append(f'{im["w"]} 写出界')
            if np.array_equal(mY, im['Y']) and np.array_equal(mC, im['C']):
                why.append(f'{im["w"]} 模型没变化')
        if not rig.unchanged(thumb):
            why.append('比例不同的小图被动了')
        fl = [(main['y'], main['s'] * 639 + 960), (main['c'], main['s'] * 639 + 960)] * 2
        fl += [(sub['y'], 480 * 319 + 480), (sub['c'], 480 * 319 + 480)] * 2
        if rig.flushes != fl:
            why.append(f'刷缓存 {rig.flushes}')
        wn = [(WORK_LEN, rig.news[0][1])] if lv[1] else []
        if rig.news != wn or rig.dels != [a for _, a in wn]:
            why.append(f'工作区 {rig.news} {rig.dels}')
        res = 0xA0 | (1 if lv[1] else 0) | (2 << 8)
        d = [rig.e.u32(main['d'] + 4 * k) for k in range(6)]
        jb = [rig.vf(J_B + 4 * k) for k in range(7)]
        if rig.vf(J_CNT) != cnt or rig.vf(J_FLAG) != (res | 437 << 16) or jb != d + [res]:
            why.append(f'诊断 {rig.vf(J_CNT)} {rig.vf(J_FLAG):#x} {[hex(x) for x in jb]}')
        if cnt == 1 and [rig.vf(J_A + 4 * k) for k in range(7)] != d + [res]:
            why.append('诊断 J_A')
        if not regs_ok or flags != (0xA, 0xA):
            why.append('寄存器 / 标志')
        if why:
            bad.append((lv, why))
    ja = [rig.vf(J_A + 4 * k) for k in range(7)]
    # 4:2:0 主图 + 4:2:0 预览图
    for ci, lv in enumerate([(3, 3, 2, 3), (2, 1, 1, 0), (0, 0, 2, 4)]):
        rig.clear()
        rig.set_levels(lv)
        main = rig.image(1024, 576, 2, stride=1024, seed=300 + ci)
        sub = rig.image(512, 288, 2, stride=528, seed=310 + ci)
        rig.run([main, None, sub, None])
        why = []
        for im in (main, sub):
            Y, C, keep = rig.planes(im)
            mY, mC = rig.model(im, lv, 1024)
            if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep):
                why.append(f'4:2:0 {im["w"]} 不同或出界')
        if rig.flushes != [(main['y'], 1024 * 575 + 1024), (main['c'], 1024 * 287 + 1024)] * 2 + \
                [(sub['y'], 528 * 287 + 512), (sub['c'], 528 * 143 + 512)] * 2:
            why.append(f'4:2:0 刷缓存 {rig.flushes}')
        if why:
            bad.append((lv, why))
    report(not bad, f'20. {len(combos)} 种档位组合（960x640 4:2:2 行宽 976 + 480x320 预览）+ 3 种 4:2:0：主图和预览图 = 模型、'
                    f'比例不同的不动、行尾不动、刷缓存 / 工作区 / 诊断都对（{time.time() - t0:.1f} 秒）{bad or ""}：')

    # 21：安全检查
    lv = (3, 3, 2, 3)
    rig.set_levels(lv)
    s21 = []

    def fresh():
        rig.clear()
        return rig.image(960, 640, 1, seed=7), rig.image(480, 320, 1, seed=8)

    def expect_skip(tag, code, setup, undo, imgs_fn=None):
        m, s = fresh()
        imgs = imgs_fn(m, s) if imgs_fn else [m, s, None, None]
        setup(m, s)
        rig.run(imgs)
        ok = rig.unchanged(m) and rig.unchanged(s) and not rig.flushes and (rig.vf(J_FLAG) & 0xFFFF) == code
        ok &= rig.news == [(WORK_LEN, rig.news[0][1])] and rig.dels == [rig.news[0][1]]   # HDF 开着：申请了也要还
        undo(m, s)
        s21.append((tag, ok))
    p = rig.prop
    for off in (0xAD9, 0xAE4, 0xAEE, 0xB40):
        expect_skip(f'编辑 {off:#x}', 0xE3, lambda m, s, o=off: e.uc.mem_write(p + o, b'\1'),
                    lambda m, s, o=off: e.uc.mem_write(p + o, b'\0'))
    expect_skip('请求 +0xC = 0', 0xE5, lambda m, s: e.uc.mem_write(rig.req + 0xC, b'\0'), lambda m, s: e.uc.mem_write(rig.req + 0xC, b'\1'))
    expect_skip('输出 +0x10 = 2', 0xE5, lambda m, s: e.uc.mem_write(rig.out + 0x10, b'\2'), lambda m, s: e.uc.mem_write(rig.out + 0x10, b'\1'))
    expect_skip('请求在只读区', 0xE5, lambda m, s: e.w32(rig.cfg + 0x38, 0x54000000), lambda m, s: e.w32(rig.cfg + 0x38, rig.req))
    expect_skip('属性在只读区', 0xE2, lambda m, s: e.w32(rig.cfg + 0x34, 0x54000000), lambda m, s: e.w32(rig.cfg + 0x34, p))
    expect_skip('格式 3', 0xE4, lambda m, s: e.uc.mem_write(m['d'], b'\3'), lambda m, s: None)
    expect_skip('宽 600', 0xE4, lambda m, s: e.uc.mem_write(m['d'] + 0x10, struct.pack('<H', 600)), lambda m, s: None)
    expect_skip('行宽不对齐', 0xE4, lambda m, s: e.uc.mem_write(m['d'] + 0x14, struct.pack('<H', 968)), lambda m, s: None)
    expect_skip('Y 不对齐', 0xE4, lambda m, s: e.w32(m['d'] + 4, m['y'] + 8), lambda m, s: None)
    expect_skip('Y 在只读区', 0xE4, lambda m, s: e.w32(m['d'] + 4, 0x54000000), lambda m, s: None)
    expect_skip('C 和 Y 重叠', 0xE4, lambda m, s: e.w32(m['d'] + 8, m['y'] + 960 * 320), lambda m, s: None)
    expect_skip('主图描述符 0', 0xE4, lambda m, s: None, lambda m, s: None, lambda m, s: [None, s, None, None])
    # 预览图和主图重叠：只跳过预览图
    m, s = fresh()
    e.w32(s['d'] + 4, m['y'] + 960 * 100)
    rig.run([m, s, None, None])
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, lv, 960)
    s21.append(('预览图和主图重叠', np.array_equal(Y, mY) and np.array_equal(C, mC) and keep and rig.unchanged(s)
                and (rig.vf(J_FLAG) & 0xFFFF) == 0x1A1))
    # 工作区申请失败：HDF 跳过，别的照做，结果 A0
    m, s = fresh()
    rig.fail_new = True
    rig.run([m, s, None, None])
    rig.fail_new = False
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, lv, 960, work_ok=False)
    s21.append(('工作区申请失败', np.array_equal(Y, mY) and np.array_equal(C, mC) and keep and rig.dels == []
                and (rig.vf(J_FLAG) & 0xFFFF) == 0x2A0))
    report(all(ok for _, ok in s21), f'21. 安全检查（整张不动、结果码对）{s21}：')

    # 22：全尺寸
    if full:
        rig.clear()
        rig.set_levels((3, 3, 2, 0))
        rig.time = (2026, 11, 27, 9, 41, 5, 0)
        m = rig.image(6000, 4000, 1, seed=42)
        s = rig.image(1920, 1280, 1, seed=43)
        t0 = time.time()
        rig.run([m, s, None, None], limit=0)
        dt = time.time() - t0
        ok = True
        for im in (m, s):
            Y, C, keep = rig.planes(im)
            mY, mC = rig.model(im, (3, 3, 2, 0), 6000)
            ok &= np.array_equal(Y, mY) and np.array_equal(C, mC) and keep
        report(ok and (rig.vf(J_FLAG) & 0xFFFF) == 0x2A1,
               f'22. 全尺寸 6000x4000 + 1920x1280（颗粒强、HDF 强、日期时间）：和模型逐字节相同（仿真 {dt:.1f} 秒）：')
    return ja


def tone_checks(report, finfo):
    p8, _ = build_patch(base=finfo['base'], icons=True, movie=True, all_films=FITTED8, icon_dir=ICON_DIR)
    pfull, _ = build_patch(movie=True, all_films=FITTED8, icon_dir=ICON_DIR)
    for live in (False, True):
        tag = '取景' if live else '拍照'
        bad = [t for t in range(25) if T.Tuning(live=live, rom_patch=p8).make(t) != T.Tuning(live=live).make(t)]
        report(not bad, f'{tag} 23. V8 补丁、没有主记录：原厂色调 0–24 逐字节相同{bad or ""}：')
        std = T.Tuning(live=live).make(11)
        bad = []
        for n in (3, 5, 13, 24, 35, 36, 44, 52):
            got = T.Tuning(live=live, rom_patch=p8).make(11, extra=user_record((n, 0, 0)))
            want = T.Tuning(live=live, rom_patch=pfull).make(11, extra=user_record((n, 0, 0)))
            if got != want or got == std:
                bad.append(n)
        report(not bad, f'{tag} 24. 第 3/5/13/24/35/36/44/52 卷 = 完整版同条件输出，且和标准不同{bad or ""}：')
        bad = []
        for n in (5, 40):
            mv = T.Tuning(live=live, rom_patch=p8).make(11, extra=user_record((n, 0, 0), movie=1))
            st = T.Tuning(live=live, rom_patch=p8).make(11, extra=user_record((n, 0, 0)))
            if mv != st or mv == std:
                bad.append(n)
        report(not bad, f'{tag} 25. 录像也用胶片色（第 5 / 40 卷，录像 = 拍照同条件，且和标准不同）{bad or ""}：')


def main():
    ok = [True]

    def report(cond, msg):
        print(msg, '通过' if cond else '失败', flush=True)
        ok[0] &= bool(cond)
    syms, finfo = ui_checks(report)
    if '--ui' not in sys.argv:
        tex_checks(report, full='--quick' not in sys.argv)
        tone_checks(report, finfo)
    print('全部通过' if ok[0] else '有失败')
    return ok[0]


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
