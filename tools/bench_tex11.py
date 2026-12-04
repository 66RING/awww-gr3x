"""V11 出图计算部分单独上 unicorn：直接调 src/tex_fx11.inc 里的 process(图, job, a256, 种子, 有工作区)。
两件事：
  1. 逐字节比对：C 和 tools/tex_model11.py 在多种尺寸 / 格式 / 档位下结果相同；
  2. 测速：数每一项单独开时执行了多少条指令（同一张图），看时间花在哪。指令数只代表相对多少，不等于真机毫秒。
用法：.venv/bin/python -I tools/bench_tex11.py [--full] [--count 6000x4000] [--nocheck] [--inc 旧版.inc]   （--full 加跑 6000x4000 逐字节比对，慢）
"""
import struct
import sys
import tempfile
import time
from pathlib import Path

import numpy as np
from PIL import Image
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_BLOCK
from unicorn import arm_const as A

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
import tex_model11 as TM

CODE, HEAP, HEAP_LEN = 0x60000000, 0x61000000, 0x0C000000
RET = CODE - 0x1000
WORK_LEN = 98304 + 8192 + 1024 + 4096   # V11：HDF 96KB + 暗角横向表 8KB + 颗粒预乘表 1KB + 暗角增益 4KB（tex_fx11.c WORK_LEN）
TIME = (2026, 11, 28, 21, 7, 42, 315)
PHOTO = LAB.parent / 'GRLife-GR1-Research/film-page/full-preview/texture-grain-street.jpg'   # 只读参考，和 stamp_preview11 同一张


def assemble():
    src = LAB / 'src/tex_fx11.inc'
    if '--inc' in sys.argv:                         # --inc 别的汇编：拿旧版数指令做对比（配 --nocheck）
        src = Path(sys.argv[sys.argv.index('--inc') + 1]).resolve()
    with tempfile.TemporaryDirectory() as td:
        w = Path(td) / 'bench.s'
        w.write_text(f'    .syntax unified\n    .arm\n    .equ BASE, {CODE:#x}\n    .text\nblob_start:\n    .p2align 4\n'
                     f'    .include "{src}"\n')
        _, code, syms = build(w)
    return bytes(code), syms


class Rig:
    def __init__(self):
        self.code, self.syms = assemble()
        self.tab = (LAB / 'src/tex_tables11.bin').read_bytes()
        self.tabs = TM.load_tables()

    def fresh(self):
        u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        u.mem_map(RET & ~0xFFF, 0x1000)
        u.mem_write(RET, struct.pack('<I', 0xEAFFFFFE))
        u.mem_map(CODE, (len(self.code) + 0xFFFF) & ~0xFFFF)
        u.mem_write(CODE, self.code)
        u.mem_map(HEAP, HEAP_LEN)
        self.u, self.top = u, HEAP
        return u

    def alloc(self, n, al=64):
        self.top = (self.top + al - 1) & ~(al - 1)
        a = self.top
        self.top += n
        assert self.top < HEAP + HEAP_LEN - 0x100000
        return a

    def run(self, Y, C, fmt, lv, film=0, work_ok=True, count=False):
        u = self.fresh()
        h, w = Y.shape
        ya, ca = self.alloc(Y.size), self.alloc(C.size)
        u.mem_write(ya, Y.tobytes())
        u.mem_write(ca, C.tobytes())
        img = self.alloc(24)
        u.mem_write(img, struct.pack('<IIIIII', ya, ca, w, h, w, fmt))
        tab = self.alloc(len(self.tab))
        u.mem_write(tab, self.tab)
        work = self.alloc(WORK_LEN) if work_ok else 0
        gr, hd, st, asp, vg = lv
        y, mo, d, hh, mi, s, ms = TIME
        job = self.alloc(0x6C)
        u.mem_write(job, struct.pack('<16I', 0, gr, hd, st, asp, y, mo, d, hh, mi, s, ms, tab, work, 0, 0))
        u.mem_write(job + 0x64, struct.pack('<II', film, vg))
        a256 = 256
        seed = TM.seed_of(TIME)
        sp = HEAP + HEAP_LEN - 0x10
        u.mem_write(sp, struct.pack('<I', 1 if work_ok else 0))
        for r, v in zip((A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3), (img, job, a256, seed)):
            u.reg_write(r, v & 0xFFFFFFFF)
        u.reg_write(A.UC_ARM_REG_SP, sp)
        u.reg_write(A.UC_ARM_REG_LR, RET)
        n = [0]
        if count:
            u.hook_add(UC_HOOK_BLOCK, lambda uc, a, sz, _: n.__setitem__(0, n[0] + (sz >> 2)))
        u.emu_start(self.syms['process'], RET)
        oy = np.frombuffer(bytes(u.mem_read(ya, Y.size)), np.uint8).reshape(Y.shape)
        oc = np.frombuffer(bytes(u.mem_read(ca, C.size)), np.uint8).reshape(C.shape)
        return oy, oc, n[0]

    def model(self, Y, C, fmt, lv, film=0, work_ok=True):
        Y, C = Y.copy(), C.copy()
        TM.process(Y, C, fmt, lv, TIME, 256, TM.seed_of(TIME), self.tabs, work_ok=work_ok, film=film)
        return Y, C


