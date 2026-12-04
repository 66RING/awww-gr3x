"""Milbeaut HDMAC 模型（RTOS src/Hdmac0.cpp / Hdmac1.cpp，底层驱动 0x53866950 配置、0x53866C4C 启动、0x53866F6C 中断），给冷启动仿真用。

寄存器（同 Fujitsu/Socionext HDMAC）：基址 +0 DMACR（全局），通道 n 在 +0x10×(n+1)：
  DMACA：bit31 EB 启动、bit30 PB 暂停、bit29 ST 软件触发、28..24 IS 请求源、23..20 BT、19..16 BC 块数-1、15..0 TC 次数-1
  DMACB：31..30 TT、29..28 MS、27..26 TW 宽度（0 字节 1 半字 2 字）、25 FS 源地址固定、24 FD 目的地址固定、
         20 EI 出错中断、19 CI 完成中断、18..16 SS 停止状态（5 = 正常结束；中断程序读它，=5 走成功）
  +8 源地址，+0xC 目的地址
HDMAC0 = 0x1E100000（中断 156..163），HDMAC1 = 0x1E110000（中断 164..171），从 RTOS 中断表读出。
模型：
  - 启动（写 DMACA，EB=1）后到下一块再处理（等源/目的地址都写好）。
  - 源是某个 USIO 通道的 DR（外设 → 内存，接收）：登记成那个串口通道的接收去向，等对方打帧时由 emu_usio 交过来。
  - 目的是 USIO 的 DR（内存 → 外设，发送）：把数据放进那个通道的发送 FIFO，当场结束。
  - 其余（内存 → 内存）：当场搬完。
  结束时 SS = 5、清 EB；DMACB 开了 CI 就拉这个通道的中断。
"""
import struct

from unicorn import UC_HOOK_MEM_WRITE

from emu_usio import USIO_BASE, DR

HDMAC = {0: (0x1E100000, 156), 1: (0x1E110000, 164)}


class Hdmac:
    def __init__(self, m, unit, usio=None):
        self.m = m
        self.base, self.irq0 = HDMAC[unit]
        self.unit = unit
        self.usio = usio
        self.sinks = {}               # 串口通道 → (DMA 通道, 目的地址, 字节数)
        self.log = []

    def u32(self, off):
        return self.m.u32(self.base + off)

    def put(self, off, v):
        self.m.cores[0].uc.mem_write(self.base + off, struct.pack('<I', v & 0xFFFFFFFF))

    def nbytes(self, ch):
        a, b = self.u32(0x10 * (ch + 1)), self.u32(0x10 * (ch + 1) + 4)
        width = 1 << ((b >> 26) & 3)
        return ((a & 0xFFFF) + 1) * (((a >> 16) & 0xF) + 1) * width

    @staticmethod
    def usio_ch(addr):
        off = addr - USIO_BASE
        if 0 <= off < 0x100 and off % 0x10 == DR:
            return off // 0x10
        return None

    def finish(self, ch, status=5):
        o = 0x10 * (ch + 1)
        self.put(o, self.u32(o) & ~(1 << 31))
        b = self.u32(o + 4)
        self.put(o + 4, (b & ~(7 << 16)) | (status << 16))
        self.log.append((self.m.n, ch, 'end', status))
        if b & (1 << 19):
            self.m.raise_spi(self.irq0 + ch)

    def start(self, ch):
        o = 0x10 * (ch + 1)
        src, dst, n = self.u32(o + 8), self.u32(o + 0xC), self.nbytes(ch)
        self.log.append((self.m.n, ch, 'start', hex(src), hex(dst), n))
        uc = self.m.cores[0].uc
        rx = self.usio_ch(src)
        tx = self.usio_ch(dst)
        if rx is not None:
            self.sinks[rx] = (ch, dst, n)
        elif tx is not None and self.usio:
            self.usio.txq.setdefault(tx, []).extend(bytes(uc.mem_read(src, n)))
            self.finish(ch)
        else:
            uc.mem_write(dst, bytes(uc.mem_read(src, n)))
            self.finish(ch)

    def deliver(self, sio_ch, data):
        """串口收到对方的一帧：有 DMA 在等就写进 DMA 的目的缓冲区，返回剩下没被 DMA 收走的字节"""
        if sio_ch not in self.sinks:
            return data
        ch, dst, n = self.sinks.pop(sio_ch)
        self.m.cores[0].uc.mem_write(dst, bytes(data[:n]))
        self.finish(ch)
        return data[n:]

    def on_write(self, off, sz, value, old):
        if off >= 0x10 and off % 0x10 == 0 and value & (1 << 31) and not old & (1 << 31):
            self.start(off // 0x10 - 1)

    def attach(self):
        m = self.m
        if not m.mapped(self.base & ~0xFFFF):
            m.share(self.base & ~0xFFFF, 0x10000)
        m.devices.append((self.base, self.base + 0x90))

        def w(uc, access, addr, sz, value, _):
            off = addr - self.base
            old = struct.unpack('<I', bytes(uc.mem_read(self.base + (off & ~3), 4)))[0]
            m.post.append((self, off, sz, value, old))
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_MEM_WRITE, w, None, begin=self.base, end=self.base + 0x8F)
