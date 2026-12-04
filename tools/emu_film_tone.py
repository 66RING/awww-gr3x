"""仿真核对胶片色调（src/film_tone.s + tools/film_tables.py），拍照和取景两条路都跑：
  1. 原厂色调 0–24（含交叉冲洗 21 的原厂预设链）：改前改后输出逐字节相同；
  2. 同一个对象先出一卷胶片、再出原厂色调：和原厂固件"先出交叉冲洗、再出这个色调"逐字节相同
     （原厂本身在用过合成曲线之后会留下 info+0x82AF 这一个标志字节，胶片的表现要和原厂一样）；
  3. 每卷胶片（色调 25–52）和标准相比，只在 CCA0、CSP、色相区（边界/选择/矩阵 info+0x1C0..0x81F，控制字 +0xB20..0xB5F）
     和 gamma 表区域不同；
  4. CCA0 = 胶片风格矩阵 · 标准风格矩阵⁻¹ · 标准 CCA0（±2：固件定点运算 + 行和凑 256）；
  5. 曲线合成（Gamma 子对象 +0x2A08/+0x2C08/+0x2E08）= 胶片曲线(基础 gamma)，按原厂的 Base>>6 + 6 位插值（±1/16384），
     Y 表（+0x3008）= (77R+150G+29B)>>8；
  6. CSP（info+0x12A0，9 个 9 位有符号数）= 拟合导出的 csp_q8（= round(BT601·P·256)）。
     胶片色调的色相调整目前被原厂强制成中性（gr3-film-mods §24），所以只核对档位 4；矩阵组 0–8 都已备好；
  7. 色相区寄存器（gr3-film-mods §15 的寄存器位置）：边界 = GR IV 值，选择表按 4 位打包 = GR IV 值，控制字 = GR IV 值，
     60 个矩阵（12 位有符号 Q10，第 m 个在半字 272+64·(m//5)+10·(m%5)）= 这卷的矩阵；黑白卷（不用色相区）色相区和标准相同；
  8. 调整项代理（胶片按标准读调整项）。抽 4 卷，每项取 0/2/6/8 档：
     饱和度：CCA0 = A(饱和度)·胶片 CCA0(中性)，A 从标准模式算（±2）；
     色相：CSP = (round(原厂色相矩阵·Q) · BT601 + 4096) >> 13，整数精确；
     对比度/高光/暗部：基础 gamma 和标准同设置时逐点相同，合成 = 胶片曲线(基础 gamma)（±1/16384）；
     并且 CCA0、CSP、色相区、gamma 表以外的输出都和标准同设置时逐字节相同。
     （影调、锐度：标准模式自己在仿真里就不变——它们在被桩掉的环节——不在这里核对。）
  1–8 用色调 25–52 直接出胶片（加 proxy_tone 对照）。上机用的是影子色调（相机登记标准 11，胶片号在用户设置主记录 +5..+7），另查：
  9. 影子色调：不加 proxy_tone 的补丁、没有主记录时，原厂色调 0–24 改前改后逐字节相同；
 10. 标准 + 主记录选了第 n 卷 = 色调 22+n 直接出胶片（逐字节，32 卷 × 中性 + 饱和度 2 / 对比度 6 / 色相 8 抽查）；
 11. 不该出胶片的情形都出原厂：当前组登记的不是标准、出图色调不是标准、标志字节或校验不对、录像、
     胶片记在别的组、胶片号越界；记在当前组（No1/No2）时照样出胶片。
用法：emu_film_tone.py [with_ma|global_fit]
"""
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import emu_tuning as T
from film_tables import FILMS, build_patch, tone_of

USER_REC = 0x55063F34


def user_record(film=(0, 0, 0), cur=0, tones=(11, 11, 11), movie=0, magic=0xA7, sum_fix=0):
    """extra 回调：造一份用户设置主记录（只填用到的字节），挂到 [0x55063F34]"""
    def f(e, st):
        rec = e.alloc(0xB28)
        e.uc.mem_write(rec, bytes(0xB28))
        e.uc.mem_write(rec + 5, bytes(film))
        e.uc.mem_write(rec + 0xD, bytes([magic, (film[0] ^ film[1] ^ film[2] ^ 0x3C ^ sum_fix) & 0xFF]))
        e.uc.mem_write(rec + 0x44, bytes([movie]))
        e.uc.mem_write(rec + 0x1C0, bytes([cur]))
        for k, t in enumerate(tones):
            e.uc.mem_write(rec + 0x1C2 + 2 * k, bytes([t]))
        e.w32(USER_REC, rec)
    return f


