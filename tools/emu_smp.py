"""整机冷启动仿真（第二轮：多核 + 中断）。单核版 tools/emu_boot.py 停在 RTOS 空闲循环：开机任务被派到 CPU1/CPU2 上，单核永远跑不到。

模型：
  · 3 个核（固件只用核 0..2，核 3 在复位代码里直接停机），每个核一个 unicorn 实例（Cortex-A15），
    整个地址空间用同一块主机内存（mem_map_ptr）共享；没映射的地址第一次访问时给所有核补一页零。
  · 核号：固件 906 处 `mrc p15,0,Rt,c0,c0,5`（读 MPIDR）逐条挂钩，返回各自核号。
  · 三个核都从复位向量 0x53000000 起跑：核 1/2 照原厂代码在 wfe 里等核 0 写魔数 0xBEEFCAFE（0x100FFF0）。
  · 轮流执行：每个核一次跑一个时间片（若干基本块）；碰到 wfe 就让出。
  · 异常：SVC 按 ARM 规则进 SVC 模式、跳 0x53000008；IRQ 进 IRQ 模式、跳 0x53000018；FIQ 进 FIQ 模式、跳 0x5300001C。
  · 组 0 中断走 FIQ（GIC v2）：GICC_CTLR 的 FIQEn（bit3）置位、且 IGROUPR 里该中断的位 = 0 时，以 FIQ 送达。
    固件 BOOT（0x50B0036C / 0x50B003C8）把 IGROUPR0 写成 0xFFFF7FFF、GICC_CTLR 写成 0x1F，所以只有 15 号 SGI 是 FIQ：
    RTOS 的 FIQ 入口读 IAR，= 15 就调 0x5383C8E4（地址放在 0x53000214），那是“叫停其它核”的应答
    （发起方 0x5383C4E8 给目标核发 SGI 15，再死等 0x55384700 + 4×核号 被应答方写 1）。
  · GIC：CPU 接口 0x1D002000（每个核各自的挂起集合），IAR(+0xC) 读出最高优先的挂起中断号（SGI 带来源核号），没有就 1023；
    分发器 SGIR(0x1D001F00) 的写入变成目标核上的 SGI；系统节拍 = 131 号（内核节拍函数 0x530519BC）送给核 0。
  · 时间：每 TICK 个全局基本块来一拍；所有核都在 wfe 空闲时直接快进到下一拍。
外设寄存器一律读回 0，之后的分支和真机不一定一样——结论只覆盖仿真走到的这一段。
用法：.venv/bin/python -I tools/emu_smp.py <包1> [<包2>] [--steps N] [--tick N]
"""
import argparse
import ctypes
import hashlib
import struct
import sys
from pathlib import Path

from unicorn import (Uc, UcError, UC_ARCH_ARM, UC_MODE_ARM, UC_PROT_ALL, UC_HOOK_BLOCK, UC_HOOK_MEM_UNMAPPED,
                     UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_HOOK_MEM_FETCH, UC_HOOK_INTR, UC_HOOK_CODE)
from unicorn import arm_const as A
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu_boot import image, RTOS_LOAD, APPEND_AT

NCORE = 3
GICC = 0x1D002000
GICD = 0x1D001000
TICK_IRQ = 131
I2C_BASE = 0x1E003000
UART = 0x1DE00000
CNT = 0x1D010000
REGS = [getattr(A, f'UC_ARM_REG_R{i}') for i in range(13)] + [A.UC_ARM_REG_SP, A.UC_ARM_REG_LR, A.UC_ARM_REG_PC]
md = Cs(CS_ARCH_ARM, CS_MODE_ARM)


class Core:
    def __init__(self, cid, machine):
        self.id = cid
        self.m = machine
        self.uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(A.UC_CPU_ARM_CORTEX_A15)
        self.pc = RTOS_LOAD
        self.pend = set()            # 挂起的中断号（SGI 记成 (号, 来源核)）
        self.svc = None
        self.irq_due = False
        self.idle = False
        self.n = 0
        self.svcs = 0
        self.irqs = 0
        self.fiqs = 0
        self.skipped = []
        self.last = None
        self.rep = 0
        self.spun = False
        self.last_mmio = None


