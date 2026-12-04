"""升级包硬件解压引擎模型（0x1B030000，中断 310），给冷启动仿真用。只在内存里，不落盘、不碰相机。

从 RTOS 1.60 读出来的：
  · 升级流程（src/FwUpdate.cpp，0x5362BF70 起）把卡上整个 FWDC 文件读进内存，跳过 0x80 字节头，
    交给 0x536B5C5C → MediaDriver（0x537F9460）→ 这块硬件解压；失败报 "decode FW fail..."，
    之后核对解码长度（"decode FW size fail"）和解码后校验和（"decoded check sum error"）。
  · 驱动（0x53857E74 起）：
      +0x00 bit0 软复位（写 1，硬件做完自己清 0，驱动轮询）
      +0x04 bit0 启动（0x53857FAC 置位，0x538580A0 清掉），bit1 / bit2 模式
      +0x08 配置位；+0x18 源地址、+0x1C 源结束地址（源 + 长度，0x537F9520）、+0x20 目的地址、+0x24 目的上限（升级时为 0 = 不限）（0x53858130）
      +0x0C 中断使能（初始化写 0xF），+0x10 中断状态：驱动写 0xFFFD 这类值清掉其中一位（写 0 清）
      +0x2C 通知方式（=1 时中断里直接置事件旗 7，0x5385839C）
      完成后等事件旗 7（3 秒超时，0x53857FC8），读 +0x38 低 16 位 = 错误码（非 0 报 "decode fail...error 0x%04x"），
      +0x3C / +0x40 / +0x44（16 位）、+0x48、+0x4C、+0x30 存进结果；+0x4C 就是解码长度（0x536B5CD8 交回给调用方）。
  · 中断 310：RTOS 中断表项 0x538F92C4（0x136）→ 入口 0x5384ADCC → 0x538581C4（0x53857E90 的 0xC7 只是延时循环次数，不是中断号）。
    中断程序 0x538581C4：状态 bit1 且使能 bit1 = 正常完成；bit0 = 出错一类。
模型：启动时按 FWDC 帧格式（tools/gr3x_fw.decode，本项目独立实现）把源数据解到目的地址，写 +0x4C = 解码长度、
+0x48 = 用掉的源字节数、+0x38 = 0，置状态 bit1，拉中断 310。
【模型假设】真硬件的解码规则 = gr3x_fw.decode（原厂包和 V1 包用的帧种类都在原厂包里出现过：压缩帧 + 字面帧）；
+0x30 / +0x3C..+0x44 的含义不知道，填 0；解不开时错误码填 1。
"""
import hashlib
import struct

import gr3x_fw

BASE = 0x1B030000
IRQ = 310


class FwDecoder:
    def __init__(self, m):
        self.m = m
        self.log = []
        self.cache = {}

    def u32(self, off):
        return self.m.u32(BASE + off)

    def put(self, off, v):
        self.m.cores[0].uc.mem_write(BASE + off, struct.pack('<I', v & 0xFFFFFFFF))

    def ensure(self, a, n):
        """仿真内存是按 64 KB 页第一次访问时才补的；硬件直接读写内存，先把要碰的页补上"""
        for p in range(a & ~0xFFFF, a + n, 0x10000):
            if not self.m.mapped(p):
                self.m.share_run(p)

    def run(self):
        uc = self.m.cores[0].uc
        src, end, dst, lim = self.u32(0x18), self.u32(0x1C), self.u32(0x20), self.u32(0x24)
        n = end - src if end > src else 0
        self.ensure(src, n)
        data = bytes(uc.mem_read(src, n))
        key = hashlib.sha256(data).digest()
        if key not in self.cache:
            try:
                out, _, _, used = gr3x_fw.decode(data, lim or 1 << 30)
                self.cache[key] = (out, used, 0)
            except (ValueError, IndexError):
                self.cache[key] = (b'', 0, 1)
        out, used, err = self.cache[key]
        if out:
            self.ensure(dst, len(out))
            uc.mem_write(dst, out)
        for off in (0x30, 0x3C, 0x40, 0x44):
            self.put(off, 0)
        self.put(0x38, err)
        self.put(0x48, used)
        self.put(0x4C, len(out))
        self.put(0x10, self.u32(0x10) | 2)
        self.log.append((self.m.n, self.m.ticks, hex(src), n, hex(dst), lim, len(out), used, err))
        self.m.raise_spi(IRQ)

    def on_write(self, off, sz, value, old):
        if off == 0 and value & 1:
            self.put(0, value & ~1)                     # 软复位：立即完成
        elif off == 4 and value & 1 and not old & 1:
            self.run()
        elif off == 0x10:
            self.put(0x10, old & value)                 # 中断状态：写 0 的位清掉，写 1 不变

    def attach(self):
        m = self.m
        if not m.mapped(BASE & ~0xFFFF):
            m.share(BASE & ~0xFFFF, 0x10000)
        m.devices.append((BASE, BASE + 0x100))
        from unicorn import UC_HOOK_MEM_WRITE

        def w(uc, access, addr, sz, value, _):
            off = addr - BASE
            old = struct.unpack('<I', bytes(uc.mem_read(BASE + (off & ~3), 4)))[0]
            m.post.append((self, off, sz, value, old))
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_MEM_WRITE, w, None, begin=BASE, end=BASE + 0xFF)
