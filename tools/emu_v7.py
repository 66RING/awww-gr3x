"""仿真测试：V7 完整菜单（src/v7_film.s + 35 卷出图 + 图标改动），按真机布置：
整个追加区装在 RTOS 末尾，RTOS 映像设成只读 + 可执行（往代码区写会直接报错），原厂代码按 tools/build_v7.py 的改动打好。
真实代码：V7 界面、原厂写色调函数 0x5327B394/B4/D4（带钩子）、原厂读档字段修正、原厂恢复设置、原厂视图（GroupView / Canvas / 重画）；
桩：SD 卡底层（tools/emu_sdcard.py 的 FakeCard，卡上放 work/awww_card/AWWW 的 60 页）、"全部生效"、原厂取景按键处理。
画布逐像素和"卡上页面 + 应有的叠加图"比。

检查：
  1. 关闭状态：OK 以外的键（含 Fn、方向、ADJ、DISP、MENU）原样交给原厂；
  2. 主记录里有 V5D 的诊断记录（+0x76 = 0xD4）：第一次按键就整组清零，其余字节不动；
  3. 没插卡：OK 打开固件提示页，不崩；←→↑↓ADJ 不动；OK 关闭；松开 0x35 吞掉；
  4. 插卡、主记录选着第 5 卷（V5D 留下的）：OK 打开胶片页，落在第 5 卷，画布 = 页面 + 胶片标签 + 底栏 + 空心星；
  5. → / ← 走完 35 卷（循环）；同时最多 2 页在内存；
  6. OK 选用第 n 卷：胶片号、校验、"全部生效" (12,n) → (11,n)，出图色调 22+n；关闭并吞掉 0x33 / 0x34 / 0x35，之后的键照常；
  7. 再打开落在选中的那卷；OK = 取消：胶片号 0、出图标准；理光正片 / 负片 / 高反差：原厂色调 17 / 22 / 16，再打开落在对应位置；
  8. ↑ 加星；ADJ 右 → 质感页（S01A + 质感标签）；↓ 换项目、→ / ← 换档（循环），写进主记录 +0x55.. 并有校验；
  9. ADJ 右 → 关于页（A01A + 关于标签），↑ ↓ 换条目（循环）；ADJ 右 → 收藏页（循环回第一个标签），页码 01 / 01；ADJ 左 → 关于页；
 10. DISP 关闭：吞掉 0x38 / 0x37，别的键清标志照常；关闭后 0 页在内存；
 11. 原厂菜单改色调清胶片号；关机重开（原厂字段修正真跑）胶片、收藏、质感都还在；恢复设置只作废胶片号；
 12. 质感设置被破坏（校验不对）：显示第 0 档，换档时先清零再写；
 13. 代码区只读、全程没被写；没有断言。
出图侧（tools/emu_tuning.py，拍照和取景各一遍）：
 14. V7 补丁、没有主记录：原厂色调 0–24 逐字节相同；
 15. 标准 + 第 3 / 5 / 13 / 24 / 35 卷：和完整版（film_tables.build_patch 默认装载地址）同条件输出逐字节相同，且和标准不同。
"""
import shutil
import struct
import sys
from pathlib import Path

import numpy as np
from unicorn import UC_PROT_READ, UC_PROT_EXEC

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_v7 import blob_and_patches
from emu import Emu, LAB, BASE as RTOS_BASE, align
from emu_sdcard import CARD, FakeCard
from emu_entry import CANVAS_CTOR, LIVE_HANDLER, LVC_SLOT, RES_GET, SET_SURFACE, REDRAW, W, H
from make_pages import decode as decode_page
from make_hint import decode as decode_hint
from make_overlays import expected, empty_expected, decode as ov_decode
from film_order import ORDER, FILMS
import emu_tuning as T
from emu_film_tone import user_record
from film_tables import build_patch

ACT = {'Fn': 0x16, 'DISP': 0x36, 'OK': 0x32, '左': 0x20, '右': 0x23, '上': 0x1A, '下': 0x1D,
       'ADJ右': 0x10, 'ADJ按': 0x0E, 'ADJ左': 0x0B, 'MENU': 0x0A}