def both(*fs):
    def f(e, st):
        for g in fs:
            if g:
                g(e, st)
    return f


def shadow_checks(report, patches_p, patches_s):
    for live in (False, True):
        tag = '取景' if live else '拍照'
        bad = [t for t in range(25) if T.Tuning(live=live, rom_patch=patches_s).make(t) != T.Tuning(live=live).make(t)]
        report(not bad, f'{tag} 9. 影子色调补丁、没有主记录：原厂色调 0–24 逐字节相同{"（不同：" + str(bad) + "）" if bad else ""}：')
        adj = [None, lambda e, st: e.uc.mem_write(st + 0x77D, b'\x02'), lambda e, st: e.uc.mem_write(st + 0x780, b'\x06'),
               lambda e, st: e.uc.mem_write(st + 0x77E, b'\x08')]
        bad = []
        for n in FILMS:
            for k, a in enumerate(adj if n in (5, 13, 22, 29) else adj[:1]):
                want = T.Tuning(live=live, rom_patch=patches_p).make(tone_of(n), extra=a)
                got = T.Tuning(live=live, rom_patch=patches_s).make(11, extra=both(user_record((n, 0, 0)), a))
                if got != want:
                    bad.append((n, k))
        report(not bad, f'{tag} 10. 标准 + 主记录第 n 卷 = 色调 22+n（32 卷，4 卷再抽调整项）{"（不同：" + str(bad[:5]) + "）" if bad else ""}：')
        std = T.Tuning(live=live).make(11)
        cases = {
            '当前组登记正片': (17, user_record((5, 0, 0), tones=(17, 11, 11)), 17),
            '出图色调是正片': (17, user_record((5, 0, 0)), 17),
            '主记录色调正片、出图色调标准': (11, user_record((5, 0, 0), tones=(17, 11, 11)), 11),
            '标志字节不对': (11, user_record((5, 0, 0), magic=0), 11),
            '校验不对': (11, user_record((5, 0, 0), sum_fix=1), 11),
            '录像': (11, user_record((5, 0, 0), movie=1), 11),
            '胶片记在 No1、当前 No0': (11, user_record((0, 5, 0)), 11),
            '胶片号 2（越界）': (11, user_record((2, 0, 0)), 11),
            '胶片号 31（高反差，不是影子胶片）': (11, user_record((31, 0, 0)), 11),
            '胶片号 36（越界）': (11, user_record((36, 0, 0)), 11),
        }
        bad = []
        for name, (tone, ex, ref_tone) in cases.items():
            ref = std if ref_tone == 11 else T.Tuning(live=live).make(ref_tone)
            if T.Tuning(live=live, rom_patch=patches_s).make(tone, extra=ex) != ref:
                bad.append(name)
        film5 = T.Tuning(live=live, rom_patch=patches_p).make(tone_of(5))
        for cur, film in ((1, (0, 5, 0)), (2, (0, 0, 5))):
            if T.Tuning(live=live, rom_patch=patches_s).make(11, extra=user_record(film, cur=cur)) != film5:
                bad.append(f'No{cur} 出不来')
        report(not bad, f'{tag} 11. {len(cases)} 种不该出胶片的情形都出原厂，No1/No2 记的胶片照出{"（不对：" + str(bad) + "）" if bad else ""}：')


GAMMA_OBJ = 0x17C                       # ImageTuning + 0x17C → Gamma 子对象
BASE_OFF, COMP_OFF = 0, (0x2A08, 0x2C08, 0x2E08, 0x3008)


def cca0(o):
    a, b = T.REGIONS['CCA0']
    return np.array([x if x < 2048 else x - 4096 for x in struct.unpack('<9H', o[a:b])], float).reshape(3, 3)


def u16s(e, a, n=256):
    return np.array(struct.unpack(f'<{n}H', e.uc.mem_read(a, 2 * n)), float)


