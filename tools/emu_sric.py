"""SRIC（防抖控制芯片，日志里叫 SAMBA-Z）引导模型，给冷启动仿真用。

从 RTOS 1.60 读出来的：
  · 开机时 SricBootService（0x53579848）把固件包里的 SRIC 段下载进这颗芯片；失败就报
    "SAMBA-Z BOOT NG!!"，再发 EVT_SYSTEM_SRIC_BOOT_STATUS(1)，系统控制（0x53838994）收到后直接复位。
  · 走的是 USIO 通道 6（和副 CPU 同一个串口，这时配成主机模式），全双工：主 CPU 每写一个字节同时读回一个字节。
    每个字节之前主 CPU 还要等一根“忙”线为低（模型里一直为低）。片选线没认出来（0x1D021058 bit12 在别处也翻转，不是它），
    所以分包用收发函数的入口：0x5371C998（命令交换，5 字节）、0x5371CAD0（另一种收发）。
  · 命令包 5 字节（0x53578BB8 判应答）：[0] 命令字、[1..3] 参数、[4] 校验类字节；
    应答同样 5 字节：[0] 起始码 = 0x20，[1] 回显命令字，[2..3] 数据，[4] 应答码（命令字高两位都是 1 时必须是 0）。
  · 下载：固件包 SRIC 段头 = 3 个 32 位长度（37076, 4096, 4096），三个区在段内 +0x400 / +0xA000 / +0xB000，
    整区数据走一次 0x5371CAD0 发出去（没有命令头）。之后主 CPU 用命令 0x66 / 0x67 读回芯片算的校验和
    （0x53579120 / 0x535791A8），和自己算的（0x535796B0：按大端 32 位字求和，取低 32 位）比；
    0x66 回低 16 位（应答 [2] = 最低字节，[3] = 次低字节），0x67 回高 16 位（同样低字节在前）。
    核对：段头 +0xC 存的 0xD711C923 就是第 0 区按这个算法的结果。
  · 引导完成后的握手（SricHandshakeService，0x5371D954）和副 CPU 握手同一个模式：REQ 高 → 等 ACK 高（200 ms，
    超时报 "SAMBA-Z HS NG!! error = 1"）→ REQ 低 → 等 ACK 低。REQ = GPIO 脚 10，ACK = 脚 2（都在 0x1D02200C）。
    通信时同一对线另有用处：脚 10 拉低 = 开始一次收发、拉高 = 结束；每个字节之前等脚 2 为低（“忙”线）。
    模型里脚 2 跟随脚 10，两种用法都满足。
【模型假设】只实现“应答都成功”，不真的执行下载进来的固件；除校验和外数据字节回 0。
"""
from unicorn import UC_HOOK_CODE

SIO_CH = 6
REQ, ACK = 10, 2                                      # GPIO 脚（0x1D02200C 的 bit10 / bit2）
XFER = {0x5371C998: 'cmd', 0x5371CAD0: 'xfer'}       # SricCommunication 的两个收发函数（RTOS 1.60）


class Sric:
    def __init__(self, m):
        self.m = m
        self.cur = []                 # 当前这一包主 CPU 发出的字节
        self.packets = []             # (块号, 发出的字节, 回的字节)
        self.rsp = []
        self.kind = None
        self.last = b''               # 最近一次整区下载的数据

    @staticmethod
    def checksum(data):
        t = 0
        for i, x in enumerate(data):
            t += x << (24 - 8 * (i % 4))
        return t & 0xFFFFFFFF

    def start(self, kind):
        if self.cur:
            self.packets.append((self.m.n, self.kind, bytes(self.cur), bytes(self.rsp)))
            if self.kind == 'xfer':
                self.last = bytes(self.cur)
        self.cur, self.rsp, self.kind = [], [], kind

    def byte(self, tx):
        i = len(self.cur)
        self.cur.append(tx)
        if i == 0:
            rx = 0x20
        elif i == 1:
            rx = self.cur[0]
        elif i in (2, 3) and self.kind == 'cmd' and self.cur[0] in (0x66, 0x67):
            ck = self.checksum(self.last)
            rx = ck >> (8 * (i - 2) + (16 if self.cur[0] == 0x67 else 0)) & 0xFF
        else:
            rx = 0
        self.rsp.append(rx)
        return rx

    def wire(self, gpio):
        gpio.inputs[ACK] = (0x0C, ACK, lambda g: g.level(0x0C, REQ))

    def attach(self):
        m = self.m

        for c in m.cores:
            for a, kind in XFER.items():
                c.uc.hook_add(UC_HOOK_CODE, lambda uc, addr, sz, k: self.start(k), kind, begin=a, end=a)