class Machine:
    def __init__(self, rtos, tick, quantum=2000, images=None, ncore=NCORE, entry=RTOS_LOAD, mpidr_from=()):
        """rtos：只给 RTOS 映像时照第二轮的做法（装在 0x53000000、3 核从复位起跑）。
        images=[(地址, 字节)]：任意映像（例如 BOOT）；entry：所有核的起跑地址；
        mpidr_from=[(地址, 字节)]：另外要挂 MPIDR 钩子的代码（例如之后才会被装进内存的 RTOS）。"""
        self.ncore = ncore
        self.tick = tick
        self.quantum = quantum
        self.bufs = []
        self.pages = set()
        self.cores = [Core(i, self) for i in range(ncore)]
        self.n = 0
        self.next_tick = tick
        self.ticks = 0
        self.ff = 0
        self.seen = set()
        self.order = []
        self.h = hashlib.sha256()
        self.touched = []
        self.sgis = 0
        self.written = set()
        self.forced = []
        self.fix = []
        self.i2c_go = [False] * 3
        self.i2c_log = []
        self.uart = bytearray()
        self.post = []
        self.timers = []                    # [(第几拍, 函数)]：外设模型用 after() 定时做事（按节拍计，空闲快进时也准）
        self.time_skip = 0
        self.devices = []
        if images is None:
            images = [(RTOS_LOAD, rtos)]
        size = (len(rtos) + 0xFFFFF) & ~0xFFFFF if rtos else 0x100000
        self.share(RTOS_LOAD, max(size, 0x1100000))          # RTOS 区（BOOT 之后会把 RTOS 装到这里）
        self.rtos_end = RTOS_LOAD + max(size, 0x1100000)
        self.share(0x1D000000, 0x10000)
        sites = set()
        for addr, blob in list(images) + list(mpidr_from):
            if not (RTOS_LOAD <= addr < self.rtos_end):
                lo = addr & ~0xFFFF
                hi = (addr + len(blob) + 0xFFFF) & ~0xFFFF
                for pg in range(lo, hi, 0x10000):
                    if not self.mapped(pg):
                        self.share(pg, 0x10000)
            sites |= {addr + o for o in range(0, len(blob) - 3, 4)
                      if (struct.unpack_from('<I', blob, o)[0] & 0x0FFF0FFF) == 0x0E100FB0}
        for addr, blob in images:
            self.cores[0].uc.mem_write(addr, blob)
        for c in self.cores:
            self.hook(c, sorted(sites))
            c.uc.reg_write(A.UC_ARM_REG_CPSR, 0x1D3)
            c.pc = entry

    def mapped(self, a):
        return (a & ~0xFFFF) in self.pages64

    def share(self, addr, size):
        if not hasattr(self, 'regions'):
            self.regions = []
            self.pages64 = set()
        self.regions.append((addr, addr + size))
        self.pages64.update(range(addr & ~0xFFFF, addr + size, 0x10000))   # 按 64 KB 页记，查询 O(1)
        buf = ctypes.create_string_buffer(size)
        self.bufs.append(buf)
        for c in getattr(self, 'cores', []):
            c.uc.mem_map_ptr(addr, size, UC_PROT_ALL, ctypes.addressof(buf))
        self.pages.add(addr)

    def share_run(self, a, chunk=0x100000):
        """补零页：把 a 所在 1 MB 块里、包含 a 的那一段连续未映射的 64 KB 页一次映射上。
        unicorn 每映射一次都要重建整张内存表，按 64 KB 一页补，页数上千时（升级包解码出 60 MB）慢到跑不动；
        成片映射只影响速度：新页内容都是 0，和逐页补一样。"""
        lo = hi = a & ~0xFFFF
        base = a & ~(chunk - 1)
        while lo - 0x10000 >= base and not self.mapped(lo - 0x10000):
            lo -= 0x10000
        while hi + 0x10000 < base + chunk and not self.mapped(hi + 0x10000):
            hi += 0x10000
        self.share(lo, hi + 0x10000 - lo)

    def hook(self, c, sites):
        uc = c.uc
        m = self

        def mpidr(uc, addr, sz, _):
            w = struct.unpack('<I', bytes(uc.mem_read(addr, 4)))[0]
            cond = w >> 28
            if cond == 0xE and (w & 0x0FFF0FFF) == 0x0E100FB0:
                uc.reg_write(REGS[(w >> 12) & 0xF], 0x80000000 | c.id)
                uc.reg_write(A.UC_ARM_REG_PC, addr + 4)
        for s in sites:
            uc.hook_add(UC_HOOK_CODE, mpidr, begin=s, end=s)

        def unmapped(uc, access, addr, sz, value, _):
            a0 = addr & ~0xFFFF
            if m.mapped(a0) or len(m.pages) > 4000:
                return False
            try:
                m.share_run(a0)
            except UcError:
                return False
            return True
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, unmapped)

        def block(uc, addr, sz, _):
            if m.fix:
                m.apply_fix()
            if m.post:
                post, m.post = m.post, []
                for ctl, off, sz, value, old in post:
                    ctl.on_write(off, sz, value, old)
            polled, c.last_mmio = c.last_mmio, None
            c.n += 1
            m.n += 1
            if addr not in m.seen:
                m.seen.add(addr)
                m.order.append((m.n, c.id, addr))
            m.h.update(struct.pack('<BI', c.id, addr))
            if addr == c.last:
                c.rep += 1
            else:
                c.last, c.rep = addr, 0
            if c.rep > 1000 and polled is not None:
                m.release(c, polled, addr)
            if c.n >= c.stop_at or c.rep > 1000:          # 时间片用完，或同一块连转 1000 次（自旋等待）：让出
                c.rep = 0
                c.spun = True
                uc.emu_stop()
            elif c.pend and (m.fiq_ready(c) or m.irq_ready(c)):
                c.irq_due = True
                uc.emu_stop()
        uc.hook_add(UC_HOOK_BLOCK, block)

        def intr(uc, n, _):
            if n == 2:
                c.svc = uc.reg_read(A.UC_ARM_REG_PC)
                c.svcs += 1
            else:
                c.fault = (n, uc.reg_read(A.UC_ARM_REG_PC))
            uc.emu_stop()
        uc.hook_add(UC_HOOK_INTR, intr)

        def gicc(uc, access, addr, sz, value, _):
            if addr == GICC + 0xC:
                v = 1023
                fiq = uc.reg_read(A.UC_ARM_REG_CPSR) & 0x1F == 0x11
                cand = [k for k in c.pend if m.group0(k[0]) == fiq] or (list(c.pend) if not fiq else [])
                if cand:
                    k = min(cand, key=lambda x: x[0])
                    c.pend.discard(k)
                    v = k[0] | (k[1] << 10)
                uc.mem_write(GICC + 0xC, struct.pack('<I', v))
        uc.hook_add(UC_HOOK_MEM_READ, gicc, begin=GICC, end=GICC + 0xFFF)

        def sgir(uc, access, addr, sz, value, _):
            if addr == GICD + 0xF00:
                sid = value & 0xF
                filt = (value >> 24) & 3
                tl = (value >> 16) & 0xFF
                targets = ([x for x in range(m.ncore) if x != c.id] if filt == 1 else [c.id] if filt == 2
                           else [x for x in range(m.ncore) if tl >> x & 1])
                for t in targets:
                    m.cores[t].pend.add((sid, c.id))
                    m.cores[t].idle = False
                m.sgis += 1
        uc.hook_add(UC_HOOK_MEM_WRITE, sgir, begin=GICD + 0xF00, end=GICD + 0xF03)

        # 串口 0x1DE00000（BOOT 0x50B01500 / RTOS 都用它打控制台）：+3 第 1 位 = 发送就绪（永远就绪），+4 = 发送字节
        def uart_r(uc, access, addr, sz, value, _):
            uc.mem_write(UART + 3, b'\x02')

        def uart_w(uc, access, addr, sz, value, _):
            if addr == UART + 4:
                m.uart.append(value & 0xFF)
        uc.hook_add(UC_HOOK_MEM_READ, uart_r, begin=UART, end=UART + 0xF)
        uc.hook_add(UC_HOOK_MEM_WRITE, uart_w, begin=UART + 4, end=UART + 4)

        # 系统计数器 0x1D010000（复位代码设成 40 MHz）：+8 / +0xC = 64 位计数。仿真时间 = 已执行基本块数 × 4
        def cnt_r(uc, access, addr, sz, value, _):
            v = (m.n + m.time_skip) * 4
            uc.mem_write(CNT + 8, struct.pack('<Q', v))
        uc.hook_add(UC_HOOK_MEM_READ, cnt_r, begin=CNT + 8, end=CNT + 0xF)

        def i2c_w(uc, access, addr, sz, value, _):
            off = addr - I2C_BASE
            ch, reg = off // 0x400, off % 0x400
            if ch < 3 and reg == 0xC:
                m.i2c_cmd(ch, value)
        uc.hook_add(UC_HOOK_MEM_WRITE, i2c_w, begin=I2C_BASE, end=I2C_BASE + 0xBFF)

        def mmio_r(uc, access, addr, sz, value, _):
            if not (GICD <= addr < GICC + 0x1000) and not (0x01000000 <= addr < 0x01020000) and not (UART <= addr < UART + 0x10) \
                    and not (CNT <= addr < CNT + 0x10) \
                    and not any(lo <= addr < hi for lo, hi in m.devices):
                c.last_mmio = addr & ~3

        def mmio_w(uc, access, addr, sz, value, _):
            m.written.add(addr & ~3)
        for lo, hi in ((0, 0x4FFFFFFF), (0x60000000, 0xFFFFFFFF)):
            uc.hook_add(UC_HOOK_MEM_READ, mmio_r, begin=lo, end=hi)
            uc.hook_add(UC_HOOK_MEM_WRITE, mmio_w, begin=lo, end=hi)

        def mem(uc, access, addr, sz, value, _):
            if len(m.touched) < 20:
                m.touched.append((c.id, access, hex(addr), hex(uc.reg_read(A.UC_ARM_REG_PC))))
        uc.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE | UC_HOOK_MEM_FETCH, mem, begin=APPEND_AT, end=self.rtos_end)

    # ---------- I2C 主机（0x1E003000 + 通道×0x400，3 个通道，中断 133..135）----------
    # 寄存器（从驱动 0x538678FC / 中断处理 0x53867D34 反推）：+0 数据，+4 状态码（低 5 位），+8 控制，
    # +0xC 命令：bit0 START（硬件做完自己清），bit2 中断使能，bit7 继续 / 清中断。
    # 从设备一律应答，读回的数据字节一律 0。状态码按"总线上此刻该发生的事件"给，
    # 事件由驱动当前所处的阶段决定（模式 0x553750DC[通道]、阶段 0x55039C34[通道]）：
    #   START 发出 → 1；写：地址 / 数据被应答 → 6，倒数第二段（阶段 6）→ 4；读：收到一个字节 → 8。
    I2C_CODE = {(0, 0): 1, (0, 1): 1, (1, 2): 6, (1, 6): 4, (1, 7): 6, (2, 3): 8}

    def i2c_cmd(self, ch, value):
        base = I2C_BASE + ch * 0x400
        go = False
        if value & 1:                       # START：硬件马上做完，清掉这一位
            value &= ~1
            go = True
        if value & 0x80:                    # 继续：清掉，推进一步
            value &= ~0x80
            go = True
        self.fix.append((base + 0xC, value))
        if go:
            self.i2c_go[ch] = True
        if self.i2c_go[ch] and value & 4:
            self.i2c_go[ch] = False
            mode = self.cores[0].uc.mem_read(0x553750DC + ch, 1)[0]
            phase = self.cores[0].uc.mem_read(0x55039C34 + ch, 1)[0]
            code = self.I2C_CODE.get((mode, phase))
            self.i2c_log.append((ch, mode, phase, code))
            if code is None:
                return
            self.fix.append((base + 4, code))
            self.fix.append((base + 0, 0))
            irq = 133 + ch
            tgt = self.cores[0].uc.mem_read(GICD + 0x800 + irq, 1)[0]
            core = next((i for i in range(self.ncore) if tgt >> i & 1), 0)
            self.cores[core].pend.add((irq, 0))
            self.cores[core].idle = False

    def after(self, ticks, fn):
        self.timers.append((self.ticks + max(1, ticks), fn))

    def raise_spi(self, irq):
        """外设拉一个共享中断：按 GICD 的 ITARGETSR 送到目标核（没设目标就给核 0）"""
        tgt = self.cores[0].uc.mem_read(GICD + 0x800 + irq, 1)[0]
        core = next((i for i in range(self.ncore) if tgt >> i & 1), 0)
        self.cores[core].pend.add((irq, 0))
        self.cores[core].idle = False

    def apply_fix(self):
        fix, self.fix = self.fix, []
        for a, v in fix:
            self.cores[0].uc.mem_write(a, struct.pack('<I', v & 0xFFFFFFFF))

    def release(self, c, reg, at):
        """自旋在读一个外设寄存器：没写过的设成全 1（放行"等就绪位"），写过的清零（放行"等忙位清掉"）；每次都记账"""
        old = self.u32(reg)
        new = 0 if reg in self.written else 0xFFFFFFFF
        if old == new:
            new = 0xFFFFFFFF if new == 0 else 0
        self.cores[0].uc.mem_write(reg, struct.pack('<I', new))
        if len(self.forced) < 400:
            self.forced.append((c.id, hex(at), hex(reg), hex(old), hex(new)))

    def group0(self, irq):
        """这个中断在 GIC 里是组 0、且 CPU 接口开了 FIQEn → 以 FIQ 送达"""
        if not self.u32(GICC) & 8:
            return False
        return not (self.u32(GICD + 0x80 + 4 * (irq // 32)) >> (irq % 32)) & 1

    def fiq_ready(self, c):
        return not c.uc.reg_read(A.UC_ARM_REG_CPSR) & 0x40 and any(self.group0(k[0]) for k in c.pend)

    def irq_ready(self, c):
        return not c.uc.reg_read(A.UC_ARM_REG_CPSR) & 0x80 and any(not self.group0(k[0]) for k in c.pend)

    @staticmethod
    def enter(uc, mode, ret, vec, mask=0x80):
        cpsr = uc.reg_read(A.UC_ARM_REG_CPSR)
        uc.reg_write(A.UC_ARM_REG_CPSR, (cpsr & ~0x3F) | mode | mask)
        uc.reg_write(A.UC_ARM_REG_SPSR, cpsr)
        uc.reg_write(A.UC_ARM_REG_LR, ret)
        return vec

    def slice(self, c):
        """让核 c 跑一个时间片；返回 False 表示这个核出了无法继续的错"""
        uc = c.uc
        c.stop_at = c.n + self.quantum
        c.idle = False
        c.spun = False
        while c.n < c.stop_at:
            c.svc = None
            c.irq_due = False
            c.fault = None
            try:
                uc.emu_start(c.pc | (1 if uc.reg_read(A.UC_ARM_REG_CPSR) & 0x20 else 0), 0xFFFFFFFF)   # Thumb 续跑要带最低位
                pc = uc.reg_read(A.UC_ARM_REG_PC)
            except UcError as ex:
                pc = uc.reg_read(A.UC_ARM_REG_PC)
                ins = next(md.disasm(bytes(uc.mem_read(pc, 4)), pc), None)
                prev = bytes(uc.mem_read(pc - 4, 4))
                if ins and ins.mnemonic in ('mcr', 'mrc') and ins.op_str.startswith('p15'):
                    if ins.mnemonic == 'mrc':
                        rd = ins.op_str.split(',')[2].strip()
                        names = {f'r{i}': REGS[i] for i in range(13)}
                        names.update(sb=REGS[9], sl=REGS[10], fp=REGS[11], ip=REGS[12])
                        if rd in names:
                            uc.reg_write(names[rd], 0)
                    if len(c.skipped) < 50:
                        c.skipped.append(f'{pc:#x} {ins.mnemonic} {ins.op_str}')
                    c.pc = pc + 4
                    continue
                if prev == bytes.fromhex('02f020e3') or (ins and ins.mnemonic == 'wfe'):   # wfe：让出
                    c.pc = pc if prev == bytes.fromhex('02f020e3') else pc + 4
                    c.idle = True
                    if self.fiq_ready(c) or self.irq_ready(c):
                        c.irq_due = True
                    else:
                        return True
                else:
                    c.pc = pc
                    c.error = f'{ex} @ {pc:#x}'
                    return False
            if c.svc is not None:
                c.pc = self.enter(uc, 0x13, c.svc, 0x53000008)
                continue
            if c.irq_due and self.fiq_ready(c):
                c.fiqs += 1
                c.pc = self.enter(uc, 0x11, pc + 4, 0x5300001C, 0xC0)
                continue
            if c.irq_due and self.irq_ready(c):
                c.irqs += 1
                c.pc = self.enter(uc, 0x12, pc + 4, 0x53000018)
                continue
            if c.fault:
                c.error = f'异常 {c.fault}'
                return False
            c.pc = pc
            if c.spun:
                c.spun = False
                return True
        return True

    def run(self, steps):
        why = '步数上限'
        while self.n < min(steps, getattr(self, 'halt_at', steps)):      # halt_at：调用方可以提前收工（emu_coldcall 插入的调用做完以后）
            if self.tick and self.n >= self.next_tick:
                self.cores[0].pend.add((TICK_IRQ, 0))
                self.ticks += 1
                self.next_tick = self.n + self.tick
                if self.timers:
                    due = [t for t in self.timers if t[0] <= self.ticks]
                    self.timers = [t for t in self.timers if t[0] > self.ticks]
                    for _, fn in due:
                        fn()
            all_idle = True
            for c in self.cores:
                if getattr(c, 'error', None):
                    continue
                n0 = c.n
                if not self.slice(c):
                    if c.error.startswith('停住'):
                        continue
                    why = f'核 {c.id} 出错：{c.error}'
                    return why
                if not c.idle or c.n - n0 > 50:
                    all_idle = False
            if all_idle and self.tick:
                self.ff += 1
                self.next_tick = self.n           # 都空闲：快进到下一拍
        return why

    def u32(self, a):
        return struct.unpack('<I', bytes(self.cores[0].uc.mem_read(a, 4)))[0]


def run(rtos, steps, tick, label):
    from emu_log import attach_log
    m = Machine(rtos, tick)
    log = attach_log(m)
    why = m.run(steps)
    return dict(label=label, blocks=m.n, unique_blocks=len(m.seen), digest=m.h.hexdigest()[:16], why=why,
                ticks=m.ticks, fast_forward=m.ff, sgis=m.sgis, forced=len(m.forced), forced_first=m.forced[:12], i2c=len(m.i2c_log), i2c_unknown=[x for x in m.i2c_log if x[3] is None][:8],
                cores=[dict(id=c.id, pc=hex(c.pc), blocks=c.n, svc=c.svcs, irq=c.irqs, fiq=c.fiqs, idle=c.idle,
                            skipped=c.skipped[:3]) for c in m.cores],
                append_touched=m.touched, firmware_log=[t for _, _, t in log], uart=m.uart.decode('latin-1'), _m=m)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('fw', nargs='+')
    ap.add_argument('--steps', type=int, default=5_000_000)
    ap.add_argument('--tick', type=int, default=20000)
    a = ap.parse_args()
    res = []
    for p in a.fw:
        rtos, tag = image(p)
        r = run(rtos, a.steps, a.tick, f'{Path(p).parent.name}/{Path(p).name} ({tag})')
        res.append(r)
        print({k: v for k, v in r.items() if not k.startswith('_') and k != 'firmware_log'})
        print('固件日志（最后 30 行）：')
        for t in r['firmware_log'][-30:]:
            print('   ', t)
    if len(res) > 1:
        same = all(r['digest'] == res[0]['digest'] for r in res[1:])
        print('固件日志逐行相同：', all(r['firmware_log'] == res[0]['firmware_log'] for r in res[1:]))
        print('开机路径（仿真走到的部分，三核交错顺序）逐块相同：', same)
        print('追加区被碰到：', [r['append_touched'] for r in res])


if __name__ == '__main__':
    main()