USERDATA, GUARD, APPLY_ALL, FIXUP, REC, SAVE_LEN = 0x55063F30, 0x55063ED0, 0x532750F8, 0x53246DF8, 0xB28, 0xB26
DIAG = [0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x37, 0x3D, 0x3E, 0x3F, 0x55, 0x56, 0x57, 0x61, 0x62, 0x63, 0x69, 0x6A, 0x6B, 0x75, 0x76, 0x77]
TEX_OFFS, TEX_LEVELS = (0x55, 0x56, 0x57, 0x61, 0x62), (4, 4, 3, 3, 8)
FAV_BYTES = (0x1D, 0x1E, 0x1F, 0x35, 0x36)
CARD_SRC = LAB / 'work/awww_card/AWWW'


def ui_checks(report):
    folder = CARD / 'AWWW'
    if folder.exists():
        shutil.rmtree(folder)
    base, blob, pt, syms, finfo = blob_and_patches()
    fsyms = finfo['syms']
    e = Emu(verbose=False)
    end = base + len(blob)
    mapped_end = RTOS_BASE + align(len(e.rtos))
    if end > mapped_end:
        e.map(mapped_end, align(end) - mapped_end)
    e.uc.mem_write(base, blob)
    for a, b in pt.items():
        e.uc.mem_write(a, b)
    e.uc.mem_protect(RTOS_BASE, align(end) - RTOS_BASE, UC_PROT_READ | UC_PROT_EXEC)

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

    rng = np.random.default_rng(7)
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
    # V5D 刷完后主记录的样子：第 5 卷选在 No0、诊断记录满着、其余空位是随机残留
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
    ovblob = (LAB / 'src/awww_overlay.bin').read_bytes()

    def with_tab(px, ov):
        out = np.array(px, copy=True)
        x, y, rgb = ov_decode(ovblob, ov)
        out[y:y + rgb.shape[0], x:x + rgb.shape[1], :3] = rgb
        out[y:y + rgb.shape[0], x:x + rgb.shape[1], 3] = 255
        return out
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
        return not screen().any()

    def view():
        kids0, kids1 = e.u32(root + 0xC), e.u32(root + 0x10)
        for p in range(kids0, kids1, 4):
            v = e.u32(p)
            if v and e.u32(v) == syms['awww_vtable']:
                return v
        return 0
    pos = lambda: e.u32(view() + 0xF8)
    tab = lambda: e.u32(view() + 0xF4)
    film = lambda: ORDER[pos()]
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

    def film_screen(star=False, fav=False, k=None, m=None):
        return np.array_equal(screen(), expected(page(f'R{film():02d}A'), 1 if fav else 0, star, k, m))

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

    # 3 没插卡（卡上没有 AWWW 文件夹）
    r = press('OK')
    s3 = np.array_equal(screen()[..., :3], hint[..., :3])
    moves = []
    for name in ('左', '右', '上', '下', 'ADJ右', 'ADJ左'):
        moves.append((press(name), list(stock), e.u32(view() + 0xF0)))
    press('OK')
    closed = blank()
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

    # 4
    press('OK')
    s4 = film() == 5 and tab() == 1 and film_screen()
    report(s4 and live() == 1, f'4. 插卡 OK 打开：第 {film()} 卷（位置 {pos()}），标签 {tab()}，画布 = 页面 + 叠加：')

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
    report(seen == want and back == [ORDER[i5 - 1], ORDER[i5 - 2], ORDER[i5 - 3]] and peak[0] <= 2 and film_screen(),
           f'5. → 走完 35 卷（循环）{seen == want}，← 往回 {back}，最多同时 {peak[0]} 页：')

    # 6
    n = film()
    press('OK')
    f6, v6 = films()
    ap = list(applied)
    t6 = out_tone()
    closed = blank()
    eaten = [(press(a), list(stock)) for a in (0x33, 0x34, 0x35)]
    nxt = (press('右'), list(stock))
    report(f6 == (n, 0, 0) and v6 and ap == [(12, n), (11, n)] and t6 == 22 + n and closed and rbyte(0xF) == 0
           and all(x == (1, []) for x in eaten) and nxt == (1, [0x23]) and live() == 0,
           f'6. OK 选用第 {n} 卷：胶片号 {f6} 有效={v6}，"全部生效" {ap}，出图色调 {t6}，关闭 {closed}，吞掉 0x33/34/35 {eaten}，之后 → 照常 {nxt}：')

    # 7
    press('OK')
    land = film()
    press('OK')
    f7, v7 = films()
    t7 = out_tone()
    stock_modes = []
    for want_film, want_tone in ((1, 17), (2, 22), (31, 16)):
        press(0x35)
        press('OK')
        while film() != want_film:
            press('右')
        press('OK')
        tone = bytes(e.uc.mem_read(rec() + 0x1C2, 1))[0]
        press(0x35)
        press('OK')
        stock_modes.append((want_film, tone, film()))
        press('DISP')
        press(0x37)
    press('OK')                                    # 现在是高反差：OK 在第 31 卷上 = 取消，回标准
    press('OK')
    t_std = bytes(e.uc.mem_read(rec() + 0x1C2, 1))[0]
    press(0x35)
    report(land == n and f7 == (0, 0, 0) and v7 and t7 == 11 and stock_modes == [(1, 17, 1), (2, 22, 2), (31, 16, 31)] and t_std == 11,
           f'7. 再打开落在第 {land} 卷；OK 取消：胶片号 {f7}，出图 {t7}；原厂模式（卷, 色调, 再打开落在）{stock_modes}；高反差上 OK 取消 → 色调 {t_std}：')

    # 8
    press('OK')
    while film() != 13:
        press('右')
    press('上')
    star8 = starred() == {13} and film_screen(star=True)
    press('ADJ右')
    s8a = tab() == 2 and np.array_equal(screen(), with_tab(page('S01A'), 'TAB_TEX'))
    press('下')
    press('右')
    s8b = np.array_equal(screen(), with_tab(page('S02B'), 'TAB_TEX'))
    t8b = tex()
    press('左'); press('左')
    s8c = np.array_equal(screen(), with_tab(page('S02D'), 'TAB_TEX'))
    t8c = tex()
    for _ in range(3):
        press('下')                                # → 画幅（第 5 项）
    for _ in range(9):
        press('右')                                # 8 档循环一圈多一格 → 第 1 档（B）
    s8d = np.array_equal(screen(), with_tab(page('S05B'), 'TAB_TEX'))
    press('下')                                    # 循环回第 1 项（颗粒，第 0 档）
    s8e = np.array_equal(screen(), with_tab(page('S01A'), 'TAB_TEX'))
    report(star8 and s8a and s8b and t8b == ((0, 1, 0, 0, 0), True) and s8c and t8c == ((0, 3, 0, 0, 0), True) and s8d and s8e
           and tex() == ((0, 3, 0, 0, 1), True),
           f'8. ↑ 加星 {star8}；ADJ → 质感页 {s8a}；↓→ = S02B {s8b} {t8b}；←← 循环 = S02D {s8c} {t8c}；画幅 9 次 → = S05B {s8d}；'
           f'↓ 循环回颗粒 {s8e}；记录 {tex()}：')

    # 9
    press('ADJ右')
    s9 = [tab() == 3 and np.array_equal(screen(), with_tab(page('A01A'), 'TAB_ABOUT'))]
    for name, want_p in (('下', 'A02A'), ('下', 'A03A'), ('下', 'A01A'), ('上', 'A03A')):
        press(name)
        s9.append(np.array_equal(screen(), with_tab(page(want_p), 'TAB_ABOUT')))
    press('ADJ右')
    s9.append(tab() == 0 and film() == 13 and film_screen(star=True, fav=True, k=1, m=1))
    press('ADJ左')
    s9.append(tab() == 3 and np.array_equal(screen(), with_tab(page('A03A'), 'TAB_ABOUT')))
    press('ADJ按')
    s9.append(tab() == 0)
    press('ADJ按')
    s9.append(tab() == 1 and film_screen(star=True))
    report(all(s9), f'9. 关于页 ↑↓ 循环、ADJ 右循环到收藏页（页码 01 / 01）、ADJ 左回关于、ADJ 按 = 下一个：{s9}：')

    # 10
    r = press('DISP')
    eat = rbyte(0x2F)
    rel = [(press(a), list(stock)) for a in (0x38, 0x38, 0x37)]
    nxt = (press('左'), list(stock))
    press('DISP')
    press('OK'); press('DISP')                     # 打开再关，标志在
    other = (press('右'), list(stock), rbyte(0x2F))
    report(r == 1 and eat == 0xE7 and all(x == (1, []) for x in rel) and nxt == (1, [0x20]) and other == (1, [0x23], 0) and live() == 0,
           f'10. DISP 关闭（标志 {eat:#x}），吞掉 0x38/0x38/0x37 {rel}，之后 ← 照常 {nxt}；标志下按 → 清标志并照常 {other}；在用 {live()} 页：')

    # 11
    press('OK')
    while film() != 24:
        press('右')
    press('OK')
    press(0x35)
    sel = films()
    e.call(0x5327B394, USERDATA, 12)
    e.call(0x5327B394, USERDATA, 11)
    cleared = films()
    press('OK')
    while film() != 24:
        press('右')
    press('OK')
    press(0x35)
    fav_b, tex_b, films_b = starred(), tex(), films()
    saved = bytes(e.uc.mem_read(rec(), SAVE_LEN))
    new = e.alloc(REC)
    e.uc.mem_write(new, bytes(e.uc.mem_read(defaults, REC)))
    e.uc.mem_write(new, saved)
    e.stub(0x5324075C, lambda em: 0)
    e.stub(0x532419CC, lambda em: 0)
    e.call(FIXUP, USERDATA, new, 0, limit=2_000_000)
    e.w32(USERDATA + 4, new)
    kept = (starred() == fav_b, tex() == tex_b, films() == films_b, out_tone() == 22 + 24)
    try:
        e.call(syms['reset_hook'], USERDATA, limit=5_000_000)
        how = '原厂真跑'
    except RuntimeError as ex:
        how = f'原厂恢复函数跑不通（{str(ex)[:40]}），换桩'
        e.stub(0x5326CC40, lambda em: 0)
        e.call(syms['reset_hook'], USERDATA)
    reset = (films()[1] is False, out_tone() == 11, starred() == fav_b, tex() == tex_b)
    report(sel == ((24, 0, 0), True) and cleared[0] == (0, 0, 0) and all(kept) and all(reset),
           f'11. 原厂改色调清胶片号 {cleared}；关机重开（收藏, 质感, 胶片, 出图）都在 {kept}；恢复设置（{how}）（胶片作废, 出图标准, 收藏在, 质感在）{reset}：')

    # 12
    e.uc.mem_write(rec() + 0x69, bytes([rbyte(0x69) ^ 0xFF]))
    press('OK')
    while tab() != 2:
        press('ADJ右')
    while e.u32(view() + 0xFC) != 1:
        press('下')
    s12a = np.array_equal(screen(), with_tab(page('S02A'), 'TAB_TEX'))
    press('右')
    t12 = tex()
    press('DISP')
    report(s12a and t12 == ((0, 1, 0, 0, 0), True), f'12. 质感校验不对：显示第 0 档 {s12a}；换档先清零再写 {t12}：')

    report(not e.asserts and live() == 0,
           f'13. 代码区只读全程没被写；追加 {len(blob)} 字节（{base:#x}..{end:#x}），出图部分在 {finfo["base"]:#x}；断言={e.asserts}，在用 {live()} 页：')
    return finfo


