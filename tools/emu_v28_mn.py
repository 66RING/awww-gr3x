"""V28：包换 V28（复制自 emu_v27_mn.py）。以下是 V27 的说明：
V27：包换 V27（复制自 emu_v26_mn.py）。以下是 V26 的说明：V25：包换 V25（复制自 emu_v27_mn.py），加 13–17 录像注释 0x22A 写 / 读。以下是 V24 的说明：V24：包换 V24（复制自 emu_v23_mn.py）。以下是 V23 的说明：V23：包换 V23（复制自 emu_v22_mn.py）。以下是 V22 那份的说明：V22 版（emu_v21_mn.py 复制来，只换包）。以下是 V21 的说明：V21 版（emu_v20_mn.py 复制来，只换包）。以下是 V20 的说明：V20 版（emu_v19_mn.py 复制来，只换包）。以下是 V19 的说明：V19 版（emu_v18_mn.py 复制来，只换包）。以下是 V18 的说明：V18 版（tools/emu_v17_mn.py 复制来，只换包）。以下是 V17 的说明：V17 版（tools/emu_v12_mn.py 复制来改，那份不动；包换成 V17）：加 4b——真机原厂源数据（第 26–27 字节 3F 0F，其余 0）：前 12 字节照填、后面原厂的照留；
4c——前 12 字节里原厂有数据：不动。V12–V16 那份要求整段全 0，真机一张都没写。
以下是 V12 的说明：V12 回放胶片图标（写）：拍照时给 makernote 0x208 条目填胶片号（src/v12_film.s mn_set，reports/v11-plan.md 22.7）。
真的跑原厂：条目用原厂 PentaxMakernoteEntryCreator（单例 0x535D0D6C → 虚表 +0x10 createEntry）建，
填值用原厂 PentaxMakernoteEntryDataSetter::setEntry 0x53606738（跳转表 0x208 那一格 build_v12 换成 mn_set）。
检查：
  1. 跳转表那一格是 mn_set；
  2. 装了 AWWW 胶片、原厂源数据全 0：0x208 = "AWWW" 1 胶片号 质感五项 + 19 个 0，返回 1；
  3. 没装胶片 / 原厂色调 / 胶片校验坏：0x208 = 原厂拷来的（全 0）；
  4. 原厂源数据不是全 0：照原厂拷，不动；
  5. 不同胶片 / 质感档位；
  6. 主记录单例没构造（守卫字 0）：不填、不调 USERDATA_GET；
  7. 别的标签（0x207、0x206、0x209）setEntry 跑通。
回放读取（pb_extract / pb_filter，计划 22.7）：
  8. 提取器虚表那一格是 pb_extract；简版白名单调用改成 bl pb_filter；
  9. 拍照写出的 0x208（上面第 2 项的条目缓冲）原样交给提取器 → 照片信息表胶片格 = PB_MARK | 胶片号；
 10. 标签 0 → 胶片格清 0；0x208 全 0 / 版本不对 / 胶片号超界 / 少字节 → 0；种类不是 4 → 不动；
 11. 别的标签（0x95、0x3F、0x207、0x5D）交给提取器后，信息表和直接调原厂提取器逐字节相同；
 12. 简版读取器：0x208 建出 30 字节条目、0x207 照建；原厂白名单（另起一台仿真机，免得代码缓存）不收 0x208、收 0x207。
用法：.venv/bin/python -I tools/emu_v12_mn.py
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu
from emu_v28 import load_v8, TEX_OFFS
from build_v28 import MN_JT, MN_TAG, MN_CASE

GETTER, SETENTRY, SRC_OFF = 0x535D0D6C, 0x53606738, 0x71A90
results = []


def report(ok, msg):
    results.append(ok)
    print(('通过 ' if ok else '失败 ') + msg)


SZ = {1: 1, 2: 1, 3: 2, 4: 4, 5: 8, 6: 1, 7: 1, 8: 2, 9: 4, 10: 8}
MOV = Path(__file__).resolve().parent.parent / 'work/v12/录像_只读_勿外传/R0003960.MOV'


def pxmn_entries(path=None):
    """原厂录像 R0003960 udta/PXMN 的全部项：(标签, 类型, 个数, 数据字节)。偏移相对 "RICOH" 开头。"""
    if path:
        p = Path(path).read_bytes()
    else:
        d = MOV.read_bytes()
        i = d.find(b'PXMN')
        n = struct.unpack_from('>I', d, i - 4)[0]
        p = d[i + 4:i - 4 + n]
    out = []
    for k in range(struct.unpack_from('<H', p, 8)[0]):
        t, ty, cn, v = struct.unpack_from('<HHII', p, 10 + 12 * k)
        L = SZ.get(ty, 1) * cn
        out.append((t, ty, cn, p[10 + 12 * k + 8:10 + 12 * k + 8 + L] if L <= 4 else p[v:v + L]))
    return out


def movie_checks(e, setup, creator, rec):
    """V25 录像注释（PXMN）0x22A：写（H264MakernoteEntryDataSetter 虚表格 → mv_set）、读（PentaxMakernoteVideoMetaDataExtractor 虚表格 → mv_extract）。"""
    from build_v28 import MV_SET_SLOT, MV_SETTER, MV_EXT_SLOT, MV_EXTRACT, MH_EXT_SLOT, MH_EXTRACT
    import emu_v28 as EV
    syms = EV.blob_and_patches()[3]
    PB_KEY, PB_MMARK, PB_MARK = 0x85, 0x41575600, 0x41575700
    report(e.u32(MV_SET_SLOT) == syms['mv_set'] and e.u32(MV_EXT_SLOT) == syms['mv_extract'] and e.u32(MH_EXT_SLOT) == syms['mh_extract'],
           f'13. 录像填值器虚表 {MV_SET_SLOT:#x} = mv_set、Video 提取器 {MV_EXT_SLOT:#x} = mv_extract、H264 提取器 {MH_EXT_SLOT:#x} = mh_extract')

    def mk(tag, ty, cn, data=None):
        ent = e.call(0x535D0D20, creator, tag, ty, cn, stack_args=(0,))
        L = SZ.get(ty, 1) * cn
        buf = e.u32(ent + 0x10) if L > 4 else ent + 0xC
        if data is not None:
            e.uc.mem_write(buf, data)
        return ent, buf, L

    # 填值器对象：虚表、+8 → 对象（+0xC = 原厂非编辑时给的缓冲指针 0）、+0xC → 属性（全 0：不是机内编辑）
    setter = e.alloc(0x40)
    e.w32(setter, 0x53D32708)
    o8 = e.alloc(0x40)
    e.w32(setter + 8, o8)
    prop = e.alloc(0x40000)
    e.w32(setter + 0xC, prop)

    def mset(stock=False, junk=True):
        ent, buf, L = mk(0x22A, 7, 345, bytes(range(256)) + bytes(range(89)) if junk else None)
        r = e.call(MV_SETTER if stock else e.u32(MV_SET_SLOT), setter, ent)
        return r, bytes(e.uc.mem_read(buf, L))

    s14 = []
    setup(5, levels=(2, 1, 1, 6, 2), movie=1)
    r, got = mset()
    rs, st = mset(stock=True)
    want = b'AWWW' + bytes([1, 5, 2, 1, 1, 6, 2]) + bytes(345 - 11)
    s14.append(('6:7 录像：前 11 字节 AWWW 1 5 质感（第 9 字节画幅 6）、后面原厂的 0', r == rs and got == want and st == bytes(345)))
    for asp in (1, 2, 3, 5, 7):
        setup(12, levels=(3, 3, 2, asp, 3), movie=1)
        got = mset()[1]
        s14.append((f'画幅 {asp}', got == b'AWWW' + bytes([1, 12, 3, 3, 2, asp, 3]) + bytes(334)))
    for name, kw in (('拍照模式', dict(film=5, levels=(2, 1, 1, 6, 2), movie=0)), ('没装胶片', dict(film=0, levels=(2, 1, 1, 6, 2), movie=1)),
                     ('画幅 0（3:2 = 原机）', dict(film=5, levels=(2, 1, 1, 0, 2), movie=1)), ('画幅 4（16:9）', dict(film=5, levels=(2, 1, 1, 4, 2), movie=1)),
                     ('画幅 9（超界）', dict(film=5, levels=(2, 1, 1, 9, 2), movie=1)), ('原厂正片', dict(film=5, tones=(17, 11, 11), levels=(2, 1, 1, 6, 2), movie=1))):
        setup(**kw)
        a, b = mset(), mset(stock=True)
        s14.append((name, a == b and a[1] == bytes(345)))
    setup(5, levels=(2, 1, 1, 6, 2), movie=1)
    e.w32(0x55063ED0, 0)
    a, b = mset(), mset(stock=True)
    s14.append(('主记录单例没构造', a == b and a[1] == bytes(345)))
    e.w32(0x55063ED0, 1)
    report(all(x[1] for x in s14), f'14. 录像注释 0x22A 写（原厂填值器真跑）{s14}')

    # 原厂填值器给 0x22A 别的东西（机内编辑那种）：不动。另起一台仿真机把原厂填值换成桩（填非 0）
    e2 = Emu(verbose=False)
    load_v8(e2)
    pat = bytes([0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7]) + bytes(333)

    def fake_setter(em):
        ent = em.r(1)
        em.uc.mem_write(em.u32(ent + 0x10), pat)
        return 1
    e2.stub(MV_SETTER, fake_setter)
    s14b = []
    # e2 里没有主记录桩：mv_aspect 先看守卫字（0）→ 不填；再给守卫字和主记录
    pool, pvt, fake_alloc = e2.alloc(0x40), e2.alloc(0x40), e2.alloc(0x10)
    e2.w32(pool, pvt)
    e2.w32(pvt + 8, fake_alloc)
    e2.uc.mem_write(fake_alloc, struct.pack('<I', 0xE12FFF1E))
    e2.stub(0x536ABF18, lambda em: pool)
    e2.stub(fake_alloc, lambda em: em.alloc(em.r(1)))
    rec2, ud2 = e2.alloc(0xB28), e2.alloc(0x40)
    e2.w32(ud2 + 4, rec2)
    e2.stub(0x5320B31C, lambda em: ud2)
    e2.w32(0x55063ED0, 1)
    e2.uc.mem_write(rec2, bytes(e.uc.mem_read(rec, 0xB28)))
    cr2 = e2.call(0x535D0D6C)
    ent = e2.call(0x535D0D20, cr2, 0x22A, 7, 345, stack_args=(0,))
    r = e2.call(e2.u32(MV_SET_SLOT), setter_e2 := e2.alloc(0x40), ent)
    got = bytes(e2.uc.mem_read(e2.u32(ent + 0x10), 345))
    s14b.append(('前 12 字节原厂有数据（第 11 字节 7）：不动', r == 1 and got == pat))
    pat2 = bytes(12) + bytes([9]) + bytes(332)
    pat = pat2
    ent = e2.call(0x535D0D20, cr2, 0x22A, 7, 345, stack_args=(0,))
    e2.call(e2.u32(MV_SET_SLOT), setter_e2, ent)
    got = bytes(e2.uc.mem_read(e2.u32(ent + 0x10), 345))
    s14b.append(('前 12 字节全 0、后面原厂有数据：前 11 字节照填、后面照留',
                 got[:12] == b'AWWW' + bytes([1, 5, 2, 1, 1, 6, 2, 0]) and got[12:] == pat2[12:]))
    for tag, ty, cn in ((0x22A, 7, 8), (0x22A, 2, 345), (0x229, 2, 20), (0x207, 7, 168)):
        pat = bytes(SZ.get(ty, 1) * cn)
        ent = e2.call(0x535D0D20, cr2, tag, ty, cn, stack_args=(0,))
        L = SZ.get(ty, 1) * cn
        buf = e2.u32(ent + 0x10) if L > 4 else ent + 0xC
        e2.call(e2.u32(MV_SET_SLOT), setter_e2, ent)
        s14b.append((f'标签 {tag:#x} 类型 {ty} {cn} 个：不填', bytes(e2.uc.mem_read(buf, L)) == bytes(L)))
    report(all(x[1] for x in s14b), f'14b. 录像注释写：不该填的情形 {s14b}')

    # 原厂填值器别的标签：经虚表格（mv_set）和直接调原厂逐字节相同
    s14c = []
    for tag, ty, cn, data in pxmn_entries():
        if tag == 0x22A:
            continue
        outs = []
        for stock in (False, True):
            ent, buf, L = mk(tag, ty, cn, data)
            try:
                r = e.call(MV_SETTER if stock else e.u32(MV_SET_SLOT), setter, ent)
                outs.append((r, bytes(e.uc.mem_read(buf, L))))
            except Exception as x:
                outs.append(('崩', type(x).__name__))
        s14c.append((hex(tag), outs[0] == outs[1]))
    report(all(x[1] for x in s14c), f'14c. 录像注释别的 {len(s14c)} 项：经 mv_set 和原厂填值器相同 {[t for t, ok in s14c if not ok] or "全部相同"}')

    # ---- 读：两个录像提取器（目标表都在 [提取器+0x10]）----
    def read_checks(TG, NM, CTOR, SETUP, VT, TAB, PTR_OFF, SLOT, STOCK):
        EXT, CON, PCB = e.alloc(0x40), e.alloc(0x800), e.alloc(0x1000)       # 每次同一组地址（原厂会往表里写指针，比对要地址一样）

        def new_ext():
            for a, n in ((EXT, 0x40), (CON, 0x800), (PCB, 0x1000)):
                e.uc.mem_write(a, bytes(n))
            e.call(CTOR, EXT)
            e.w32(CON + PTR_OFF, PCB)
            e.w32(EXT + 8, CON)
            e.call(SETUP, EXT)
            return EXT, CON, PCB

        def ext_run(tag, ty, cn, data, kind=4, stock=False, pre=0xDEADBEEF):
            ext, c, pcb = new_ext()
            e.w32(c + TAB + 4 * PB_KEY, pre)
            ent = mk(tag, ty, cn, data)[0]
            try:
                r = e.call(STOCK if stock else e.u32(SLOT), ext, ent, kind)
            except RuntimeError as x:
                r = '崩 ' + str(x).split('pc=')[-1]
            return r, bytes(e.uc.mem_read(c, 0x800)) + bytes(e.uc.mem_read(pcb, 0x1000)), e.u32(c + TAB + 4 * PB_KEY)

        ext, c, pcb = new_ext()
        s15 = [(f'提取器构造 + 准备：目标表 = 内容 +{TAB:#x}', e.u32(ext) == VT and e.u32(ext + 0x10) == c + TAB)]
        setup(5, levels=(2, 1, 1, 6, 2), movie=1)
        shot = mset()[1]
        r, _, cell = ext_run(0x22A, 7, 345, shot)
        s15.append(('6:7 录像写的 0x22A 读回：返回 1、格子 = 录像标记 | 6', r == 1 and cell == PB_MMARK | 6))
        for asp in (1, 2, 3, 5, 7):
            r, _, cell = ext_run(0x22A, 7, 345, b'AWWW' + bytes([1, 12, 3, 3, 2, asp, 3]) + bytes(334))
            s15.append((f'画幅 {asp}', r == 1 and cell == PB_MMARK | asp))
        r, _, cell = ext_run(0, 1, 4, bytes([0x0F, 3, 0, 0]))
        rs, _, cs = ext_run(0, 1, 4, bytes([0x0F, 3, 0, 0]), stock=True)
        s15.append(('标签 0：格子清 0，返回同原厂', cell == 0 and r == rs and cs == 0xDEADBEEF))
        report(all(x[1] for x in s15), f'15{TG}. {NM} 录像注释读 {s15}')

        s16 = []
        good = b'AWWW' + bytes([1, 5, 2, 1, 1, 6, 2]) + bytes(334)
        bad = [('原厂全 0', 7, 345, bytes(345)), ('不是 AWWW', 7, 345, b'AWWX' + good[4:]), ('版本 2', 7, 345, good[:4] + b'\x02' + good[5:]),
               ('画幅 0', 7, 345, good[:9] + b'\x00' + good[10:]), ('画幅 4', 7, 345, good[:9] + b'\x04' + good[10:]),
               ('画幅 8', 7, 345, good[:9] + b'\x08' + good[10:]), ('画幅 255', 7, 345, good[:9] + b'\xff' + good[10:]),
               ('少字节（8）', 7, 8, good[:8]), ('类型 2', 2, 345, good)]
        for name, ty, cn, data in bad:
            a, b = ext_run(0x22A, ty, cn, data), ext_run(0x22A, ty, cn, data, stock=True)
            s16.append((name, a == b and a[2] == 0xDEADBEEF))
        for kind in (0, 3, 5):
            a, b = ext_run(0x22A, 7, 345, good, kind=kind), ext_run(0x22A, 7, 345, good, kind=kind, stock=True)
            c0 = ext_run(0, 1, 4, bytes(4), kind=kind)
            s16.append((f'种类 {kind}', a == b and a[2] == 0xDEADBEEF and c0[2] == 0xDEADBEEF))
        report(all(x[1] for x in s16), f'16{TG}. {NM} 录像注释读：不认的情形交给原厂、格子不动 {s16}')

        s17, touch, crash = [], [], []
        for tag, ty, cn, data in pxmn_entries():
            a, b = ext_run(tag, ty, cn, data), ext_run(tag, ty, cn, data, stock=True)
            if isinstance(b[0], str):
                crash.append(hex(tag))
            if b[2] != 0xDEADBEEF:
                touch.append(hex(tag))
            same = a == b if tag else (a[0] == b[0] and a[2] == 0 and a[1][:TAB + 4 * PB_KEY] == b[1][:TAB + 4 * PB_KEY]
                                       and a[1][TAB + 4 * PB_KEY + 4:] == b[1][TAB + 4 * PB_KEY + 4:])
            s17.append((hex(tag), same))
        report(all(x[1] for x in s17) and not touch,
               f'17{TG}. {NM}：原厂录像 R0003960 的 {len(s17)} 项注释：经 mv_extract 和原厂提取器相同（标签 0 只多清格子）{[t for t, ok in s17 if not ok] or ""}；'
               f'原厂提取器碰格子 0x85 的项 {touch or "没有"}；要相机里别的对象、两边在同一处停的项 {crash or "没有"}')

    read_checks('', 'H264 提取器（回放用）', 0x53617B78, 0x53617B30, 0x53D32208, 0x180, 0x47C, MH_EXT_SLOT, MH_EXTRACT)
    # 17d 机主 V25 真机录的 7 段（R0009917–23：4:3 / 1:1 / 2.35 / 16:9 / 4:5 / 6:7 / 65:24）注释整段按顺序喂 H264 提取器
    RD = Path(__file__).resolve().parent.parent / 'work/v25/真机录像注释_勿外传'
    want = {9917: 1, 9918: 2, 9919: 3, 9920: 0, 9921: 5, 9922: 6, 9923: 7}
    s17d = []
    EXT, CON, PCB = e.alloc(0x40), e.alloc(0x800), e.alloc(0x1000)
    for no, asp in want.items():
        for a, n in ((EXT, 0x40), (CON, 0x800), (PCB, 0x1000)):
            e.uc.mem_write(a, bytes(n))
        e.call(0x53617B78, EXT)
        e.w32(CON + 0x47C, PCB)
        e.w32(EXT + 8, CON)
        e.call(0x53617B30, EXT)
        e.w32(CON + 0x180 + 4 * PB_KEY, 0xDEADBEEF)      # 上一条留下的
        for tag, ty, cn, data in pxmn_entries(RD / f'R000{no}_PXMN.bin'):
            ent = mk(tag, ty, cn, data)[0]
            try:
                e.call(e.u32(MH_EXT_SLOT), EXT, ent, 4)
            except RuntimeError:
                pass                                          # 0x5 / 0x230 要相机里别的对象（原厂同样停）
        cell = e.u32(CON + 0x180 + 4 * PB_KEY)
        s17d.append((f'R000{no}', hex(cell), cell == ((PB_MMARK | asp) if asp else 0)))
    report(all(x[2] for x in s17d), f'17d. 机主 V25 真机录像的注释经 H264 提取器：格子 {s17d}')
    read_checks('v', 'Video 提取器（V25 挂的）', 0x5361E498, 0x5361E370, 0x53D32958, 0x15C, 0x454, MV_EXT_SLOT, MV_EXTRACT)
    # 17c 回放拷表来源（静态）：照片 0x534EAF90 add r7, r4, #0x14C；录像 0x534F0F94 add sb, r4, #0x180 = H264 提取器的表
    w1, w2 = e.u32(0x534EAF90), e.u32(0x534F0F94)
    report(w1 == 0xE2847F53 and w2 == 0xE2849D06, f'17c. 回放拷表：照片来自内容 +0x14C（{w1:#x}）、录像来自内容 +0x180（{w2:#x}）= H264 提取器那张')
    # 照片胶片图标不会把录像标记当胶片号（pb_film 只认 PB_MARK）
    report(PB_MMARK & ~0xFF != PB_MARK, '17b. 录像标记 0x415756xx ≠ 照片标记 0x415757xx')


def main():
    e = Emu(verbose=False)
    base, blob, pt, syms, finfo = load_v8(e)
    pool, pvt, fake_alloc = e.alloc(0x40), e.alloc(0x40), e.alloc(0x10)
    e.w32(pool, pvt)
    e.w32(pvt + 8, fake_alloc)
    e.uc.mem_write(fake_alloc, struct.pack('<I', 0xE12FFF1E))
    e.stub(0x536ABF18, lambda e: pool)
    e.stub(fake_alloc, lambda e: e.alloc(e.r(1)))
    rec, ud = e.alloc(0xB28), e.alloc(0x40)
    e.w32(ud + 4, rec)
    calls = []
    e.stub(0x5320B31C, lambda em: (calls.append(1), ud)[1])
    UD_GUARD = 0x55063ED0
    e.w32(UD_GUARD, 1)
    slot = MN_JT + 4 * MN_TAG
    report(e.u32(slot) == syms['mn_set'], f'1. 跳转表 {slot:#x} = mn_set（{e.u32(slot):#x}），原厂 {MN_CASE:#x}')
    creator = e.call(GETTER)
    cvt = e.u32(creator)
    info = e.alloc(SRC_OFF + 0x100)
    e.uc.mem_write(info, bytes(SRC_OFF + 0x100))
    this = e.alloc(0x40)
    e.w32(this + 0x18, info)

    def setup(film, tones=(11, 11, 11), levels=(0, 0, 0, 0, 0), movie=0):
        b = bytearray(0xB28)
        b[0x44] = movie
        b[5:8] = bytes([film, 0, 0])
        b[0xD], b[0xE] = (0xA7 if film else 0), (film ^ 0x3C) & 0xFF
        for k, t in enumerate(tones):
            b[0x1C2 + 2 * k] = t
        x = 0x51
        for o, v in zip(TEX_OFFS, levels):
            b[o] = v
            x ^= v
        b[0x63], b[0x69] = 0x3E, x
        e.uc.mem_write(rec, bytes(b))

    def run(tag, src=bytes(30), orig=False):
        e.uc.mem_write(info + SRC_OFF, src.ljust(64, b'\0'))
        ent = e.call(e.u32(cvt + 0x10), creator, tag)
        s = MN_JT + 4 * tag
        keep = e.u32(s)
        if orig and tag == MN_TAG:
            e.w32(s, MN_CASE)
        r = e.call(SETENTRY, this, ent)
        e.w32(s, keep)
        cnt, buf = e.u32(ent + 8), e.u32(ent + 0x10)
        typ = struct.unpack('<H', bytes(e.uc.mem_read(ent + 6, 2)))[0]
        data = bytes(e.uc.mem_read(buf, cnt)) if buf and cnt <= 4096 else bytes(e.uc.mem_read(ent + 0xC, 4))
        return r, typ, cnt, data

    setup(5, levels=(2, 1, 1, 3, 2))
    r, typ, cnt, data = run(0x208)
    want = b'AWWW' + bytes([1, 5, 2, 1, 1, 3, 2]) + bytes(19)
    report((r, typ, cnt) == (1, 7, 30) and data == want, f'2. 第 5 卷、质感 2/1/1/3/2：返回 {r}，类型 {typ}，{cnt} 字节 = {data.hex()}')
    for film, lv in ((3, (0, 0, 0, 0, 0)), (12, (3, 3, 2, 7, 3)), (31, (1, 0, 2, 0, 1))):
        setup(film, tones=(16, 11, 11) if film == 31 else (11, 11, 11), levels=lv)
        got = run(0x208)[3]
        report(got == b'AWWW' + bytes([1, film]) + bytes(lv) + bytes(19), f'5. 第 {film} 卷、质感 {lv}：{got[:11].hex()}')
    for film, tones, bad, why in ((0, (11, 11, 11), 0, '没装胶片'), (5, (17, 11, 11), 0, '原厂正片'), (5, (11, 11, 11), 1, '胶片校验坏')):
        setup(film, tones=tones)
        if bad:
            e.uc.mem_write(rec + 0xE, bytes([(5 ^ 0x3C ^ 1) & 0xFF]))
        a, b = run(0x208), run(0x208, orig=True)
        report(a == b and a[3] == bytes(30), f'3. {why}：和原厂分支相同、全 0')
    setup(5, levels=(2, 1, 1, 3, 2))
    src = bytes(range(1, 31))
    a, b = run(0x208, src), run(0x208, src, orig=True)
    report(a == b and a[3] == src, f'4. 原厂源数据非 0：照原厂（{a[3][:8].hex()}…）')
    real = bytes(26) + bytes([0x3F, 0x0F, 0, 0])          # V17：真机这台 284 张照片 0x208 都是这样
    got = run(0x208, real)
    want = b'AWWW' + bytes([1, 5, 2, 1, 1, 3, 2]) + bytes(15) + bytes([0x3F, 0x0F, 0, 0])
    report((got[0], got[1], got[2]) == (1, 7, 30) and got[3] == want, f'4b. V17 真机原厂源数据（26–27 字节 3F 0F）：前 12 字节照填、原厂的照留 {got[3].hex()}')
    a = run(0x208, real, orig=True)
    report(a[3] == real, f'4b. 原厂分支对照：拷来的就是 {a[3].hex()}')
    src12 = bytes(11) + b'\x01' + bytes(14) + bytes([0x3F, 0x0F, 0, 0])
    a, b = run(0x208, src12), run(0x208, src12, orig=True)
    report(a == b and a[3] == src12, f'4c. V17 前 12 字节里原厂有数据（第 11 字节）：不动')
    e.w32(UD_GUARD, 0)
    n0 = len(calls)
    got = run(0x208)
    report(got[3] == bytes(30) and len(calls) == n0, f'6. 单例没构造：全 0、没调 USERDATA_GET（{len(calls) - n0} 次）')
    e.w32(UD_GUARD, 1)
    for tag in (0x207, 0x206, 0x209):
        a = run(tag, src)
        report(a[0] == 1 or a[0] == 0, f'7. 标签 {tag:#06x}：setEntry 跑通（返回 {a[0]}，类型 {a[1]}，{a[2]} 个）')
    # ---- 回放读取 ----
    from build_v28 import PB_EXT_SLOT, PB_EXTRACT, PB_FILTER_SITE, PB_FILTER, bl_word
    PB_KEY, PB_MARK = 0x85, 0x41575700
    report(e.u32(PB_EXT_SLOT) == syms['pb_extract'] and e.u32(PB_FILTER_SITE) == bl_word(PB_FILTER_SITE, syms['pb_filter']),
           f'8. 提取器虚表 = pb_extract（{e.u32(PB_EXT_SLOT):#x}）、白名单调用 = bl pb_filter')
    ext = e.alloc(0x40)
    e.w32(ext, 0x53D2FDF0)

    def new_md():
        md = e.alloc(0x2C0)
        e.uc.mem_write(md, bytes(0x2C0))
        return md

    def rd_entry(tag, typ, cnt, data):
        ent = e.call(0x535D0D20, creator, tag, typ, cnt, stack_args=(0,))
        buf = e.u32(ent + 0x10) if cnt > 4 else ent + 0xC
        e.uc.mem_write(buf, data)
        return ent

    def extract(ent, kind=4, md=None, stock=False):
        md = md or new_md()
        e.w32(ext + 0xC, md)
        r = e.call(PB_EXTRACT if stock else e.u32(PB_EXT_SLOT), ext, ent, kind)
        return r, md

    key = lambda md: e.u32(md + 4 * PB_KEY)
    setup(5, levels=(2, 1, 1, 3, 2))
    shot = run(0x208)[3]
    r, md = extract(rd_entry(0x208, 7, 30, shot))
    report(r == 1 and key(md) == PB_MARK | 5, f'9. 拍照写的 0x208 读回：返回 {r}，胶片格 {key(md):#x}')
    shot = run(0x208, bytes(26) + bytes([0x3F, 0x0F, 0, 0]))[3]
    r, md = extract(rd_entry(0x208, 7, 30, shot))
    report(r == 1 and key(md) == PB_MARK | 5 and shot[26:28] == b'\x3f\x0f', f'9b. V17 真机源数据下拍照写的 0x208 读回：胶片格 {key(md):#x}')
    md = new_md()
    e.w32(md + 4 * PB_KEY, 0xDEADBEEF)
    extract(rd_entry(0, 1, 4, b'\x00\x00\x00\x00'), md=md)
    s10 = [('标签 0 清 0', key(md) == 0)]
    for name, data in (('全 0', bytes(30)), ('版本 2', b'AWWW' + bytes([2, 5]) + bytes(24)), ('胶片 53', b'AWWW' + bytes([1, 53]) + bytes(24)),
                       ('胶片 0', b'AWWW' + bytes([1, 0]) + bytes(24)), ('不是 AWWW', b'AWWX' + bytes([1, 5]) + bytes(24))):
        md = new_md()
        e.w32(md + 4 * PB_KEY, 0xDEADBEEF)
        extract(rd_entry(0x208, 7, 30, data), md=md)
        s10.append((name, key(md) == 0))
    md = new_md()
    e.w32(md + 4 * PB_KEY, 0xDEADBEEF)
    extract(rd_entry(0x208, 7, 20, shot[:20]), md=md)
    s10.append(('少字节', key(md) == 0))
    md = new_md()
    e.w32(md + 4 * PB_KEY, 0x1234)
    extract(rd_entry(0x208, 7, 30, shot), kind=3, md=md)
    extract(rd_entry(0, 1, 4, bytes(4)), kind=3, md=md)
    s10.append(('种类 3 不动', key(md) == 0x1234))
    for film in (1, 31, 52):
        r, md = extract(rd_entry(0x208, 7, 30, b'AWWW' + bytes([1, film]) + bytes(24)))
        s10.append((f'胶片 {film}', key(md) == PB_MARK | film))
    report(all(x[1] for x in s10), f'10. {s10}')
    s11 = []
    for tag, typ, cnt, data in ((0x95, 1, 4, b'\x01\x02\x00\x00'), (0x3F, 1, 4, b'\x07\x01\x02\x00'),
                                (0x207, 7, 168, bytes(range(168))), (0x5D, 7, 16, bytes(range(16)))):
        a = extract(rd_entry(tag, typ, cnt, data))
        b = extract(rd_entry(tag, typ, cnt, data), stock=True)
        s11.append((hex(tag), a[0] == b[0] and bytes(e.uc.mem_read(a[1], 0x2C0)) == bytes(e.uc.mem_read(b[1], 0x2C0))))
    report(all(x[1] for x in s11), f'11. 别的标签和原厂提取器相同 {s11}')
    simple = e.call(0x535D3CA4)
    svt = e.u32(simple)
    mk = lambda tag, cnt: e.call(e.u32(svt + 0xC), simple, tag, 7, cnt, stack_args=(0,))
    a208, a207 = mk(0x208, 30), mk(0x207, 168)
    e2 = Emu(verbose=False)                                             # 原厂白名单：直接调 0x535D3D0C（不经挂点）
    load_v8(e2)
    st = {t: e2.call(PB_FILTER, 0, t) for t in (0x207, 0x208, 0x209, 0x222)}
    report(a208 != 0 and a207 != 0 and e.u32(a208 + 8) == 30 and st[0x208] == 0 and st[0x207] == 1,
           f'12. 简版读取器：0x208 {a208:#x}、0x207 {a207:#x}；原厂白名单 {dict((hex(k), v) for k, v in st.items())}')
    movie_checks(e, setup, creator, rec)
    ok = all(results)
    print('全部通过' if ok else '有失败', f'（{sum(results)}/{len(results)}）')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
