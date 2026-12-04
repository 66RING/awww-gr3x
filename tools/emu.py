"""GR IIIx 1.60 RTOS 的函数级仿真（unicorn）。

做法和 gr3-film-mods 的验证脚本一样：不跑整机开机，只把 RTOS 装进内存，把 .data 复制到
RAM、清零 BSS，然后单独调用某个函数，看它读写了什么、调用了谁、返回什么。

- RTOS 装在 0x53000000（固件里的装载地址）。
- .data 从 ROM 0x5407B540 复制到 RAM 0x55000000（长 0x3A080），BSS 0x5503A100..0x55804374 清零
  （这几个数都从 RTOS +0x450 读出并核对）。
- 堆：0x60000000 起的简单递增分配，operator new / malloc 都走这里。
- 栈：0x70000000 起 1MB。
- 返回哨兵：0x7FFF0000。被调函数 bx lr 回到这里就停止。
- 没映射的地址：默认报错停下并打印（不会悄悄往下跑），可以按需映射。
"""
import struct
import sys
from pathlib import Path

from unicorn import (Uc, UcError, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE, UC_HOOK_MEM_UNMAPPED,
                     UC_PROT_ALL)
from unicorn import arm_const as A

LAB = Path(__file__).resolve().parents[1]
RTOS = LAB / 'work/v1.60/sections/05_RTOS.bin'

BASE = 0x53000000
DATA_ROM, DATA_RAM, DATA_LEN = 0x5407B540, 0x55000000, 0x3A080
BSS0, BSS1 = 0x5503A100, 0x55804374
HEAP, HEAP_LEN = 0x60000000, 0x08000000   # 到 0x68000000 为止（那里装 ICONBIN）
STACK, STACK_LEN = 0x70000000, 0x00100000
SENTINEL = 0x7FFF0000

# 已知的原厂函数（地址来自本地反汇编和 GR III 2.10 公开笔记，两者同址）
ASSERT = 0x536B93D0        # assert(cond, expr, file, line, module)，cond==0 时报错
ASSERT2 = 0x536B9F1C       # 另一种断言/日志（OnOperationSwitchMessage 里用）
OP_NEW = 0x536AF2A8        # operator new(size)
OP_NEW_ARR = 0x536AF31C    # operator new[](size)（std::vector 扩容用）
OP_DELETE = (0x536AF2E4, 0x536AF358)  # operator delete / delete[]：仿真里不回收
STACK_FAIL = 0x53820074    # 栈保护失败
# src/Mutex.cpp 里的四个函数（加锁 / 解锁等）。仿真是单线程，直接返回 0（成功）。
MUTEX = (0x536AE72C, 0x536AE880, 0x536AEE08, 0x536AEF10)


def align(x, a=0x1000):
    return (x + a - 1) & ~(a - 1)


