"""冷启动仿真里"插入调用"：开机进到取景以后，原厂消息路由（0x5316F3B8，界面任务里）某一次被调用时，先暂停这次调用，
用这个任务的栈依次调一串固件函数（原厂或我们自己的），每个返回后记下 r0，全部做完再把寄存器恢复、让原来那次路由照常进行。

用途（V10 自动拷进相机）：
  · 原厂 Resource Write 往 I:\\AWWW\\ 写文件时，逐级建目录对"已存在"返回什么、覆盖已有文件用的打开模式是不是从头写；
  · 用 V10 包冷启动，插入"按 OK"（awww_on_action）和"松开 OK"，让固件自己把卡上的页面拷进内置存储；
跑完用 tools/fat_read.py 直接解析 eMMC 上的内置存储（I:，用户区扇区 0x348000 起）和 SD 卡的 FAT 映像核对。

plan(ctx) 是一个生成器：yield (函数地址, [r0..r3], [栈参数...]) → 得到 r0；ctx.put(字节) 把数据放进暂存区、返回地址，
ctx.u32(地址) 读内存。暂存区 SCRATCH 在 RTOS 映像之后、.data（0x55000000）之前，原厂和 V10 都不用。
"""
import struct
import sys
from pathlib import Path

from unicorn import UC_HOOK_CODE
from unicorn import arm_const as A

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu_coldboot import run
from fat_read import FatVolume

ROUTE = 0x5316F3B8
SCRATCH = 0x54400000          # 128 KB 暂存区：RTOS 映像之后（V10 追加区到 0x5411xxxx），开跑前单独映射成共享内存
MAGIC = SCRATCH               # 被调函数返回到这里（这一格放 b .，钩子在执行前把 PC 改走）
INTERNAL_LBA = 0x348000       # eMMC 用户区里内置存储（I:）的起始扇区（reports/v1-onboard-prep.md）
REGS = [A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3]


class Ctx:
    def __init__(self, m):
        self.m = m
        self.top = SCRATCH + 0x100
        self.results = []
        self.log = []

    def put(self, data, align=64):
        self.top = (self.top + align - 1) & ~(align - 1)
        a = self.top
        assert a + len(data) <= SCRATCH + 0x20000, '暂存区不够'
        self.m.cores[0].uc.mem_write(a, bytes(data))
        self.top += len(data)
        return a

    def cstr(self, s):
        return self.put(s.encode('latin-1') + b'\0', 4)

    def u32(self, a):
        return self.m.u32(a)

    def mem(self, a, n):
        return bytes(self.m.cores[0].uc.mem_read(a, n))


def run_calls(pkg, plan, steps, after_blocks=43_000_000, tail=3_000_000, extra_setup=None, **kw):
    """tail：插入的调用全部做完后再跑这么多块（让文件系统收尾、界面刷新）就停。
    after_blocks 可以是块数，也可以是函数 f(m) -> bool（返回真以后的第一次路由调用才插入）；extra_setup(m) 另挂钩子"""
    state = {'armed': True, 'gen': None, 'saved': None, 'done': False, 'at': None, 'core': None}
    holder = {}

    def setup(m):
        if not m.mapped(SCRATCH):
            m.share(SCRATCH, 0x20000)
        ctx = Ctx(m)
        holder['ctx'] = ctx
        m.cores[0].uc.mem_write(MAGIC, struct.pack('<I', 0xEAFFFFFE))      # b .

        def start(uc, c, item):
            fn, args, stack = item
            sp = state['saved']['sp'] - 0x200                # 不碰原来栈上的东西
            sp -= 4 * len(stack)
            sp &= ~7
            for i, v in enumerate(stack):
                uc.mem_write(sp + 4 * i, struct.pack('<I', v))
            for r, v in zip(REGS, list(args) + [0] * (4 - len(args))):
                uc.reg_write(r, v)
            uc.reg_write(A.UC_ARM_REG_SP, sp)
            uc.reg_write(A.UC_ARM_REG_LR, MAGIC)
            uc.reg_write(A.UC_ARM_REG_PC, fn)
            ctx.log.append((hex(fn), [hex(a) for a in args], m.n))

        def advance(uc, c, r0):
            try:
                item = state['gen'].send(r0) if r0 is not None else next(state['gen'])
            except StopIteration:
                s = state['saved']
                for r, v in zip(REGS, s['r']):
                    uc.reg_write(r, v)
                uc.reg_write(A.UC_ARM_REG_SP, s['sp'])
                uc.reg_write(A.UC_ARM_REG_LR, s['lr'])
                uc.reg_write(A.UC_ARM_REG_PC, ROUTE)
                state['done'] = True
                state['done_at'] = m.n
                m.halt_at = m.n + tail
                return
            start(uc, c, item)

        def on_route(uc, addr, sz, c):
            if not state['armed'] or (not after_blocks(m) if callable(after_blocks) else m.n < after_blocks):
                return
            state['armed'] = False
            state['at'] = m.n
            state['core'] = c.id
            state['saved'] = dict(r=[uc.reg_read(r) for r in REGS], sp=uc.reg_read(A.UC_ARM_REG_SP),
                                  lr=uc.reg_read(A.UC_ARM_REG_LR))
            state['gen'] = plan(ctx)
            advance(uc, c, None)

        def on_magic(uc, addr, sz, c):
            if state['gen'] is None or state['done']:
                return
            r0 = uc.reg_read(A.UC_ARM_REG_R0)
            ctx.results.append(r0)
            advance(uc, c, r0)
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_CODE, on_route, c, begin=ROUTE, end=ROUTE)
            c.uc.hook_add(UC_HOOK_CODE, on_magic, c, begin=MAGIC, end=MAGIC)
        if extra_setup:
            extra_setup(m)

    r = run(pkg, steps, setup=setup, **kw)
    r['calls'] = dict(at=state['at'], core=state['core'], done=state['done'], done_at=state.get('done_at'), results=holder['ctx'].results,
                      log=holder['ctx'].log)
    r['ctx'] = holder['ctx']
    return r


def internal_volume(r):
    card = r['_card']
    return FatVolume(lambda s: card.read(INTERNAL_LBA + s, part=0))


def sd_volume(r):
    sd = r['_sd']
    mbr = sd.read(0)
    start = struct.unpack_from('<I', mbr, 446 + 8)[0]
    return FatVolume(lambda s: sd.read(start + s))