def photo(w, h, fmt):
    im = Image.open(PHOTO).convert('YCbCr').resize((w, h), Image.BILINEAR)
    a = np.asarray(im)
    Y = a[..., 0].copy()
    if fmt == 1:
        C = np.empty((h, w), np.uint8)
        C[:, 0::2] = a[:, 0::2, 1]
        C[:, 1::2] = a[:, 0::2, 2]
    else:
        C = np.empty((h // 2, w), np.uint8)
        C[:, 0::2] = a[0::2, 0::2, 1]
        C[:, 1::2] = a[0::2, 0::2, 2]
    return Y, C


def main():
    rig = Rig()
    ok = True
    cases = [((640, 426), 1, (0, 0, 0, 0, 3)), ((640, 426), 1, (0, 0, 0, 3, 1)), ((642, 428), 2, (0, 0, 0, 1, 2)),
             ((640, 426), 2, (0, 0, 0, 0, 3)), ((962, 640), 1, (3, 3, 2, 4, 3)), ((640, 426), 1, (2, 2, 1, 7, 2)),
             ((1920, 1280), 1, (3, 3, 2, 0, 3)), ((1920, 1280), 2, (1, 1, 1, 2, 1))]
    cases += [((w, h), f, (2, 2, 1, a, 3)) for (w, h), f in (((646, 430), 1), ((702, 468), 2)) for a in range(1, 8)]
    nowork = [((646, 430), 1, (2, 2, 2, 5, 3)), ((640, 426), 2, (1, 0, 0, 3, 3)), ((640, 426), 1, (0, 0, 2, 0, 1))]   # 没有工作区：HDF 跳过、暗角现算横向
    if '--full' in sys.argv:
        cases.append(((6000, 4000), 1, (3, 3, 2, 0, 3)))
    if '--nocheck' in sys.argv:
        cases = []
    print('== 逐字节比对（C vs 模型）')
    for (w, h), fmt, lv in cases:
        Y, C = photo(w, h, fmt)
        t0 = time.time()
        cy, cc, _ = rig.run(Y, C, fmt, lv)
        my, mc = rig.model(Y, C, fmt, lv)
        same = np.array_equal(cy, my) and np.array_equal(cc, mc)
        ok &= same
        print(f'  {w}x{h} fmt{fmt} 档位{lv}：{"相同" if same else "不同！"}（{time.time() - t0:.1f} 秒）')
    for (w, h), fmt, lv in ([] if '--nocheck' in sys.argv else nowork):
        Y, C = photo(w, h, fmt)
        cy, cc, _ = rig.run(Y, C, fmt, lv, work_ok=False)
        my, mc = rig.model(Y, C, fmt, lv, work_ok=False)
        same = np.array_equal(cy, my) and np.array_equal(cc, mc)
        ok &= same
        print(f'  {w}x{h} fmt{fmt} 档位{lv} 无工作区：{"相同" if same else "不同！"}')
    W, H = 1500, 1000
    if '--count' in sys.argv:                       # --count 6000x4000：按整张图的尺寸数指令（HDF 格子随尺寸变，小图偏高）
        W, H = map(int, sys.argv[sys.argv.index('--count') + 1].split('x'))
    print(f'== 指令数（{W}x{H} 4:2:2，单项开，最高档）')
    Y, C = photo(W, H, 1)
    base = rig.run(Y, C, 1, (0, 0, 0, 0, 0), count=True)[2]
    rows = []
    for name, lv in [('颗粒 强', (3, 0, 0, 0, 0)), ('HDF 强', (0, 3, 0, 0, 0)), ('时间戳', (0, 0, 2, 0, 0)),
                     ('暗角 强', (0, 0, 0, 0, 3)), ('暗角 弱', (0, 0, 0, 0, 1)), ('全开', (3, 3, 2, 0, 3))]:
        n = rig.run(Y, C, 1, lv, count=True)[2] - base
        rows.append((name, n))
        print(f'  {name:6s} {n / 1e6:8.1f} 百万条   每像素 {n / (W * H):5.1f} 条')
    print('结论：', '逐字节全部相同' if ok else '有不同')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
