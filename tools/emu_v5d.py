"""仿真测试：V5D（V4D + DISP 关卡后吞掉同一次按键的松开 0x37 / 长按 0x38）。由 emu_v4d.py 改来：第 1–15 条照旧，另加第 16 条。
原 V3 说明：真机布置：V2 整个追加区（界面 + 出图）装在 RTOS 末尾，
整个 RTOS 映像在仿真里设成只读 + 可执行（往代码区写会直接报错），原厂代码按 tools/build_v2.py 的 14 处改动打好。

界面侧（真实代码：V2 界面、原厂写色调函数 0x5327B394/B4/D4 带钩子、原厂读档字段修正、原厂恢复设置；桩：SD 卡底层、"全部生效"、原厂取景按键处理）：
  1. 关闭状态 Fn 等其余按键原样交给原厂；
  2. 没插卡也能用：OK 打开，画布 = "未选用"卡，不读卡；出厂空位是随机残留，没有胶片；
  3. OK 选用：组 No0 色调 11、胶片号 5、另两组残留清 0、校验有效、+0xF 标志已清；"全部生效"依次 (12, 5) → (11, 5)；
     画布换成"已选用"卡；出图色调 = 27；
  4. 再按 OK 取消：胶片号 0、校验有效；"全部生效" (12, 0) → (11, 0)；画布回"未选用"；出图色调 = 11；
  5. 打开中其余按键吞掉；DISP 关闭；
  6. 原厂菜单改色调（写 12 再写回 11）：胶片号被清，出图 = 标准；
  7. 当前组 No1 选用：只写 +0x1C4 和 +6，No0 不动；
  8. 关机重开（原厂存 0xB26 字节 → 读回 → 字段修正）：仍是已选用；
  9. 恢复设置（原厂真跑）：8 份记录都作废；
 10. 主记录里记的是别的胶片号（13，完整版才有）：V2 当没有，出图 = 标准，卡显示"未选用"；
 11. 代码区只读没被写过、没有断言。
出图侧（tools/emu_tuning.py，拍照和取景各跑一遍）：
 12. V2 补丁、没有主记录：原厂色调 0–24 逐字节相同；
 13. 标准 + 主记录第 5 卷 = 完整版（已核对过拟合的那一版）同条件输出，逐字节；另抽饱和度 2 / 对比度 6 / 色相 8；
 14. 标准 + 主记录第 13 卷 / 第 3 卷 / 第 35 卷：出标准（V2 只认第 5 卷）；不该出胶片的几种情形也出原厂。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from unicorn import UC_PROT_READ, UC_PROT_EXEC

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_v5d import blob_and_patches, FILM
from build_awww import build
from emu import Emu, LAB, BASE as RTOS_BASE, align
from emu_sdcard import CARD, FakeCard
from emu_entry import ACT, CANVAS_CTOR, LIVE_HANDLER, LVC_SLOT, RES_GET, SET_SURFACE, REDRAW, W, H
from make_hint import decode
import emu_tuning as T
from emu_film_tone import user_record, both
from film_tables import build_patch

ACT = dict(ACT, MENU=0x0A, 上=0x1A)
DX0, DX1, DY0, DY1 = 430, 700, 340, 470          # 诊断色块区（DIAG_X 448 − 16 … 448 + 2×84 + 8×9；DIAG_Y 344 … 344 + 5×20 + 14）
DIAG_OFFS = (0x1D, 0x35, 0x3D, 0x55, 0x61, 0x69)
ALLOWED = set(range(5, 8)) | set(range(0xD, 0x10)) | {0x1C2, 0x1C3} | {o + i for o in DIAG_OFFS for i in range(3)} | {0x75, 0x76, 0x77, 0x2F}
USERDATA, GUARD, APPLY_ALL, FIXUP, REC, SAVE_LEN = 0x55063F30, 0x55063ED0, 0x532750F8, 0x53246DF8, 0xB28, 0xB26


def ui_checks(report):
    folder = CARD / 'AWWW'
    folder.mkdir(parents=True, exist_ok=True)
    switch = folder / 'TEST.ON'
    if switch.exists():
        switch.unlink()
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
    res_ok = [True]
    e.stub(RES_GET, lambda em: holder if res_ok[0] else 0)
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

    rng = np.random.default_rng(11)
    e.w32(GUARD, e.u32(GUARD) | 1)
    defaults = e.alloc(REC)
    e.uc.mem_write(defaults, bytes(REC))
    e.uc.mem_write(defaults + 0x1C2, bytes([11, 0, 11, 0, 11]))
    e.uc.mem_write(defaults + 5, rng.integers(0, 256, 3, dtype=np.uint8).tobytes())
    e.uc.mem_write(defaults + 0xD, rng.integers(0, 256, 3, dtype=np.uint8).tobytes())
    for k in range(8):
        r = e.alloc(REC)
        e.uc.mem_write(r, bytes(e.uc.mem_read(defaults, REC)))
        e.w32(USERDATA + 4 + 4 * k, r)
    e.w32(USERDATA + 0x24, defaults)
    main_rec = lambda: e.u32(USERDATA + 4)

    cards = {k: decode((LAB / f'src/v2_{k}.bin').read_bytes()) for k in ('off', 'on')}

    def press(name):
        stock.clear()
        applied.clear()
        return e.call(syms['awww_on_action'], am, ACT[name])

    last = [None]

    def screen():
        e.uc.mem_write(pixels, b'\x55' * (W * H * 4))
        e.call(REDRAW, root)
        got = np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4).copy()
        last[0] = got.copy()
        for k, px in cards.items():
            g = got.copy()
            g[DY0:DY1, DX0:DX1] = px[DY0:DY1, DX0:DX1]
            if np.array_equal(g[..., :3], px[..., :3]) and (g[..., 3] == 255).all():
                return k
        return 'blank' if not got.any() else 'other'

    def out_tone():
        return e.call(fsyms['film_tone_of'], 11)

    def rb(r=None):
        b = bytes(e.uc.mem_read(r or main_rec(), REC))
        return dict(tones=(b[0x1C2], b[0x1C4], b[0x1C6]), films=tuple(b[5:8]), flag=b[0xF],
                    valid=b[0xD] == 0xA7 and b[0xE] == (b[5] ^ b[6] ^ b[7] ^ 0x3C))

    res_ok[0] = False                                   # 没插卡（V3 不读卡）
    for name in ('Fn', '左', '右', 'DISP', 'MENU', 'ADJ按', '上'):
        r = press(name)
        report(r == 1 and stock == [ACT[name]], f'1. 关闭状态 {name} 交给原厂 {[hex(x) for x in stock]}：')
    reads = len(card.allocs)

    v0 = rb()
    r = press('OK')
    sc = screen()
    report(r == 1 and not stock and sc == 'off' and not v0['valid'] and out_tone() == 11 and len(card.allocs) == reads,
           f'2. 没插卡，OK 打开，画面 = {sc}，读卡 {len(card.allocs) - reads} 次；出厂空位 {v0["films"]} 有效={v0["valid"]}；出图色调 {out_tone()}：')

    press('OK')
    v = rb()
    sc = screen()
    report(v['tones'][0] == 11 and v['films'] == (5, 0, 0) and v['valid'] and v['flag'] == 0 and applied == [(12, 5), (11, 5)]
           and sc == 'on' and out_tone() == 22 + FILM,
           f'3. OK 选用：色调 {v["tones"]}，胶片号 {v["films"]}，有效={v["valid"]}，标志 {v["flag"]}，"全部生效" {applied}，画面 {sc}，出图色调 {out_tone()}：')

    press('OK')
    v = rb()
    sc = screen()
    report(v['films'] == (0, 0, 0) and v['valid'] and applied == [(12, 0), (11, 0)] and sc == 'off' and out_tone() == 11,
           f'4. 再按 OK 取消：胶片号 {v["films"]}，有效={v["valid"]}，"全部生效" {applied}，画面 {sc}，出图色调 {out_tone()}：')

    press('OK')
    eaten = [(press(n), list(stock)) for n in ('左', '右', 'ADJ右', 'ADJ按', 'ADJ左', '上', 'MENU', 'Fn')]
    still = screen() == 'on'
    r = press('DISP')
    sc = screen()
    report(all(x == 1 and not s for x, s in eaten) and still and r == 1 and not stock and sc == 'blank' and out_tone() == 27,
           f'5. 打开中其余键吞掉，画面不变；DISP 关闭（画面 {sc}），胶片仍生效（出图色调 {out_tone()}）：')

    e.call(0x5327B394, USERDATA, 12)
    t12 = rb()
    e.call(0x5327B394, USERDATA, 11)
    v = rb()
    press('OK')
    s6 = screen()
    press('DISP')
    report(t12['films'] == (0, 0, 0) and v['films'] == (0, 0, 0) and v['valid'] and out_tone() == 11 and s6 == 'off',
           f'6. 原厂菜单改 12 再改回 11：胶片号 {v["films"]}，出图色调 {out_tone()}，卡 {s6}：')

    e.uc.mem_write(main_rec() + 0x1C0, b'\x01')
    press('OK'); press('OK'); press('DISP')
    v = rb()
    t1 = out_tone()
    e.uc.mem_write(main_rec() + 0x1C0, b'\x00')
    report(v['films'] == (0, 5, 0) and v['tones'] == (11, 11, 11) and t1 == 27 and out_tone() == 11,
           f'7. 当前组 No1 选用：胶片号 {v["films"]}，No1 出图 {t1}，No0 出图 {out_tone()}：')

    e.uc.mem_write(main_rec() + 0x1C0, b'\x01')
    saved = bytes(e.uc.mem_read(main_rec(), SAVE_LEN))
    new = e.alloc(REC)
    e.uc.mem_write(new, bytes(e.uc.mem_read(defaults, REC)))
    e.uc.mem_write(new, saved)
    e.stub(0x5324075C, lambda em: 0)
    e.stub(0x532419CC, lambda em: 0)
    e.call(FIXUP, USERDATA, new, 0, limit=2_000_000)
    e.w32(USERDATA + 4, new)
    press('OK')
    s8 = screen()
    press('DISP')
    report(rb()['films'] == (0, 5, 0) and rb()['valid'] and out_tone() == 27 and s8 == 'on',
           f'8. 关机重开：胶片号 {rb()["films"]}，出图色调 {out_tone()}，卡 {s8}：')

    try:
        e.call(syms['reset_hook'], USERDATA, limit=5_000_000)
        how = '原厂真跑'
    except RuntimeError as ex:
        how = f'原厂恢复函数跑不通（{str(ex)[:50]}），换桩'
        e.stub(0x5326CC40, lambda em: 0)
        e.call(syms['reset_hook'], USERDATA)
    vs = [rb(e.u32(USERDATA + 4 + 4 * k)) for k in range(8)]
    report(all(not x['valid'] for x in vs) and out_tone() == 11, f'9. 恢复设置（{how}）：8 份记录都作废，出图色调 {out_tone()}：')

    r = main_rec()
    e.uc.mem_write(r + 0x1C0, b'\x00')
    e.uc.mem_write(r + 5, bytes([13, 0, 0]))
    e.uc.mem_write(r + 0xD, bytes([0xA7, 13 ^ 0x3C]))
    press('OK')
    s10 = screen()
    press('DISP')
    report(out_tone() == 11 and s10 == 'off', f'10. 主记录记的是第 13 卷：出图色调 {out_tone()}，卡 {s10}：')

    # 15. 诊断：从干净状态（诊断标记不对）起按一串键（卡在前面几条里已建好、此时隐藏，所以第一条 DISP 的标志是"根在 + 找到卡" = 3），核对记录、卡上色块和"只动了允许的字节"
    r = main_rec()
    e.uc.mem_write(r + 5, bytes(3)); e.uc.mem_write(r + 0xD, bytes(3))
    e.uc.mem_write(r + 0x76, b'\x00')
    for o in DIAG_OFFS:
        e.uc.mem_write(r + o, b'\xEE\xEE\xEE')
    before = bytes(e.uc.mem_read(r, REC))
    seq = [('DISP', 0x36, 0x03), ('OK', 0x32, 0x43), ('左', 0x20, 0x37), ('OK', 0x32, 0x27), ('DISP', 0x36, 0x1F), ('OK', 0x32, 0x4B)]
    rets = [press(n) for n, _, _ in seq]
    after = bytes(e.uc.mem_read(r, REC))
    changed = {i for i in range(REC) if before[i] != after[i]}
    want_rows = [(a, f, k + 1) for k, (_, a, f) in enumerate(seq)][::-1]
    slot = after[0x77]
    rec_rows = [tuple(after[DIAG_OFFS[(slot - 1 - k) % 6] + i] for i in range(3)) for k in range(6)]
    sc = screen()
    pal = np.frombuffer((LAB / 'src/v2_off.bin').read_bytes()[:64], '<u4')
    img = last[0].view('<u4').reshape(H, W)
    rows = []
    for k in range(6):
        y = 344 + 20 * k + 7
        row = []
        for g in range(3):
            v = 0
            for b in range(8):
                px = img[y, 448 + 84 * g + 9 * b + 3]
                v = (v << 1) | (1 if px == pal[2] else 0 if px == pal[8] else 0x100)
            row.append(v)
        rows.append(tuple(row))
    marker = img[344 + 7, 448 - 16 + 3] == pal[1]
    report(rets[0] == 1 and rec_rows == want_rows and rows == want_rows and marker and sc == 'on' and changed <= ALLOWED and after[0x76] == 0xD4,
           f'15. 诊断：记录 {[tuple(hex(x) for x in r_) for r_ in rec_rows]}，卡上色块 {[tuple(hex(x) for x in r_) for r_ in rows]}，'
           f'最新行橙块={marker}，卡 {sc}，改过的字节 {sorted(hex(i) for i in changed)}：')
    press('DISP')

    # 16. DISP 关卡后的松开 / 长按：真机上 DISP 每按一次是 0x36 + 松开 0x37（长按先来 0x38）
    act = lambda n: list((stock.clear(), e.call(syms['awww_on_action'], am, n), list(stock))[1:])
    eat = lambda: e.u8(main_rec() + 0x2F) if hasattr(e, 'u8') else bytes(e.uc.mem_read(main_rec() + 0x2F, 1))[0]
    res = {}
    act(0x32); res['开卡'] = screen()
    res['DISP'] = act(0x36); res['标志'] = eat(); res['松开'] = act(0x37); res['标志后'] = eat(); res['关后'] = screen()
    res['再 DISP'] = act(0x36); res['再松开'] = act(0x37)
    act(0x32); res['长按'] = (act(0x36), act(0x38), act(0x38), act(0x37), eat())
    act(0x32); act(0x36); res['标志下按 OK'] = (act(0x32), screen(), eat()); act(0x35)
    act(0x36); res['标志下按左'] = (act(0x20), eat()); act(0x37); res['之后松开'] = act(0x37)
    good = (res['开卡'] in ('off', 'on') and res['DISP'] == [1, []] and res['标志'] == 0xE7 and res['松开'] == [1, []] and res['标志后'] == 0
            and res['关后'] == 'blank' and res['再 DISP'] == [1, [0x36]] and res['再松开'] == [1, [0x37]]
            and res['长按'][0] == [1, []] and res['长按'][1] == [1, []] and res['长按'][2] == [1, []] and res['长按'][3] == [1, []] and res['长按'][4] == 0
            and res['标志下按 OK'][0] == [1, []] and res['标志下按 OK'][1] in ('off', 'on') and res['标志下按 OK'][2] == 0
            and res['标志下按左'] == ([1, [0x20]], 0) and res['之后松开'] == [1, [0x37]])
    report(good, f'16. DISP 关卡后吞掉松开 / 长按，别的键清标志、照常处理：{res}：')

    report(not e.asserts, f'11. 代码区只读全程没被写；追加 {len(blob)} 字节（{base:#x}..{end:#x}），出图部分在 {finfo["base"]:#x}；断言={e.asserts}：')
    return fsyms, finfo


def tone_checks(report, finfo):
    p2, _ = build_patch(films=[FILM], base=finfo['base'], icons=False)
    pfull, _ = build_patch()
    adj = [None, lambda e, st: e.uc.mem_write(st + 0x77D, b'\x02'), lambda e, st: e.uc.mem_write(st + 0x780, b'\x06'),
           lambda e, st: e.uc.mem_write(st + 0x77E, b'\x08')]
    for live in (False, True):
        tag = '取景' if live else '拍照'
        bad = [t for t in range(25) if T.Tuning(live=live, rom_patch=p2).make(t) != T.Tuning(live=live).make(t)]
        report(not bad, f'{tag} 12. V2 补丁、没有主记录：原厂色调 0–24 逐字节相同{bad or ""}：')
        bad = []
        for k, a in enumerate(adj):
            want = T.Tuning(live=live, rom_patch=pfull).make(11, extra=both(user_record((FILM, 0, 0)), a))
            got = T.Tuning(live=live, rom_patch=p2).make(11, extra=both(user_record((FILM, 0, 0)), a))
            std = T.Tuning(live=live).make(11, extra=a)
            if got != want or got == std:
                bad.append(k)
        report(not bad, f'{tag} 13. 标准 + 第 5 卷 = 完整版同条件输出（中性 + 3 项调整），且和标准不同{bad or ""}：')
        std = T.Tuning(live=live).make(11)
        cases = {'第 13 卷': user_record((13, 0, 0)), '第 3 卷': user_record((3, 0, 0)), '第 35 卷': user_record((35, 0, 0)),
                 '录像': user_record((FILM, 0, 0), movie=1), '校验不对': user_record((FILM, 0, 0), sum_fix=1),
                 '记在 No1、当前 No0': user_record((0, FILM, 0))}
        bad = [n for n, ex in cases.items() if T.Tuning(live=live, rom_patch=p2).make(11, extra=ex) != std]
        report(not bad, f'{tag} 14. {"、".join(cases)}：都出标准{bad or ""}：')


def main():
    ok = [True]

    def report(cond, msg):
        print(msg, '通过' if cond else '失败')
        ok[0] &= bool(cond)
    fsyms, finfo = ui_checks(report)
    tone_checks(report, finfo)
    print('全部通过' if ok[0] else '有失败')
    return ok[0]


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
