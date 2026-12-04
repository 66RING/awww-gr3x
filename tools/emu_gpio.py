"""GPIO 数据寄存器模型（0x1D022000 起），给冷启动仿真用。

RTOS 的 GPIO 驱动（写脚 0x5385BD00、读脚 0x5385C914）对数据寄存器用“高 16 位是写使能”的写法：
写 0x20002000 = 只改 bit13、改成 1；写 0x10000000 = 只改 bit12、改成 0。普通内存会把别的脚一起冲掉，所以要建模。
实测的脚位（从冷启动仿真里抓的，脚号 → 寄存器偏移、位）：5/12/13/14/15 → +0x0C 的 bit5/12/13/14/15；24/25 → +0x10 的 bit8/9；
54/55 → +0x1C；96..100 → +0x28；111 → +0x2C；125..127 → +0x30。
输入脚的电平由 inputs 给：{脚号: (偏移, 位, 函数(gpio) -> 0/1)}。
"""
import struct

from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE

GPIO_BASE = 0x1D022000
DATA_END = 0x40                       # 0x00..0x3F 是数据寄存器（带写使能）；0x100 以上的方向/功能寄存器按普通内存


class Gpio:
    def __init__(self, m, inputs=None):
        self.m = m
        self.base = GPIO_BASE
        self.inputs = inputs or {}
        self.log = []                 # (块号, 偏移, 写入值, 写后值)：只记数据寄存器
        self.listeners = []           # 输出脚变化时通知外设模型：fn(偏移, 旧值, 新值)

    def u32(self, off):
        return self.m.u32(self.base + off)

    def level(self, off, bit):
        return (self.u32(off) >> bit) & 1

    def on_write(self, off, sz, value, old):
        if off >= DATA_END or sz != 4:
            return
        mask = value >> 16
        new = (old & 0xFFFF & ~mask) | (value & mask) if mask else value & 0xFFFF
        for c in self.m.cores[:1]:
            c.uc.mem_write(self.base + off, struct.pack('<I', new))
        self.log.append((self.m.n, off, value, new))
        if new != old & 0xFFFF:
            for fn in self.listeners:
                fn(off, old & 0xFFFF, new)

    def attach(self):
        m = self.m
        lo, hi = self.base, self.base + DATA_END
        m.devices.append((lo, hi))

        def r(uc, access, addr, sz, value, _):
            off = (addr - lo) & ~3
            ins = [(b, f) for o, b, f in self.inputs.values() if o == off]
            if not ins:
                return
            v = self.u32(off)
            for b, f in ins:
                v = (v & ~(1 << b)) | ((f(self) & 1) << b)
            uc.mem_write(lo + off, struct.pack('<I', v))

        def w(uc, access, addr, sz, value, _):
            off = addr - lo
            old = struct.unpack('<I', bytes(uc.mem_read(lo + (off & ~3), 4)))[0]
            m.post.append((self, off, sz, value, old))
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_MEM_READ, r, None, begin=lo, end=hi - 1)
            c.uc.hook_add(UC_HOOK_MEM_WRITE, w, None, begin=lo, end=hi - 1)