def tone_checks(report, finfo):
    p7, _ = build_patch(base=finfo['base'], icons=True)
    pfull, _ = build_patch()
    for live in (False, True):
        tag = '取景' if live else '拍照'
        bad = [t for t in range(25) if T.Tuning(live=live, rom_patch=p7).make(t) != T.Tuning(live=live).make(t)]
        report(not bad, f'{tag} 14. V7 补丁、没有主记录：原厂色调 0–24 逐字节相同{bad or ""}：')
        std = T.Tuning(live=live).make(11)
        bad = []
        for n in (3, 5, 13, 24, 35):
            got = T.Tuning(live=live, rom_patch=p7).make(11, extra=user_record((n, 0, 0)))
            want = T.Tuning(live=live, rom_patch=pfull).make(11, extra=user_record((n, 0, 0)))
            if got != want or got == std:
                bad.append(n)
        report(not bad, f'{tag} 15. 第 3/5/13/24/35 卷 = 完整版同条件输出，且和标准不同{bad or ""}：')


def main():
    ok = [True]

    def report(cond, msg):
        print(msg, '通过' if cond else '失败', flush=True)
        ok[0] &= bool(cond)
    finfo = ui_checks(report)
    tone_checks(report, finfo)
    print('全部通过' if ok[0] else '有失败')
    return ok[0]


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
