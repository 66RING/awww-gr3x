"""Milbeaut USIO（多功能串口）模型，CSIO 同步主机模式（SMR = 0x42），给冷启动仿真用。

寄存器按通道排，基址 0x1E700000 + 通道 × 0x10（布局同 Linux 的 milbeaut_usio 驱动）：
  +0 SMR  +1 SCR  +2 ESCR  +3 SSR  +4 DR（16 位）  +6 BGR  +0xC FCR  +0xE FBYTE
SSR：bit0 TBI（发送空闲） bit1 TDRE（发送寄存器空） bit2 RDRF（收到数据）
固件的轮询收发（RTOS Sio.cpp，0x537E6E60）：等 TDRE → 写 DR → 等 RDRF → 读 DR。CSIO 是全双工，
主机每发一个字节，从机同时回一个字节，所以模型在写 DR 时就向从机要回复字节，置 RDRF。
从机（副 CPU）的行为由 slave(ch, tx_byte) -> rx_byte 决定，见 emu_subcpu.py。

从机模式（SCR bit6 MS = 1，主 CPU 当 SPI 从机，时钟由对方出；副 CPU 通信用通道 6）：
  主 CPU 写 DR 的字节进发送 FIFO；对方打一帧时调用 frame(ch, rx_bytes)：发送 FIFO 里的字节交给对方，
  对方的字节进接收 FIFO，置 RDRF，FBYTE 两个字节都填成接收 FIFO 里的字节数（假设：发送 FIFO 此时已空），
  SCR 开了接收中断（RIE，bit4）就拉接收中断：通道 n = GIC 172 + n。核对过：通道 6 = 178，其入口给中断任务发事件 0x91，
  CpuCommunication 的回调（0x5371DDE4）只认 0x91 + 标志 8（收到数据）；180 + n 那组是发送。
"""
from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE

USIO_BASE = 0x1E700000
SCR, SSR, DR, FBYTE = 1, 3, 4, 0xE
TBI, TDRE, RDRF = 1, 2, 4
MS, RIE = 0x40, 0x10
RX_IRQ = {ch: 172 + ch for ch in range(7)}


class Usio:
    def __init__(self, m, slave, nch=8):
        self.m = m
        self.slave = slave
        self.rx = {}                    # 通道 → 待读的回复字节（主机模式）
        self.rxq = {}                   # 通道 → 接收 FIFO（从机模式）
        self.txq = {}                   # 通道 → 发送 FIFO（从机模式）
        self.frames = []                # (块号, 通道, 主 CPU 发出的字节, 对方发来的字节)
        self.dma = []                   # 挂着的 DMA 控制器（emu_hdmac.Hdmac）：接收数据先交给它们
        self.log = []                   # (块号, 通道, 发出的字节, 回来的字节)
        self.nch = nch

    def reg(self, ch, off, n=1):
        a = USIO_BASE + ch * 0x10 + off
        return int.from_bytes(bytes(self.m.cores[0].uc.mem_read(a, n)), 'little')

    def frame(self, ch, data):
        """对方（时钟主机）打一帧：交换发送 FIFO 和 data"""
        out = bytes(self.txq.get(ch, []))
        self.txq[ch] = []
        rest = bytes(data)
        for d in self.dma:
            rest = d.deliver(ch, rest)
        self.rxq.setdefault(ch, []).extend(rest)
        self.frames.append((self.m.n, ch, out, bytes(data)))
        if self.reg(ch, SCR) & RIE and ch in RX_IRQ:
            self.m.raise_spi(RX_IRQ[ch])
        return out

    def attach(self):
        m = self.m
        lo, hi = USIO_BASE, USIO_BASE + 0x10 * self.nch
        if not m.mapped(lo & ~0xFFFF):
            m.share(lo & ~0xFFFF, 0x10000)
        m.devices.append((lo, hi))

        def r(uc, access, addr, sz, value, _):
            ch, off = divmod(addr - lo, 0x10)
            slave = self.reg(ch, SCR) & MS
            q = self.rxq.get(ch, [])
            if off == SSR:
                v = uc.mem_read(addr, 1)[0] & ~(TBI | TDRE | RDRF)
                v |= TBI | TDRE | (RDRF if (q if slave else ch in self.rx) else 0)
                uc.mem_write(addr, bytes([v]))
            elif off == DR:
                b = (q.pop(0) if q else 0) if slave else self.rx.pop(ch, 0)
                uc.mem_write(lo + ch * 0x10 + DR, bytes([b, 0]))
            elif off in (FBYTE, FBYTE + 1) and slave:
                uc.mem_write(lo + ch * 0x10 + FBYTE, bytes([len(q), len(q)]))

        def w(uc, access, addr, sz, value, _):
            ch, off = divmod(addr - lo, 0x10)
            # 初始化时（0x53862980）先把 SCR 清 0 再把 DR 写 0，那不是一次传输；真正发送时 SCR 不为 0
            scr = uc.mem_read(lo + ch * 0x10 + SCR, 1)[0]
            if off == DR and scr & MS:                  # 从机：进发送 FIFO，等对方来取
                self.txq.setdefault(ch, []).append(value & 0xFF)
            elif off == DR and scr:
                tx = value & 0xFF
                rx = self.slave(ch, tx) & 0xFF
                self.rx[ch] = rx
                self.log.append((m.n, ch, tx, rx))
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_MEM_READ, r, None, begin=lo, end=hi - 1)
            c.uc.hook_add(UC_HOOK_MEM_WRITE, w, None, begin=lo, end=hi - 1)
