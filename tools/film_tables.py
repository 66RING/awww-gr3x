"""胶片色调的追加数据：色调→下标的小段代码、三张加长的按色调表、每卷一份色调记录和风格矩阵。

原厂（0x536DC26C 起）：下标 = 色调（22 → 25），然后读三张 26 项的表：
  记录表 0x55018D94、色相区参数组表 0x55018CF0、标志表 0x55018E4C。整个 RTOS 里这三个地址都只在这里引用一次。
这里：
  · 0x536DC280 的三条指令换成 bl tone_to_slot + 两个 nop（src/film_tone.s）：原厂色调照旧，胶片色调 25 起 → 下标 26 起；
  · 三处 movw/movt 改指向追加区里的加长表：前 26 项逐个照抄原厂的值，后面每卷一项；
  · 每卷的记录 = 标准记录（下标 11）的拷贝，只把 f1（风格矩阵指针）换成这卷自己的矩阵；
    风格矩阵 = K · 标准风格矩阵（K 来自 work/iiix_fit/Lnn.json，Q13，行和凑成 8192）。
色调号：胶片编号 n（3..30 对应 GR1 的 Ln.G2P；32..35 是补的四卷）→ 色调 22 + n（25..52、54..57）。
  31 是原厂高反差模式，色调 53 不会出现；加长表里它的那一格（和其他空格）填标准的值，万一读到也照标准出图。
  · 三条曲线：填上下文末尾给胶片色调写 SI+0x38A98 = 2（打开原厂交叉冲洗用的"每通道曲线"合成），曲线合成取曲线时
    换成 film_curves：当前记录是胶片记录就返回记录 +0x54 指向的三条曲线，否则交给原厂函数。
  · 曲线后矩阵：每卷自己的色相矩阵组（见 HUE_STRUCT_COPY 上面的说明），纯数据，不用代码。
  · 影子色调（上机用的方式）：相机登记的色调是标准（11），胶片号存在用户设置主记录的空位里；tone_to_slot / film_sel
    先经 film_tone_of 换成"出图色调"22 + n，所以调整项天然按标准读，不再改参数直通 0x536DB7DC。
    proxy=True 时另外打上 proxy_tone（色调 25+ 直接出胶片时按标准读调整项），只给仿真对照。
  · 色相区：GR IV 的边界/选择/控制（共用一份）+ 每卷 60 个矩阵；黑白卷保持原厂（关）。纯数据。
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB, build
from emu import BASE as RTOS_BASE, RTOS, DATA_ROM, DATA_RAM
from film_order import FITTED

CALL_SITE = 0x536DC280      # 色调 → 下标
SEL_SITE = 0x536DD45C       # 填上下文末尾：mov r2,#0（写 SI+0x38A98）→ bl film_sel
GETTER_SITE = 0x536E87C4    # 曲线合成里：bl 0x536EEDF0 → bl film_curves
PARAM_SITE = 0x536DB7FC     # 参数直通：cmp r2,#0xb → bl proxy_tone（胶片色调按标准读调整项）
NOP = 0xE1A00000
TABLE_SITES = {0x55018D94: (0x536DC28C, 0x536DC294), 0x55018CF0: (0x536DC290, 0x536DC298),
               0x55018E4C: (0x536DC2A4, 0x536DC2A8)}
STD_SLOT, STD_LOOK = 11, 0x53DC2754
# 曲线后矩阵（CSP）：YCbCrMatrix 计算 0x536E4720 读 [ctx+0x18]（= 第三张按色调表 0x55018E4C 的项），
# 其第 0 字指向 12 个色相矩阵指针（下标 = 色相档位 ctx+0x5C），CSP = (色相矩阵 · BT601 + 4096) >> 13（0x536E46B0）。
# 胶片：结构整块复制（原值不动），第 0 字换成自己的指针组；档位 0–8 的矩阵 = 原厂色相矩阵 · Q，Q = B·P·B⁻¹，
# 于是 CSP = 色相 · B · P，色相调整照常生效。档位 9–11 原厂就指向同一个占位矩阵，照抄。
HUE_STRUCT_COPY = 0x80
# 色相区（MultiAxial）：第二张按色调表 0x55018CF0 → 参数组（8 字）：
#   [0] 16 个 u16 边界  [1] 选择/控制块（20 字节选择表 + 21 个 u16 控制字 + 原厂余下部分，共 0x48）
#   [2] 8 个指针 → 60 个 3×3 int32 Q10 矩阵（区 g 用第 5g..5g+4 个，5 个级别）  [3] 10 位色相表对象  [4] 控制字 = [1]+0x14  [5] YCbCr 系数
# 原厂边界、选择表全零 = 关。打开用 GR IV 原厂的值（gr3-film-mods §29，§30a/§30b/§33b 在 GR III 上实拍确认）。
MA_STOCK_SET, MA_SEL_BLOCK, MA_SEL_LEN, MA_TOBJ, MA_YCC = 0x53DC2BA0, 0x53DC2BB8, 0x48, 0x55019848, 0x53DC3A40
GR4_BOUNDS = (1298, 750, 0, 0, 1448, 843, 0, 0, 1298, 750, 0, 0, 1205, 843, 0, 0)
GR4_SEL = (0, 1, 2, 2, 2, 3, 4, 5, 5, 5, 6, 7, 8, 8, 8, 9, 10, 11, 11, 11)
GR4_CTL = (32, 328, 328, 328, 293, 800, 1600, 2400, 3200, 32, 1024, 1024, 1024, 1024, 0, 0, 0, 0, 0, 640, 1280)
GR3_CTL = (0,) + (4095,) * 8 + (32, 0, 0, 21, 62, 0, 1, 2, 7, 0, 640, 1280)
BT601 = 0x53DC1444
FILMS = FITTED                      # 3..30、32..35
# 取景图标：图标目录 0x550020FC（671 项，只有 0x53209FB8 / 0x53209FEC / DrawIcon 0x5320A7A8 三处用）挪到追加区并加长，
# 新编号 0x29F 起每卷一个；三处的上限 0x29E 一起改。像素在 ICONBIN 里 GR III 认证页 0x1E 的像素区（tools/make_film_icons.py）。
ICON_CATALOG, ICON_COUNT = 0x550020FC, 0x29F
ICON_SITES = ((0x53209FCC, 0x53209FD0), (0x5320A000, 0x5320A004), (0x5320A804, 0x5320A808))
ICON_LIMIT_SITES = (0x53209FB8, 0x53209FEC, 0x5320A7CC)
LV_ICON_SITE = 0x531710C4          # bl 0x532A9B28 → bl lv_tone_icon


def tone_of(n):
    return 22 + n


def slot_of(tone):
    return 25 if tone == 22 else (tone if tone < 25 else tone + 1)


def rom_u32(rtos, a):
    if DATA_RAM <= a < DATA_RAM + 0x3A080:          # .data：按 ROM 里的初值读
        a = a - DATA_RAM + DATA_ROM
    return struct.unpack_from('<I', rtos, a - RTOS_BASE)[0]


def rom_bytes(rtos, a, n):
    if DATA_RAM <= a < DATA_RAM + 0x3A080:
        a = a - DATA_RAM + DATA_ROM
    return rtos[a - RTOS_BASE:a - RTOS_BASE + n]


def q13_rows(m):
    """Q13 取整，每行误差补到对角线上，让行和正好 8192"""
    q = np.round(m * 8192).astype(int)
    for r in range(3):
        q[r, r] += 8192 - q[r].sum()
    assert np.all(np.abs(q) < 32768)
    return q


def enc_movw_movt(ins, value, top):
    imm = (value >> 16) if top else (value & 0xFFFF)
    return (ins & 0xFFF0F000) | ((imm >> 12) << 16) | (imm & 0xFFF)


def build_patch(fit_dir=LAB / 'work/iiix_fit_lin', variant='with_ma', films=None, proxy=False, base=None, icons=True, movie=False,
                all_films=FILMS, icon_dir=None):
    """all_films：这一版的全部拟合胶片（V7 及以前 3..30、32..35；V8 3..30、32..52），决定表长、图标目录和胶片号上限。
    films 只装一部分时（分版上机）：film_tone_of 只认这一卷（ONLY_FILM），表长仍按全部胶片，空格照标准。
    base：换装载地址；icons=False：不改取景图标（不动图标目录、不改 0x531710C4，ICONBIN 也就不用改）；
    movie=True：录像也用胶片色（V8 起）；icon_dir：图标目录（默认 V7 的 work/film_icons）。"""
    rtos = RTOS.read_bytes()
    all_films = list(all_films)
    films = all_films if films is None else list(films)
    assert all_films[:28] == list(range(3, 31)) and all_films[28:] == list(range(32, max(all_films) + 1)), '胶片号要连续（跳过 31）'
    defs = {'ONLY_FILM': films[0]} if films != all_films else None
    assert defs is None or len(films) == 1, '分版只支持一卷'
    if max(all_films) != 35:
        defs = dict(defs or {}, LAST_FILM=max(all_films))
    if movie:
        defs = dict(defs or {}, FILM_IN_MOVIE=1)
    base, code, syms = build(LAB / 'src/film_tone.s', base=base, defs=defs)
    blob = bytearray(code)
    pad = lambda n: blob.extend(b'\0' * (-len(blob) % n))
    pad(0x40)
    n_slots = slot_of(tone_of(max(all_films))) + 1  # 按全部胶片：film_tone_of 只会给出表里有的下标
    tables = {}
    for t in TABLE_SITES:
        tables[t] = base + len(blob)
        stock = [rom_u32(rtos, t + 4 * i) for i in range(26)]
        entries = stock + [stock[STD_SLOT]] * (n_slots - 26)
        blob.extend(struct.pack(f'<{n_slots}I', *entries))
    std_rec = rom_bytes(rtos, rom_u32(rtos, 0x55018D94 + 4 * STD_SLOT), 0x54)
    look_std = np.array(struct.unpack('<9h', rom_bytes(rtos, STD_LOOK, 18)), float).reshape(3, 3) / 8192
    fits = {n: json.loads((Path(fit_dir) / f'L{n:02d}.json').read_text())[variant] for n in films}
    looks, look_addr, curves = {}, {}, {}
    for n in films:                                   # 风格矩阵
        q = q13_rows(np.array(fits[n]['K_q13']) / 8192 @ look_std)
        pad(4)
        look_addr[n] = base + len(blob)
        blob.extend(struct.pack('<9h', *q.ravel()))
        looks[n] = q
    pad(4)
    rec_lo = base + len(blob)                         # 记录连续放：film_curves 用 rec_lo..rec_hi 判断"是不是胶片记录"
    rec_addr = {}
    for n in films:
        rec_addr[n] = base + len(blob)
        blob.extend(std_rec + b'\0' * 4)              # +0x54：这卷三条曲线的地址（原厂记录只有 0x54 字节，多出的一个字只有我们读）
    rec_hi = base + len(blob)
    for n in films:                                   # 曲线：R、G、B 各 256 个 u16（14 位），作用在基础 gamma 之后（0x536E8668 合成）
        pad(4)
        c = np.array(fits[n]['curves_14bit'])
        assert c.shape == (3, 256) and c.min() >= 0 and c.max() <= 16383
        curves[n] = base + len(blob)
        blob.extend(struct.pack('<768H', *c.ravel()))
    std_e4c = rom_u32(rtos, 0x55018E4C + 4 * STD_SLOT)
    std_hue_ptrs = [rom_u32(rtos, rom_u32(rtos, std_e4c) + 4 * h) for h in range(12)]
    B = np.array(struct.unpack('<9i', rom_bytes(rtos, BT601, 36)), float).reshape(3, 3) / 256
    hue_struct, qmats = {}, {}
    for n in films:                                   # 曲线后矩阵
        Q = np.array(fits[n]['csp_q8']) / 256 @ np.linalg.inv(B)        # csp_q8 = round(B·P·256) → Q = B·P·B⁻¹
        qmats[n] = Q
        pad(4)
        mats = []
        for h in range(9):
            Mh = np.array(struct.unpack('<9i', rom_bytes(rtos, std_hue_ptrs[h], 36)), float).reshape(3, 3)
            mats.append(base + len(blob))
            blob.extend(struct.pack('<9i', *np.round(Mh @ Q).astype(int).ravel()))
        arr = base + len(blob)
        blob.extend(struct.pack('<12I', *(mats + std_hue_ptrs[9:])))
        hue_struct[n] = base + len(blob)
        st = bytearray(rom_bytes(rtos, std_e4c, HUE_STRUCT_COPY))
        struct.pack_into('<I', st, 0, arr)
        blob.extend(st)
    # 色相区：边界和选择/控制块所有胶片共用一份；每卷自己的 60 个矩阵（5 个级别用同一个，同 gr3-film-mods v16）
    stock_blk = rom_bytes(rtos, MA_SEL_BLOCK, MA_SEL_LEN)
    assert stock_blk[:20] == bytes(20) and struct.unpack('<21H', stock_blk[20:62]) == GR3_CTL
    assert rom_bytes(rtos, MA_STOCK_SET, 24) == struct.pack('<6I', MA_STOCK_SET + 0x5F8, MA_SEL_BLOCK, 0x55019828,
                                                            MA_TOBJ, MA_SEL_BLOCK + 0x14, MA_YCC)
    pad(4)
    ma_bounds = base + len(blob)
    blob.extend(struct.pack('<16H', *GR4_BOUNDS))
    ma_blk = base + len(blob)
    blk = bytearray(stock_blk)
    blk[:20] = bytes(GR4_SEL)
    blk[20:62] = struct.pack('<21H', *GR4_CTL)
    blob.extend(blk)
    ma_set, ma_q10 = {}, {}
    for n in films:
        data = fits[n].get('ma_int8')
        if data is None:                              # 黑白卷不用色相区：参数组照原厂（关）
            continue
        q10 = 1024 * np.eye(3, dtype=int) + 4 * np.array(data)          # (12, 3, 3)，行 = 输出 R,G,B
        assert np.abs(q10).max() < 2048
        ma_q10[n] = q10
        pad(4)
        table = base + len(blob)
        blob.extend(struct.pack('<540i', *np.repeat(q10, 5, axis=0).ravel()))
        mlist = base + len(blob)
        blob.extend(struct.pack('<8I', *[table] * 8))
        ma_set[n] = base + len(blob)
        blob.extend(struct.pack('<8I', ma_bounds, ma_blk, mlist, MA_TOBJ, ma_blk + 0x14, MA_YCC, 0, 0))
    for n in films:
        r = rec_addr[n] - base
        struct.pack_into('<I', blob, r + 4, look_addr[n])
        struct.pack_into('<I', blob, r + 0x54, curves[n])
        s = slot_of(tone_of(n))
        for t, a in tables.items():
            src = {0x55018D94: rec_addr[n], 0x55018E4C: hue_struct[n],
                   0x55018CF0: ma_set.get(n, MA_STOCK_SET)}.get(t, rom_u32(rtos, t + 4 * STD_SLOT))
            struct.pack_into('<I', blob, a - base + 4 * s, src)
    struct.pack_into('<II', blob, syms['rec_lo'] - base, rec_lo, rec_hi)
    # 取景图标：描述符（宽高、ICONBIN 里的像素偏移）+ 加长的图标目录
    icon_catalog = icon_desc = icon_max = None
    if icons:
        icon_catalog, icon_desc, icon_max = add_icons(blob, base, rtos, films, pad, all_films, icon_dir)
    patches = {base: bytes(blob)}
    sites = [(CALL_SITE, 'tone_to_slot', 0xE3520016), (SEL_SITE, 'film_sel', 0xE3A02000), (GETTER_SITE, 'film_curves', None)]
    if icons:
        sites.append((LV_ICON_SITE, 'lv_tone_icon', 0xEB000000 | (((0x532A9B28 - LV_ICON_SITE - 8) >> 2) & 0xFFFFFF)))
    return finish(patches, sites, proxy, icons, rtos, syms, tables, icon_catalog, icon_max,
                  dict(tables=tables, looks=looks, curves=curves, rec=rec_addr, hue_struct=hue_struct, ma_set=ma_set, ma_q10=ma_q10, Q=qmats, B=B,
                       look_std=look_std, n_slots=n_slots, base=base, size=len(blob), icon_catalog=icon_catalog, icon_desc=icon_desc,
                       icon_max=icon_max, syms=syms))


def add_icons(blob, base, rtos, films, pad, all_films=FILMS, icon_dir=None):
    all_films = list(all_films)
    icon_meta = json.loads(((icon_dir or LAB / 'work/film_icons') / 'icons.json').read_text())
    assert icon_meta['first_id'] == ICON_COUNT and icon_meta['films'] == all_films
    assert films == all_films or len(films) == 1
    pad(8)
    icon_desc = {}
    for k, n in enumerate(films):
        icon_desc[n] = base + len(blob)
        blob.extend(struct.pack('<II', (40 << 16) | 40, icon_meta['spare_pixel_offset'] + 1600 * k))
    pad(4)
    icon_catalog = base + len(blob)
    for i in range(ICON_COUNT):
        blob.extend(struct.pack('<I', rom_u32(rtos, ICON_CATALOG + 4 * i)))
    for n in all_films:
        blob.extend(struct.pack('<I', icon_desc.get(n, 0)))
    icon_max = ICON_COUNT - 1 + len(all_films)
    return icon_catalog, icon_desc, icon_max


def finish(patches, sites, proxy, icons, rtos, syms, tables, icon_catalog, icon_max, info):
    if proxy:                                    # 只给仿真对照用：直接用色调 25+ 出胶片时，调整项按标准读
        sites.append((PARAM_SITE, 'proxy_tone', 0xE352000B))
    for site, sym, expect in sites:
        ins = struct.unpack_from('<I', rtos, site - RTOS_BASE)[0]
        if expect is None:                       # 原来是 bl CURVE_GETTER
            expect = 0xEB000000 | (((0x536EEDF0 - site - 8) >> 2) & 0xFFFFFF)
        assert ins == expect, f'{site:#x} 原指令 {ins:#010x} 不是预期的 {expect:#010x}'
        bl = 0xEB000000 | (((syms[sym] - site - 8) >> 2) & 0xFFFFFF)
        patches[site] = struct.pack('<I', bl)
    patches[CALL_SITE] += struct.pack('<2I', NOP, NOP)
    for lo, hi in (ICON_SITES if icons else ()):
        for site, top in ((lo, False), (hi, True)):
            ins = struct.unpack_from('<I', rtos, site - RTOS_BASE)[0]
            assert enc_movw_movt(ins, ICON_CATALOG, top) == ins, f'{site:#x} 不是预期的图标目录 movw/movt'
            patches[site] = struct.pack('<I', enc_movw_movt(ins, icon_catalog, top))
    for site in (ICON_LIMIT_SITES if icons else ()):
        ins = struct.unpack_from('<I', rtos, site - RTOS_BASE)[0]
        assert (ins & 0x0FF00000) == 0x03000000 and enc_movw_movt(ins, ICON_COUNT - 1, False) == ins, f'{site:#x} 不是 movw #0x29e'
        patches[site] = struct.pack('<I', enc_movw_movt(ins, icon_max, False))
    for t, (lo, hi) in TABLE_SITES.items():
        for site, top in ((lo, False), (hi, True)):
            ins = struct.unpack_from('<I', rtos, site - RTOS_BASE)[0]
            assert enc_movw_movt(ins, t, top) == ins, f'{site:#x} 不是预期的 movw/movt'
            patches[site] = struct.pack('<I', enc_movw_movt(ins, tables[t], top))
    return patches, info


if __name__ == '__main__':
    p, info = build_patch()
    print('追加区', hex(info['base']), '长度', info['size'], '字节；表长', info['n_slots'])
    for a, d in sorted(p.items()):
        print(f'  {a:#x}  {len(d)} 字节')
