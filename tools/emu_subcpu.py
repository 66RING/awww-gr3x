"""副 CPU（机身里的 M0 单片机）模型 + 外部中断控制器（EXIU）模型，给冷启动仿真用。

接线（从 RTOS 1.60 里读出来的，见报告 4e 节）：
  握手（CpuHandshakeService，RTOS 0x5371F100）：主 CPU 输出 REQ = GPIO 脚 13，副 CPU 回 ACK = 脚 5（外部中断 0x15）。
  通信（CpuCommunication）：串口 = USIO 通道 6（0x1E700060，CSIO），DMA 资源 0xF4；
    主 CPU 输出 = 脚 12（m_portDspHsCpu），副 CPU 输入 = 脚 4（m_extIntPortCpuHsDsp，外部中断 0x14）。
  一次收发（0x5371E2E8）：配串口/DMA → 等脚 4 高 → 脚 12 拉高 → 等 DMA 完成事件（200 ms）→ 停串口 → 等脚 4 低 → 脚 12 拉低。
外部中断控制器 EXIU 在 0x1C26F000（布局同 Linux synquacer-exiu：+0 屏蔽 +4 源选择 +8 请求状态 +0xC 原始请求
+0x10 清除 +0x14 电平 +0x18 边沿 +0x1C 软件请求），通道号从 0x10 起算，GIC 中断号 = 0x46 + 通道。
"""
import struct

from unicorn import UC_HOOK_MEM_WRITE

EXIU = 0x1C26F000


class Exiu:
    def __init__(self, m):
        self.m = m
        self.log = []

    def u32(self, off):
        return self.m.u32(EXIU + off)

    def put(self, off, v):
        self.m.cores[0].uc.mem_write(EXIU + off, struct.pack('<I', v & 0xFFFFFFFF))

    def raise_line(self, ch):
        bit = 1 << (ch - 0x10)
        self.put(0x0C, self.u32(0x0C) | bit)
        masked = self.u32(0x00) & bit
        self.log.append((self.m.n, ch, bool(masked)))
        if not masked:
            self.put(0x08, self.u32(0x08) | bit)
            self.m.raise_spi(0x46 + ch)

    def on_write(self, off, sz, value, old):
        if off == 0x10:                       # 清除：写 1 的位清掉请求
            self.put(0x08, self.u32(0x08) & ~value)
            self.put(0x0C, self.u32(0x0C) & ~value)
            self.put(0x10, 0)

    def attach(self):
        m = self.m
        if not m.mapped(EXIU & ~0xFFFF):
            m.share(EXIU & ~0xFFFF, 0x10000)
        m.devices.append((EXIU, EXIU + 0x20))

        def w(uc, access, addr, sz, value, _):
            m.post.append((self, addr - EXIU, sz, value, 0))
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_MEM_WRITE, w, None, begin=EXIU, end=EXIU + 0x1F)


class SubCpu:
    """副 CPU：握手（ACK 跟随 REQ）；握手完成后逐包拉高脚 4 + 外部中断 0x14，等主 CPU 拉高脚 12 再打一帧。"""
    REQ, ACK, RDY, DSPHS = 13, 5, 4, 12

    SIO_CH, FRAME = 6, 20
    # 开机时副 CPU 主动报的 5 项启动信息（CpuStartupInformationService 等这 5 个事件位，200 ms 等不到就报
    # "cpu startup wait ... info error"）。命令字 → 消息号 → 事件位，逐个用仿真试出来的：
    #   0x58 → 5 → 开机信息(1)  0x4E → 2 → 版本(2)  0x41 → 1 → 开关(4)  0x40 → 0 → 状态(8)  0x54 → 4 → 电源来源(0x10)
    # 主 CPU 收包分发：0x5356DEC8 按命令字查表（0x55348B64）给服务对象；0x40..0x5F 归 CpuInformationService。
    # 载荷格式（0x53570478）：data[0] = 分段号，data[1..16] = 载荷；版本包载荷前 4 字节就是日志里的 "cpu fw version"。
    STARTUP = (0x58, 0x4E, 0x41, 0x40, 0x54)

    def __init__(self, m, gpio, exiu, usio=None, delay=5):
        self.m, self.gpio, self.exiu, self.usio = m, gpio, exiu, usio
        self.outbox = []                          # 要发给主 CPU 的帧（每帧 20 字节）
        self.inbox = []                           # 主 CPU 发来的帧
        self.rdy = 0
        self.delay = delay
        self.events = []
        self.req_seen = False
        gpio.inputs[self.ACK] = (0x0C, self.ACK, lambda g: g.level(0x0C, self.REQ))
        gpio.inputs[self.RDY] = (0x0C, self.RDY, lambda g: self.rdy)
        gpio.listeners.append(self.on_pin)

    def on_pin(self, off, old, new):
        if off != 0x0C:
            return
        for pin in (self.REQ, self.DSPHS):
            a, b = old >> pin & 1, new >> pin & 1
            if a != b:
                self.events.append((self.m.n, self.m.ticks, f'脚{pin}', b))
        if not (old >> self.DSPHS & 1) and (new >> self.DSPHS & 1) and self.rdy:
            self.m.after(1, self.clock_frame)         # 主 CPU 准备好了（脚 12 高）：下一拍打一帧
        if (old >> self.DSPHS & 1) and not (new >> self.DSPHS & 1) and self.outbox and not self.rdy:
            self.m.after(self.delay, self.request)    # 主 CPU 收完一包（脚 12 落下）：还有要发的就再要一次
        if (old >> self.REQ & 1) and not (new >> self.REQ & 1) and not self.req_seen:
            self.req_seen = True                  # 握手完成（REQ 高 → 低）
            self.m.after(self.delay, self.request)

    @staticmethod
    def packet(cmd, payload=b'', seg=0):
        """副 CPU → 主 CPU 的 20 字节帧：命令、分段号、16 字节载荷、和校验（前 19 字节之和的低 8 位）"""
        body = bytes([cmd, seg]) + bytes(payload).ljust(17, b'\0')[:17]
        return body + bytes([sum(body) & 0xFF])

    def startup(self, version=(1, 0, 0, 0), power=None):
        """开机 5 包。版本值真机未知，默认 01.00.00.00（假设）。
        电源包（0x54）：载荷第 0 字节 = 电源选择、第 2 字节低 4 位 = 电池电量等级（用可辨认字节做探针试出来的：
        读回 FwUpdate 电源检查 0x53628404 里的两个值；解析走字段表 0x53D1D308）。升级前检查要求电源选择 = 1（机身电池）
        且电量 3 或 4，或电源选择 3..5；0 = 未知 → "update battery NG! unkown power selection"。
        power = (电源选择, 电量) 或 None（全填 0，和以前的仿真一致）。其余包载荷未解，全填 0（假设）"""
        def pay(c):
            if c == 0x4E:
                return bytes(version)
            if c == 0x54 and power:
                return bytes([power[0], 0, power[1] & 0xF])
            return b''
        self.outbox += [self.packet(c, pay(c)) for c in self.STARTUP]

    def clock_frame(self):
        data = self.outbox.pop(0) if self.outbox else bytes(self.FRAME)
        got = self.usio.frame(self.SIO_CH, data)
        self.inbox.append(got)
        self.events.append((self.m.n, self.m.ticks, f'副CPU 打一帧 发{data.hex()} 收{got.hex()}', 0))
        self.rdy = 0                                 # 传完：脚 4 拉低

    def request(self):
        self.rdy = 1
        self.events.append((self.m.n, self.m.ticks, '副CPU 拉高脚4 + 外部中断0x14', 1))
        self.exiu.raise_line(0x14)
