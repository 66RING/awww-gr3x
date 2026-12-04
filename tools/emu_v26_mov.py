"""V26：包换 V26（复制自 emu_v25_mov.py）。以下是 V25 的说明：V25 录像（tools/emu_v12_mov.py 复制来改，那份不动）：包换 V25 的界面代码（src/v26_film.s）+ build_v25.mp4_patches。
在 V12 的写盒检查（avc1 / tkhd 写出 = spsclap 样片、各种不裁情形 = 原片）之外，新加 V25 读 tkhd：
  R1. 原厂读方法（打了补丁 → mp4_tkhd_read）读原片 tkhd：盒对象和不打补丁的原厂读法逐字节相同（1920x1080）；
  R2. 读 6 种画幅 spsclap 样片的 tkhd（我们写的裁后宽高）：盒对象宽高换回 1920x1080、其余字段和原厂读法相同；
      读完再用原厂写盒写出（不在录）= 原片 tkhd（相机内部看到的就是原厂录像）；
  R3. 不是我们写的尺寸（1280x720、1920x800、924.5x1080、音轨 0x0）：和原厂读法逐字节相同。
以下是 V12 的说明：
V12 录像画幅仿真（unicorn）：原厂 RTOS（打上 V12 的 MP4FLib 方法指针补丁）+ V12 追加区，跑原厂封装库的真代码。
流程（和相机停录写 moov 时一样的调用，只是流换成内存）：
  1. 原厂 avc1 建盒函数（打了补丁：avc1 / avcC 的大小、写方法换成我们的）建一个 avc1 盒，原厂读方法从样片的 avc1 盒解析
     （原厂按盒名建子盒 avcC，也用打了补丁的建盒函数）；
  2. 调盒的大小方法（+0x28）、再用原厂"写一个盒"0x53138770 写出 → 和 tools/mov_crop_v12.py spsclap 做出来的 avc1 盒逐字节比；
  3. tkhd：原厂 tkhd 建盒 + 读样片的视频轨 tkhd，写出 → 和 spsclap 的 tkhd 逐字节比；
  4. 各种不裁的情形：拍照模式、没装胶片、3:2、16:9、没在录且超过 8 秒、SPS 已经裁过 → 写出来和原片逐字节相同。
原厂 malloc / free / realloc、memcpy（用 NEON）换成桩（堆在 H 区），其余（读写流、子盒解析、大小、写盒）都是原厂代码。
样片：work/v12/录像_只读_勿外传/R0003960.MOV（机主卡上原厂录的，只读）。
用法：.venv/bin/python -I tools/emu_v12_mov.py
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn import arm_const as A
import build_c12
import build_v12
import build_v26 as build_v25
from mov_probe import find

RTOS = LAB / 'work/v1.60/sections/05_RTOS.bin'
SAMPLE = LAB / 'work/v12/录像_只读_勿外传/R0003960.MOV'
EQU = {}
for line in (LAB / 'src/v26_film.s').read_text().splitlines():
    t = line.split()
    if len(t) >= 3 and t[0] == '.equ':
        try:
            EQU[t[1].rstrip(',')] = int(t[2], 0)
        except ValueError:
            pass
H = 0x60000000
RET = H + 0x8000
HEAP = H + 0x100000
MALLOC, REALLOC, FREE, MEMCPY = 0x536131BC, 0x536131C0, 0x536131C4, 0x5313FD80
AVC1_NEW, TKHD_NEW, BOX_WRITE = 0x53133F85, 0x53131BED, 0x53138771
SIZES = {1: (1440, 1080), 2: (1080, 1080), 3: (1920, 816), 5: (864, 1080), 6: (924, 1080), 7: (1920, 708)}


def boxes_of(d):
    """样片里视频轨的 tkhd 盒、avc1 盒（整盒字节）"""
    for s, c, e in find(d, 0, len(d), ['moov', 'trak']):
        hs = [(a, b, x) for a, b, x in find(d, c, e, ['tkhd'])]
        av = d.find(b'avc1', c, e)
        if av > 0:
            a0 = av - 4
            n = struct.unpack_from('>I', d, a0)[0]
            ts, tc, te = hs[0]
            return d[ts:te], d[a0:a0 + n]
    raise SystemExit('样片里没找到视频轨')


class M:
    def __init__(self, base, code, rt):
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        size = (len(rt) + 0xFFFF) & ~0xFFFF
        u.mem_map(0x53000000, size)
        u.mem_write(0x53000000, bytes(rt))
        top = 0x53000000 + size
        end = (base + len(code) + 0xFFFF) & ~0xFFF
        if end > top:
            u.mem_map(max(top, base & ~0xFFF), end - max(top, base & ~0xFFF))
        u.mem_write(base, code)
        u.mem_map(0x55000000, 0x100000)
        u.mem_map(H, 0x400000)
        u.mem_write(RET, struct.pack('<I', 0xEAFFFFFE))
        self.heap = HEAP
        self.now = 100000
        self.stubs = {}

        def malloc(uc, n):
            p = self.heap
            self.heap = (self.heap + n + 15) & ~15
            uc.mem_write(p, bytes(n))
            return p

        def realloc(uc, p, n):
            q = malloc(uc, n)
            if p:
                uc.mem_write(q, bytes(uc.mem_read(p, n)))
            return q
        self.stub(MALLOC, lambda uc: malloc(uc, uc.reg_read(A.UC_ARM_REG_R0)))
        self.stub(REALLOC, lambda uc: realloc(uc, uc.reg_read(A.UC_ARM_REG_R0), uc.reg_read(A.UC_ARM_REG_R1)))
        self.stub(FREE, lambda uc: 0)

        def memcpy(uc):                                  # 原厂 memcpy 用 NEON，仿真器里没开浮点单元：换成桩
            d, src, n = (uc.reg_read(r) for r in (A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2))
            if n:
                uc.mem_write(d, bytes(uc.mem_read(src, n)))
            return d
        self.stub(MEMCPY, memcpy)

    def stub(self, addr, fn):
        def f(uc, a, sz, _):
            uc.reg_write(A.UC_ARM_REG_R0, fn(uc) & 0xFFFFFFFF)
            uc.reg_write(A.UC_ARM_REG_PC, uc.reg_read(A.UC_ARM_REG_LR))   # 最低位 1 = 回 Thumb（unicorn 按最低位切）
        self.u.hook_add(UC_HOOK_CODE, f, None, addr, addr)

    def call(self, fn, *args):
        u = self.u
        for r, v in zip((A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3), args):
            u.reg_write(r, v)
        u.reg_write(A.UC_ARM_REG_SP, H + 0x1F000)
        u.reg_write(A.UC_ARM_REG_LR, RET)
        u.emu_start(fn, RET, count=5_000_000)        # fn 带 1 = Thumb
        return u.reg_read(A.UC_ARM_REG_R0)

    def rd(self, a, n):
        return bytes(self.u.mem_read(a, n))

    def w32(self, a, v):
        self.u.mem_write(a, struct.pack('<I', v & 0xFFFFFFFF))

    def r32(self, a):
        return struct.unpack('<I', self.rd(a, 4))[0]

    def stream(self, data=b'', cap=0x4000):
        """内存流：[0] 缓冲、[0xC] 上限、[0x10] 最远、[0x14] 当前位置"""
        ctx = self.heap
        self.heap += 0x40
        buf = self.heap
        self.heap = (self.heap + cap + 15) & ~15
        self.u.mem_write(buf, data + bytes(cap - len(data)))
        self.u.mem_write(ctx, bytes(0x40))
        self.w32(ctx, buf)
        self.w32(ctx + 0xC, cap if not data else len(data))
        self.w32(ctx + 0x10, len(data))
        return ctx, buf


def run(syms, mach, box, new_fn, *, movie=1, film=5, aspect=3, state=2, seen_ago=None):
    """box = 样片的整盒字节；返回原厂读进来再写出去的整盒字节"""
    m = mach()
    m.stub(syms['is_movie'], lambda uc: movie)
    m.stub(syms['cur_film'], lambda uc: film)
    m.stub(syms['tex_get'], lambda uc: aspect if uc.reg_read(A.UC_ARM_REG_R0) == 3 else 0)
    m.stub(syms['now_ms'], lambda uc: m.now)
    mrec = H + 0xA000
    m.w32(EQU['MREC_GUARD'], 1)
    m.w32(EQU['MREC_OBJ'] + 0x18, mrec)
    m.w32(mrec + EQU['MREC_STATE'], state)
    if seen_ago is not None:                        # 停录后多久写 moov：先在录的时候记一次
        m.w32(mrec + EQU['MREC_STATE'], 2)
        m.call(syms['mov_seen'])
        m.w32(mrec + EQU['MREC_STATE'], state)
        m.now += seen_ago
    slot = m.heap
    m.heap += 16
    m.w32(slot, 0)
    assert m.call(new_fn, slot) == 0
    obj = m.r32(slot)
    rctx, _ = m.stream(box)
    m.w32(rctx + 0x14, 8)                          # 盒头已经读过（父盒解析时读的）
    m.w32(obj, len(box))
    m.w32(obj + 0x10, 0)                           # 盒在流里的起点 / 终点（父盒解析时填）
    m.w32(obj + 0x14, len(box))
    r = m.call(m.r32(obj + 0x2C), rctx, obj)
    assert r == 0, f'原厂读方法失败 {r:#x}'
    m.call(m.r32(obj + 0x28), obj)                 # 大小（递归到子盒）
    wctx, buf = m.stream()
    assert m.call(BOX_WRITE, wctx, obj) == 0, '原厂写盒失败'
    n = m.r32(wctx + 0x14)
    return m.rd(buf, n), m.r32(obj), m.r32(EQU['AW_RAM'] + EQU['MV_OK'])


def main():
    base, code, syms = build(LAB / 'src/v26_film.s')
    rt = bytearray(RTOS.read_bytes())
    for a, b in build_v25.mp4_patches(bytes(rt), syms).items():
        rt[a - 0x53000000:a - 0x53000000 + len(b)] = b
    mach = lambda: M(base, code, rt)
    d = SAMPLE.read_bytes()
    tk0, av0 = boxes_of(d)
    ok = True

    def check(name, good, info=''):
        nonlocal ok
        ok &= bool(good)
        print(('对 ' if good else '错 ') + name, info)

    # 0：原厂代码读进来、原样写出（不裁）= 原片字节 —— 核对仿真本身
    got, sz, mv = run(syms, mach, av0, AVC1_NEW, aspect=0)
    check('不裁（3:2）：avc1 读进来再写出 = 原片', got == av0, f'{len(got)} / {len(av0)} 字节，MV_OK={mv:#x}')
    got, sz, mv = run(syms, mach, tk0, TKHD_NEW, aspect=0)
    check('不裁（3:2）：tkhd 读进来再写出 = 原片', got == tk0, f'{len(got)} 字节')

    import tempfile
    import mov_crop_v12
    with tempfile.TemporaryDirectory() as td:
        for a, (w, h) in SIZES.items():
            dst = Path(td) / f'{a}.MOV'
            import contextlib
            import io
            with contextlib.redirect_stdout(io.StringIO()):
                mov_crop_v12.main(str(SAMPLE), str(dst), w, h, 'spsclap')
            tk1, av1 = boxes_of(dst.read_bytes())
            got, sz, mv = run(syms, mach, av0, AVC1_NEW, aspect=a)
            check(f'画幅 {a}（{w}x{h}）：avc1（avcC 改 SPS + clap）= spsclap 样片', got == av1 and sz == len(av1),
                  f'{len(got)} / {len(av1)} 字节，MV_OK={mv:#x}')
            # tkhd：同一台机器里先算 avc1（置 MV_OK），再写 tkhd —— 这里分开跑，用 MV_OK 预置模拟"moov 大小先算完"
            m = mach()
            m.w32(EQU['AW_RAM'] + EQU['MV_OK'], w | h << 16)
            slot = m.heap
            m.heap += 16
            m.w32(slot, 0)
            m.call(TKHD_NEW, slot)
            obj = m.r32(slot)
            rctx, _ = m.stream(tk0)
            m.w32(rctx + 0x14, 8)
            m.w32(obj, len(tk0))
            m.w32(obj + 0x10, 0)
            m.w32(obj + 0x14, len(tk0))
            m.call(m.r32(obj + 0x2C), rctx, obj)
            m.call(m.r32(obj + 0x28), obj)
            wctx, buf = m.stream()
            m.call(BOX_WRITE, wctx, obj)
            tg = m.rd(buf, m.r32(wctx + 0x14))
            check(f'画幅 {a}：tkhd 宽高 = spsclap 样片', tg == tk1, tg[-8:].hex())

    # 不裁的情形：写出来和原片逐字节相同、MV_OK = 0
    for name, kw in [('拍照模式', dict(movie=0)), ('没装胶片', dict(film=0)), ('16:9', dict(aspect=4)),
                     ('没在录、8 秒内录过', dict(state=0, seen_ago=7000)), ('没在录、超过 8 秒', dict(state=0, seen_ago=9000)),
                     ('没在录、从没录过', dict(state=0))]:
        got, sz, mv = run(syms, mach, av0, AVC1_NEW, **kw)
        crop = name == '没在录、8 秒内录过'
        if crop:
            check(f'{name}：裁', mv == (1920 | 816 << 16) and got != av0, f'MV_OK={mv:#x}')
        else:
            check(f'{name}：不裁、= 原片', got == av0 and mv == 0, f'MV_OK={mv:#x}')
    with tempfile.TemporaryDirectory() as td:
        dst = Path(td) / 'c.MOV'
        import contextlib
        import io
        with contextlib.redirect_stdout(io.StringIO()):
            mov_crop_v12.main(str(SAMPLE), str(dst), 1080, 1080, 'spsclap')
        _, avc = boxes_of(dst.read_bytes())
        # 已经裁过的（回放里剪辑再存）：SPS 不是原厂那种 → 整套不改。去掉 clap 再读，模拟"只剩 SPS 裁过"的文件
        i = avc.find(b'clap') - 4
        stripped = avc[:i] + avc[i + 40:]
        stripped = struct.pack('>I', len(stripped)) + stripped[4:]
        got, sz, mv = run(syms, mach, stripped, AVC1_NEW, aspect=3)
        check('SPS 已经裁过：不再裁、= 读进来的', got == stripped and mv == 0, f'MV_OK={mv:#x}')

    # ---- V25：读 tkhd ----
    TKHD_READ = 0x531318AD

    def read_tk(box, patched=True):
        m = mach()
        slot = m.heap
        m.heap += 16
        m.w32(slot, 0)
        m.call(TKHD_NEW, slot)
        obj = m.r32(slot)
        rctx, _ = m.stream(box)
        m.w32(rctx + 0x14, 8)
        m.w32(obj, len(box))
        m.w32(obj + 0x10, 0)
        m.w32(obj + 0x14, len(box))
        fn = m.r32(obj + 0x2C) if patched else TKHD_READ
        r = m.call(fn, rctx, obj)
        body = m.rd(obj + 0x18, 0x70)
        m.w32(EQU['AW_RAM'] + EQU['MV_OK'], 0)
        m.call(m.r32(obj + 0x28), obj)
        wctx, buf = m.stream()
        m.call(BOX_WRITE, wctx, obj)
        return r, body, m.rd(buf, m.r32(wctx + 0x14)), m.r32(obj + 0x2C)

    r, body, out, fn = read_tk(tk0)
    r0, body0, out0, _ = read_tk(tk0, patched=False)
    check('R0. tkhd 读方法指针 = mp4_tkhd_read', fn == syms['mp4_tkhd_read'], f'{fn:#x}')
    check('R1. 原片 tkhd：读进来和原厂读法相同、写出 = 原片', (r, body) == (r0, body0) and out == tk0 == out0, f'返回 {r}')

    def with_wh(box, w16, h16):
        return box[:-8] + struct.pack('>II', w16, h16)
    for a, (w, h) in SIZES.items():
        tk = with_wh(tk0, w << 16, h << 16)
        r, body, out, _ = read_tk(tk)
        r0, body0, out0, _ = read_tk(tk, patched=False)
        wh = struct.unpack_from('<II', body, 0x80 - 0x18)
        same_rest = body[:0x80 - 0x18] == body0[:0x80 - 0x18] and body[0x88 - 0x18:] == body0[0x88 - 0x18:]
        check(f'R2. 画幅 {a}（{w}x{h}）tkhd：相机读成 1920x1080、其余同原厂、写出 = 原片', r == r0 and wh == (1920 << 16, 1080 << 16)
              and same_rest and out == tk0, f'{wh[0] >> 16}x{wh[1] >> 16}')
    for name, w16, h16 in (('1280x720', 1280 << 16, 720 << 16), ('1920x800', 1920 << 16, 800 << 16),
                           ('924.5x1080', (924 << 16) | 0x8000, 1080 << 16), ('音轨 0x0', 0, 0), ('1080x1920', 1080 << 16, 1920 << 16)):
        tk = with_wh(tk0, w16, h16)
        a1, a2 = read_tk(tk), read_tk(tk, patched=False)
        check(f'R3. {name}：和原厂读法逐字节相同', a1[:3] == a2[:3], '')
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