def composite_error(tu, curve_addr):
    e = tu.e
    g = e.u32(tu.obj + GAMMA_OBJ)
    base = u16s(e, g + BASE_OFF).astype(int)
    comp = [u16s(e, g + o) for o in COMP_OFF]
    cur = u16s(e, curve_addr, 768).reshape(3, 256)
    i, f = np.minimum(base >> 6, 255), (base & 63) / 64
    j = np.minimum(i + 1, 255)
    err = max(np.abs(np.where(base >> 6 >= 255, c[255], c[i] * (1 - f) + c[j] * f) - comp[k]).max() for k, c in enumerate(cur))
    y = np.floor((77 * comp[0] + 150 * comp[1] + 29 * comp[2]) / 256)
    return err, np.abs(y - comp[3]).max()


def csp(o):
    a, b = T.REGIONS['CSP']
    return np.array([(v & 0x1FF) - 512 if v & 0x100 else v & 0x1FF for v in struct.unpack('<9H', o[a:b])]).reshape(3, 3)


def hw(o, i):
    return struct.unpack_from('<H', o, 2 * i)[0]


def s12(v):
    return (v & 0xFFF) - 4096 if v & 0x800 else v & 0xFFF


def ma_ok(o, std, q10):
    from film_tables import GR4_BOUNDS, GR4_SEL, GR4_CTL
    if q10 is None:
        a, b = T.REGIONS['MA']
        c, d = T.REGIONS['MA_CTL']
        return o[a:b] == std[a:b] and o[c:d] == std[c:d]
    bounds = tuple(hw(o, i) & 0xFFF for i in range(224, 240))
    sel = []
    for i in range(240, 248, 2):                       # 5 个 4 位选择占两个半字
        v = hw(o, i) | hw(o, i + 1) << 16
        sel += [(v >> (4 * k)) & 0xF for k in range(5)]
    ctl = [hw(o, i) for i in range(1424, 1451)]
    want_ctl = [GR4_CTL[0], 0, 0, 0, *GR4_CTL[1:10], 0, 0, 0, *GR4_CTL[10:21]]   # 寄存器里控制字[0]、[1..9]、[10..20] 之间各隔 3 个半字
    mats = all([s12(hw(o, 272 + 64 * (m // 5) + 10 * (m % 5) + k)) for k in range(9)] == list(q10[m // 5].ravel())
               for m in range(60))
    return bounds == GR4_BOUNDS and tuple(sel) == GR4_SEL and ctl == want_ctl and mats


def adjust_check(patches, info):
    from emu import RTOS
    from film_tables import rom_bytes, rom_u32
    rt = RTOS.read_bytes()
    B = np.array(struct.unpack('<9i', rom_bytes(rt, 0x53DC1444, 36))).reshape(3, 3)
    e4c = rom_u32(rt, 0x55018E4C + 4 * 11)
    hue_ptr = [rom_u32(rt, rom_u32(rt, e4c) + 4 * h) for h in range(9)]
    regions = [T.REGIONS[k] for k in ('CCA0', 'CSP', 'MA', 'MA_CTL', 'GAM')]
    bad = []
    c_std4 = cca0(T.Tuning().make(11))
    for n in (5, 13, 22, 29):
        ft = tone_of(n)
        c_f4 = cca0(T.Tuning(rom_patch=patches).make(ft))
        for off, name in ((0x77D, '饱和度'), (0x77E, '色相'), (0x780, '对比度'), (0x781, '高光'), (0x782, '暗部')):
            for v in (0, 2, 6, 8):
                setp = lambda e, st: e.uc.mem_write(st + off, bytes([v]))
                std = T.Tuning().make(11, extra=setp)
                tu = T.Tuning(rom_patch=patches)
                o = tu.make(ft, extra=setp)
                if any(not any(a <= x < b for a, b in regions) for x, _ in T.diff_ranges(std, o)):
                    bad.append((n, name, v, '色彩以外不同'))
                if name == '饱和度':
                    A = cca0(std) @ np.linalg.inv(c_std4)
                    if np.abs(np.round(A @ c_f4) - cca0(o)).max() > 2:
                        bad.append((n, name, v))
                elif name == '色相':
                    Mh = np.array(struct.unpack('<9i', rom_bytes(rt, hue_ptr[v], 36)), float).reshape(3, 3)
                    pred = (np.round(Mh @ info['Q'][n]).astype(np.int64) @ B + 4096) >> 13
                    if not np.array_equal(np.where(pred > 255, pred - 512, pred), csp(o)):
                        bad.append((n, name, v))
                else:
                    ts = T.Tuning()
                    ts.make(21, extra=setp)                       # 交叉冲洗 = 标准记录 + 合成：拿它的基础 gamma 当"标准同设置"
                    g_s, g_f = ts.e.u32(ts.obj + GAMMA_OBJ), tu.e.u32(tu.obj + GAMMA_OBJ)
                    same_base = np.array_equal(u16s(ts.e, g_s), u16s(tu.e, g_f))
                    ec, ey = composite_error(tu, info['curves'][n])
                    if not (same_base and ec < 1 and ey == 0):
                        bad.append((n, name, v))
    return not bad, f'8. 调整项代理：饱和度/色相/对比度/高光/暗部 × 0/2/6/8 档 × 4 卷，按标准生效{"（不对：" + str(bad[:4]) + "）" if bad else ""}：'


def main(variant='with_ma'):
    patches, info = build_patch(variant=variant, proxy=True)
    patches_s, _ = build_patch(variant=variant)
    fails = 0

    def report(ok, text):
        nonlocal fails
        fails += not ok
        print(text, '通过' if ok else '不通过')

    for live in (False, True):
        tag = '取景' if live else '拍照'
        fresh = {t: T.Tuning(live=live).make(t) for t in range(25)}
        bad = [t for t in range(25) if T.Tuning(live=live, rom_patch=patches).make(t) != fresh[t]]
        report(not bad, f'{tag} 1. 原厂色调 0–24 改前改后逐字节相同{"（不同：" + str(bad) + "）" if bad else ""}：')
        leak = []
        for t in (11, 17, 21, 22, 16):
            ref = T.Tuning(live=live)
            ref.make(21)
            tu = T.Tuning(live=live, rom_patch=patches)
            tu.make(tone_of(5))
            if tu.make(t) != ref.make(t):
                leak.append(t)
        report(not leak, f'{tag} 2. 先出胶片再出原厂色调，和原厂先出交叉冲洗时相同{"（受影响：" + str(leak) + "）" if leak else ""}：')
        std, cs = fresh[11], cca0(fresh[11])
        ls_inv = np.linalg.inv(info['look_std'])
        outside, worst_cca, worst_c, worst_y, worst_csp, ma_bad = [], 0, 0, 0, 0, []
        pa, pb = T.REGIONS['CSP']
        ma, mb = T.REGIONS['MA']
        mc, md = T.REGIONS['MA_CTL']
        ca, cb = T.REGIONS['CCA0']
        ga, gb = T.REGIONS['GAM']
        for n in FILMS:
            tu = T.Tuning(live=live, rom_patch=patches)
            o = tu.make(tone_of(n))
            out = [hex(x) for x, y in T.diff_ranges(std, o) 
                   if not (ca <= x < cb or ga <= x < gb or pa <= x < pb or ma <= x < mb or mc <= x < md)]
            if out:
                outside.append((n, out[:3]))
            worst_cca = max(worst_cca, np.abs(np.round(info['looks'][n] / 8192 @ ls_inv @ cs) - cca0(o)).max())
            ec, ey = composite_error(tu, info['curves'][n])
            if not ma_ok(o, std, info['ma_q10'].get(n)):
                ma_bad.append(n)
            worst_csp = max(worst_csp, np.abs(csp(o) - np.round(info['Q'][n] @ info['B'] * 256)).max())
            worst_c, worst_y = max(worst_c, ec), max(worst_y, ey)
        report(not outside, f'{tag} 3. 32 卷只在 CCA0、CSP、色相区和 gamma 表区域和标准不同{"（" + str(outside[:3]) + "）" if outside else ""}：')
        report(worst_cca <= 2, f'{tag} 4. CCA0 和预测最大差 {worst_cca:.0f}（容差 2）：')
        report(worst_csp <= 1, f'{tag} 6. CSP 和拟合值最大差 {worst_csp:.0f}（容差 1）：')
        report(not ma_bad, f'{tag} 7. 色相区寄存器 = GR IV 参数 + 每卷矩阵（{len(info["ma_q10"])} 卷开、黑白卷关）{"（不对：" + str(ma_bad) + "）" if ma_bad else ""}：')
        report(worst_c < 1 and worst_y == 0, f'{tag} 5. 曲线合成和预测最大差 {worst_c:.3f}/16384，Y 表最大差 {worst_y:.0f}：')
    report(*adjust_check(patches, info))
    shadow_checks(report, patches, patches_s)
    print('全部通过' if not fails else f'{fails} 项不通过')
    return fails


if __name__ == '__main__':
    sys.exit(main(*sys.argv[1:]))
