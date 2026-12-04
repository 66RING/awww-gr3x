"""V24：包换 V24（复制自 emu_v23_mn.py）。以下是 V23 的说明：V23：包换 V23（复制自 emu_v22_mn.py）。以下是 V22 那份的说明：V22 版（emu_v21_mn.py 复制来，只换包）。以下是 V21 的说明：V21 版（emu_v20_mn.py 复制来，只换包）。以下是 V20 的说明：V20 版（emu_v19_mn.py 复制来，只换包）。以下是 V19 的说明：V19 版（emu_v18_mn.py 复制来，只换包）。以下是 V18 的说明：V18 版（tools/emu_v17_mn.py 复制来，只换包）。以下是 V17 的说明：V17 版（tools/emu_v12_mn.py 复制来改，那份不动；包换成 V17）：加 4b——真机原厂源数据（第 26–27 字节 3F 0F，其余 0）：前 12 字节照填、后面原厂的照留；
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
from emu_v24 import load_v8, TEX_OFFS
from build_v24 import MN_JT, MN_TAG, MN_CASE

GETTER, SETENTRY, SRC_OFF = 0x535D0D6C, 0x53606738, 0x71A90
results = []


def report(ok, msg):
    results.append(ok)
    print(('通过 ' if ok else '失败 ') + msg)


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

    def setup(film, tones=(11, 11, 11), levels=(0, 0, 0, 0, 0)):
        b = bytearray(0xB28)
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
    from build_v24 import PB_EXT_SLOT, PB_EXTRACT, PB_FILTER_SITE, PB_FILTER, bl_word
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
    ok = all(results)
    print('全部通过' if ok else '有失败', f'（{sum(results)}/{len(results)}）')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