class Emu:
    def __init__(self, trace_calls=False, verbose=True, auto_map=False, cpu=None, fast=False):
        # cpu：默认 Cortex-A9；出图调色代码里有 udiv（A9 的 unicorn 模型不认），那边传 UC_CPU_ARM_CORTEX_A15 / A7
        # fast：不挂全局逐条指令钩子，只在桩函数地址上挂（跑图像处理这种几千万条指令的代码时用；返回靠 emu_start 的终点）
        self.rtos = RTOS.read_bytes()
        info = struct.unpack_from('<4I', self.rtos, 0x450)
        assert info == (DATA_ROM, DATA_RAM, DATA_LEN, BSS0), [hex(x) for x in info]
        self.uc = uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        try:
            uc.ctl_set_cpu_model(cpu if cpu is not None else A.UC_CPU_ARM_CORTEX_A9)
        except Exception:
            pass
        uc.mem_map(BASE, align(len(self.rtos)), UC_PROT_ALL)
        uc.mem_write(BASE, self.rtos)
        uc.mem_map(DATA_RAM, align(BSS1 - DATA_RAM), UC_PROT_ALL)
        uc.mem_write(DATA_RAM, self.rtos[DATA_ROM - BASE:DATA_ROM - BASE + DATA_LEN])
        uc.mem_map(HEAP, HEAP_LEN, UC_PROT_ALL)
        uc.mem_map(STACK, STACK_LEN, UC_PROT_ALL)
        uc.mem_map(SENTINEL, 0x1000, UC_PROT_ALL)
        uc.mem_write(SENTINEL, struct.pack('<I', 0xE1200070))  # bkpt，正常不会执行到
        self.heap = HEAP
        self.verbose = verbose
        self.stubs = {}
        self.calls = []
        self.asserts = []
        self.trace_calls = trace_calls
        self.extra = []
        self.auto_map = auto_map      # True：碰到没映射的数据地址就映射一页零页并记下来（只用于摸路径）
        self.auto_pages = []
        self.blocks = []
        self.fast = fast
        self._hooked = set()
        self._enable_vfp()
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, self._unmapped)
        if not fast:
            uc.hook_add(UC_HOOK_CODE, self._code)
        if trace_calls:
            from unicorn import UC_HOOK_BLOCK
            uc.hook_add(UC_HOOK_BLOCK, lambda uc, a, s, _: self.blocks.append(a))
        self.stub(ASSERT, self._assert)
        self.stub(ASSERT2, self._assert2)
        self.stub(OP_NEW, lambda e: e.alloc(e.r(0)))
        self.stub(OP_NEW_ARR, lambda e: e.alloc(e.r(0)))
        for a in OP_DELETE:
            self.stub(a, lambda e: 0)
        self.stub(STACK_FAIL, self._stack_fail)
        for a in MUTEX:
            self.stub(a, lambda e: 0)

    # ---------- 基础 ----------
    def _enable_vfp(self):
        uc = self.uc
        try:
            uc.reg_write(A.UC_ARM_REG_C1_C0_2, uc.reg_read(A.UC_ARM_REG_C1_C0_2) | (0xF << 20))
            uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
        except Exception:
            pass

    def r(self, n):
        return self.uc.reg_read(getattr(A, f'UC_ARM_REG_R{n}'))

    def set_r(self, n, v):
        self.uc.reg_write(getattr(A, f'UC_ARM_REG_R{n}'), v & 0xFFFFFFFF)

    def u32(self, a):
        return struct.unpack('<I', self.uc.mem_read(a, 4))[0]

    def u16(self, a):
        return struct.unpack('<H', self.uc.mem_read(a, 2))[0]

    def w32(self, a, v):
        self.uc.mem_write(a, struct.pack('<I', v & 0xFFFFFFFF))

    def cstr(self, a, n=200):
        if not a:
            return ''
        try:
            b = bytes(self.uc.mem_read(a, n))
        except UcError:
            return f'<{a:#x}>'
        return b.split(b'\0')[0].decode('latin1')

    def alloc(self, size, align_to=16):
        self.heap = (self.heap + align_to - 1) & ~(align_to - 1)
        a = self.heap
        self.heap += max(size, 4)
        assert self.heap < HEAP + HEAP_LEN, '仿真堆用完了'
        self.uc.mem_write(a, b'\0' * max(size, 4))
        return a

    def map(self, addr, size):
        a0 = addr & ~0xFFF
        self.uc.mem_map(a0, align(addr + size - a0), UC_PROT_ALL)
        self.extra.append((a0, align(addr + size - a0)))

    # ---------- 桩函数 ----------
    def stub(self, addr, fn):
        """fn(emu) 的返回值写进 r0（None 表示不改），然后直接返回调用者。"""
        self.stubs[addr] = fn
        if self.fast and addr not in self._hooked:
            self._hooked.add(addr)
            self.uc.hook_add(UC_HOOK_CODE, self._code, begin=addr, end=addr)

    def _assert(self, e):
        if e.r(0) == 0:
            msg = (e.cstr(e.r(1)), e.cstr(e.r(2)), e.r(3))
            e.asserts.append(msg)
            if e.verbose:
                print('  [断言失败]', msg)
        return None

    def _assert2(self, e):
        if e.r(0) == 0:
            sp = e.uc.reg_read(A.UC_ARM_REG_SP)
            msg = (e.cstr(e.r(1)), e.cstr(e.r(2)), e.r(3), e.cstr(e.u32(sp)), e.cstr(e.u32(sp + 4)), e.u32(sp + 8))
            e.asserts.append(msg)
            if e.verbose:
                print('  [断言/日志]', msg)
        return None

    def _stack_fail(self, e):
        raise RuntimeError('栈保护检查失败')

    # ---------- 钩子 ----------
    def _code(self, uc, addr, size, _):
        fn = self.stubs.get(addr)
        if fn is not None:
            lr = uc.reg_read(A.UC_ARM_REG_LR)
            self.calls.append((addr, lr, 'stub'))
            ret = fn(self)
            if ret is not None:
                self.set_r(0, ret)
            uc.reg_write(A.UC_ARM_REG_PC, lr)
            return
        if addr == SENTINEL:
            uc.emu_stop()
            return

    def _unmapped(self, uc, access, addr, size, value, _):
        pc = uc.reg_read(A.UC_ARM_REG_PC)
        kind = {19: '读', 20: '写', 21: '取指'}.get(access, access)
        self.fault = (kind, addr, pc)
        if self.auto_map and access in (19, 20):
            page = addr & ~0xFFF
            uc.mem_map(page, 0x1000, UC_PROT_ALL)
            self.auto_pages.append((page, kind, pc))
            return True
        if self.verbose:
            print(f'  [未映射{kind}] 地址 {addr:#x}  pc={pc:#x}')
        return False

    # ---------- 调用 ----------
    def call(self, addr, *args, stack_args=(), limit=5_000_000):
        uc = self.uc
        sp = STACK + STACK_LEN - 0x100 - 4 * len(stack_args)
        sp &= ~7
        for i, v in enumerate(stack_args):
            self.w32(sp + 4 * i, v)
        for i, v in enumerate(args[:4]):
            self.set_r(i, v)
        assert len(args) <= 4, '多于 4 个参数请用 stack_args'
        uc.reg_write(A.UC_ARM_REG_SP, sp)
        uc.reg_write(A.UC_ARM_REG_LR, SENTINEL)
        self.fault = None
        try:
            uc.emu_start(addr, SENTINEL, count=limit)
        except UcError as ex:
            raise RuntimeError(f'仿真出错：{ex}；最后的异常访问 {self.fault}；pc={uc.reg_read(A.UC_ARM_REG_PC):#x}')
        pc = uc.reg_read(A.UC_ARM_REG_PC)
        if pc != SENTINEL:
            raise RuntimeError(f'没有正常返回：pc={pc:#x}（可能超过指令数上限 {limit}）')
        return self.r(0)


if __name__ == '__main__':
    e = Emu()
    # 自检：memcpy 0x5313FD80(dst, src, n)
    src = e.alloc(64); dst = e.alloc(64)
    e.uc.mem_write(src, bytes(range(64)))
    e.call(0x5313FD80, dst, src, 64)
    assert bytes(e.uc.mem_read(dst, 64)) == bytes(range(64))
    print('memcpy 自检 OK')
