"""SDHCI 主机控制器 + eMMC 存储芯片模型（给多核仿真 tools/emu_smp.py 用）。

控制器按 SD Host Controller 规范 3.00 的标准寄存器做：
  0x00 SDMA 地址 / 参数 2，0x04 块大小 / 块数，0x08 参数，0x0C 传输模式 / 命令（写命令寄存器即发命令），
  0x10..0x1C 响应，0x20 数据口（PIO），0x24 当前状态，0x28 主机控制 1，0x2C 时钟 / 超时 / 软复位，
  0x30 正常 / 错误中断状态（写 1 清），0x34 / 0x38 中断状态使能 / 信号使能，0x3C 主机控制 2，
  0x40 能力，0x58 ADMA 描述符地址，0xFC 控制器版本（3.00）。
数据传输支持 PIO、SDMA、ADMA2（32 位描述符）。中断：状态位和信号使能有交集时，给 GIC 挂对应中断号。

eMMC 芯片按 JEDEC eMMC 5.1 的命令做：CMD0/1/2/3/6/7/8/9/12/13/16/17/18/21/23/24/25，
分区：用户区 + 引导分区 1 / 2（EXT_CSD[179] 的低 3 位选择）。存储是稀疏的（按扇区存，没写过的读 0）。
这是模型，不是真机：时序一律立即完成，从不出错；EXT_CSD 只填了驱动会用到的字段。
"""
import struct

SECTOR = 512
# JEDEC eMMC / SD 规范里的调谐图样（CMD21 / CMD19 读回的数据块；4 位和 BOOT 0x50B0535C 的表逐字节相同）
TUNING_4BIT = bytes.fromhex(
    'ff0fff00ffccc3ccc33cccfffefffeefffdfffddfffbfffbbfff7fff77f7bdef'
    'fff0fff00ffccc3ccc33cccfffefffeefffdfffddfffbfffbbfff7fff77f7bde')
TUNING_8BIT = bytes.fromhex(
    'ffff00ffffff0000ffffcccccc33cccccc3333ccccccffffffeeffffffeeeeff'
    'ffffddffffffddddffffffbbffffffbbbbffffff77ffffff7777ff77bbddeeff'
    'ffffff00ffffff0000ffffcccccc33cccccc3333ccccccffffffeeffffffeeee'
    'ffffffddffffffddddffffffbbffffffbbbbffffff77ffffff7777ff77bbddee')


class EmmcCard:
    def __init__(self, user_sectors, boot_size=4 << 20):
        self.parts = {0: {}, 1: {}, 2: {}}           # 0 用户区，1/2 引导分区
        self.user_sectors = user_sectors
        self.boot_sectors = boot_size // SECTOR
        self.state = 'idle'
        self.rca = 0
        self.blocklen = SECTOR
        self.blkcnt = 0
        self.log = []
        ext = bytearray(512)
        ext[160] = 0x07                              # PARTITION_SUPPORT
        ext[175] = 1                                 # ERASE_GROUP_DEF
        ext[179] = 0                                 # PARTITION_CONFIG（访问分区在低 3 位）
        ext[183] = 0                                 # BUS_WIDTH
        ext[185] = 0                                 # HS_TIMING
        ext[192] = 8                                 # EXT_CSD_REV = 5.1
        ext[194] = 2                                 # CSD_STRUCTURE
        ext[196] = 0x57                              # DEVICE_TYPE：HS26/52/DDR/HS200
        struct.pack_into('<I', ext, 212, user_sectors)   # SEC_COUNT
        ext[221] = 1
        ext[224] = 1
        ext[226] = boot_size // (128 << 10)          # BOOT_SIZE_MULT（128 KB 为单位）
        ext[228] = 0x7
        ext[504] = 1
        self.ext = ext

    # ---------- 存储 ----------
    def part(self):
        return self.ext[179] & 7

    def read(self, lba, n=1, part=None):
        p = self.parts[self.part() if part is None else part]
        return b''.join(p.get(lba + i, bytes(SECTOR)) for i in range(n))

    def write(self, lba, data, part=None):
        p = self.parts[self.part() if part is None else part]
        for i in range(0, len(data), SECTOR):
            blk = data[i:i + SECTOR].ljust(SECTOR, b'\0')
            p[lba + i // SECTOR] = bytes(blk)

    def load(self, part, lba, data):
        self.write(lba, data, part)

    # ---------- 命令 ----------
    def status(self):
        st = {'idle': 0, 'ready': 1, 'ident': 2, 'stby': 3, 'tran': 4, 'data': 5, 'rcv': 6, 'prg': 7}[self.state]
        return (st << 9) | (1 << 8)                  # 当前状态 + READY_FOR_DATA

    def cid(self):
        return bytes.fromhex('fe014e4d4d4330384731000123456789') # 制造商等字段随意，CRC 位不校验

    def csd(self):
        return bytes.fromhex('d02701320f5903ffffffffef92404000')

    def command(self, idx, arg):
        """返回 (响应, 读数据 or None, 写数据期望字节数 or 0)。响应：int（48 位）或 bytes（136 位）"""
        self.log.append((idx, arg))
        if idx == 0:
            self.state = 'idle'
            return 0, None, 0
        if idx == 1:
            self.state = 'ready'
            return 0xC0FF8080, None, 0               # 忙位 = 1（上电完成），扇区寻址
        if idx == 2:
            self.state = 'ident'
            return self.cid(), None, 0
        if idx == 3:
            self.rca = arg >> 16
            self.state = 'stby'
            return self.status(), None, 0
        if idx == 9:
            return self.csd(), None, 0
        if idx == 10:
            return self.cid(), None, 0
        if idx == 7:
            self.state = 'tran' if (arg >> 16) == self.rca and self.rca else 'stby'
            return self.status(), None, 0
        if idx == 6:                                 # SWITCH：写 EXT_CSD 一个字节
            access, index, value = (arg >> 24) & 3, (arg >> 16) & 0xFF, (arg >> 8) & 0xFF
            if access == 3:
                self.ext[index] = value
            elif access == 1:
                self.ext[index] |= value
            elif access == 2:
                self.ext[index] &= ~value & 0xFF
            return self.status(), None, 0
        if idx == 8:
            return self.status(), bytes(self.ext), 0
        if idx == 13:
            return self.status(), None, 0
        if idx == 16:
            self.blocklen = arg
            return self.status(), None, 0
        if idx == 23:
            self.blkcnt = arg & 0xFFFF
            return self.status(), None, 0
        if idx == 12:
            self.state = 'tran'
            return self.status(), None, 0
        if idx == 21 or idx == 19:                   # 调谐块：按当前总线宽度（EXT_CSD[183]：1 = 4 位，2 = 8 位）给规范图样
            return self.status(), TUNING_8BIT if self.ext[183] & 3 == 2 else TUNING_4BIT, 0
        if idx in (17, 18):
            return self.status(), ('read', arg), 0
        if idx in (24, 25):
            return self.status(), None, ('write', arg)
        if idx == 35 or idx == 36 or idx == 38:
            return self.status(), None, 0
        return self.status(), None, 0


class Sdhci:
    def __init__(self, m, base, card, irq=None, name='emmc'):
        self.m = m
        self.base = base
        self.card = card
        self.irq = irq
        self.name = name
        self.pio = bytearray()        # 读：待读出的数据
        self.pio_w = None             # 写：(lba, 剩余字节, 已收字节)
        self.cmds = 0
        self.post = []
        self.present_extra = 0        # 当前状态寄存器里额外常置的位（SD 卡槽：bit19 写保护脚 = 1 表示可写）

    def u32(self, off):
        return struct.unpack('<I', bytes(self.m.cores[0].uc.mem_read(self.base + off, 4)))[0]

    def w32(self, off, v):
        self.m.cores[0].uc.mem_write(self.base + off, struct.pack('<I', v & 0xFFFFFFFF))

    def u16(self, off):
        return struct.unpack('<H', bytes(self.m.cores[0].uc.mem_read(self.base + off, 2)))[0]

    def w16(self, off, v):
        self.m.cores[0].uc.mem_write(self.base + off, struct.pack('<H', v & 0xFFFF))

    def reset_regs(self):
        for off in range(0, 0x100, 4):
            self.w32(off, 0)
        self.w32(0x40, 0x01EC32B2 | (1 << 19) | (1 << 22))   # 能力：ADMA2、HS、SDMA、3.3V、64 位总线等
        self.w32(0x44, 0x00000007)
        self.w32(0xFC, 0x00020000)                              # 版本 3.00（0xFE = 0x0002）
        self.present()

    def present(self):
        v = (1 << 16) | (1 << 17) | (1 << 18) | (0xF << 20) | (1 << 24) | self.present_extra
        if self.pio:
            v |= 1 << 11                                        # 可读
        if self.pio_w is not None:
            v |= 1 << 10                                        # 可写
        self.w32(0x24, v)

    def set_int(self, bits, err=0):
        st = self.u16(0x30) | bits
        en = self.u16(0x34)
        st &= en | 0x8000
        if err:
            est = self.u16(0x32) | err
            self.w16(0x32, est & self.u16(0x36))
            st |= 0x8000
        self.w16(0x30, st)
        self.check_irq()

    def check_irq(self):
        if self.irq is None:
            return
        if (self.u16(0x30) & self.u16(0x38)) or (self.u16(0x32) & self.u16(0x3A)):
            tgt = self.m.cores[0].uc.mem_read(0x1D001000 + 0x800 + self.irq, 1)[0]
            core = next((i for i in range(self.m.ncore) if tgt >> i & 1), 0)
            self.m.cores[core].pend.add((self.irq, 0))
            self.m.cores[core].idle = False

    # ---------- 读写钩子 ----------
    def on_read(self, off, size):
        if off == 0x20 and self.pio:
            chunk = bytes(self.pio[:4]).ljust(4, b'\0')
            del self.pio[:4]
            self.w32(0x20, struct.unpack('<I', chunk)[0])
            if not self.pio:
                self.after_data()
            elif len(self.pio) % self.blksz == 0:
                self.set_int(0x20)                              # 下一块可读
            self.present()

    def on_write(self, off, size, value, old):
        """写已经落到内存以后调用（old = 写之前该 32 位字的值）"""
        lo = off & ~3
        if lo == 0x30:                                          # 中断状态：写 1 清
            new = self.u32(0x30)
            shift = (off & 3) * 8
            mask = ((1 << (size * 8)) - 1) << shift
            wrote = (value << shift) & mask
            res = (old & ~wrote & mask) | (old & ~mask)
            self.w32(0x30, res)
            if not (res & 0x7FFF0000):
                self.w32(0x30, res & ~0x8000)
            return
        if lo in (0x34, 0x38):                                  # 改了状态使能 / 信号使能：已有的状态可能要补拉中断
            self.check_irq()
            return
        if lo == 0x2C:                                          # 时钟 / 软复位
            v = self.u32(0x2C)
            if v & 1:
                v |= 2                                          # 内部时钟稳定
            rst = (v >> 24) & 7
            if rst & 1:
                self.reset_regs()
                v = self.u32(0x2C) | (v & 0xFFFF)
                if v & 1:
                    v |= 2
            v &= ~(7 << 24)
            if rst & 6:
                self.pio = bytearray()
                self.pio_w = None
            self.w32(0x2C, v)
            self.present()
            return
        if lo == 0x0C and (off + size > 0x0E):                  # 写到命令寄存器（0x0E）：发命令
            self.issue()
            return
        if lo == 0x20 and self.pio_w is not None:
            self.pio_w[2] += struct.pack('<I', self.u32(0x20))
            if len(self.pio_w[2]) >= self.pio_w[1]:
                lba, n, data = self.pio_w
                self.card.write(lba, bytes(data[:n]))
                self.pio_w = None
                self.after_data()
            elif len(self.pio_w[2]) % self.blksz == 0:
                self.set_int(0x10)
            self.present()

    def after_data(self):
        tm = self.u16(0x0C)
        if (tm >> 2) & 3 == 1:                                  # 自动 CMD12
            self.card.command(12, 0)
            self.w32(0x1C, self.card.status())
        self.set_int(0x02)                                      # 传输完成

    def issue(self):
        cmd = self.u16(0x0E)
        tm = self.u16(0x0C)
        idx = (cmd >> 8) & 0x3F
        rtype = cmd & 3
        arg = self.u32(0x08)
        self.cmds += 1
        resp, data, wr = self.card.command(idx, arg)
        if resp is None:                                        # 卡不应答：命令超时（错误中断状态 bit0）
            self.set_int(0, err=0x01)
            return
        if isinstance(resp, bytes):                            # 136 位：去掉 CRC 字节右移 8 位放进 0x10..0x1C
            v = int.from_bytes(resp, 'big') >> 8
            for i in range(4):
                self.w32(0x10 + 4 * i, (v >> (32 * i)) & 0xFFFFFFFF)
        elif rtype:
            self.w32(0x10, resp)
        self.set_int(0x01)                                      # 命令完成
        blk = self.u32(0x04)
        self.blksz = (blk & 0xFFF) or SECTOR
        nblk = (blk >> 16) if tm & 2 else 1
        if tm & 0x20 and not tm & 2:
            nblk = self.card.blkcnt or 1
        if not cmd & 0x20:                                      # 没有数据
            if rtype == 3:
                self.set_int(0x02)                              # 忙结束
            return
        if isinstance(data, tuple) and data[0] == 'read':
            n = nblk if idx == 18 else 1
            data = self.card.read(data[1], n)
        if data is not None:
            data = data[:self.blksz * max(nblk, 1)] if idx not in (8, 21, 19) else data
            if tm & 1:
                self.dma_out(data)
                self.after_data()
            else:
                self.pio = bytearray(data)
                self.set_int(0x20)
                self.present()
            return
        if wr:
            lba = wr[1]
            n = self.blksz * (nblk if idx == 25 else 1)
            if tm & 1:
                self.card.write(lba, self.dma_in(n))
                self.after_data()
            else:
                self.pio_w = [lba, n, bytearray()]
                self.set_int(0x10)
                self.present()

    def adma(self):
        return ((self.u32(0x28) >> 3) & 3) in (2, 3)

    def descs(self):
        a = self.u32(0x58)
        out = []
        for _ in range(4096):
            attr, ln, addr = struct.unpack('<HHI', bytes(self.m.cores[0].uc.mem_read(a, 8)))
            act = (attr >> 4) & 3
            if act == 2:
                out.append((addr, ln or 0x10000))
            elif act == 3:
                a = addr
                continue
            if attr & 2:                                        # END
                break
            a += 8
        return out

    def ensure(self, addr, n):
        """DMA 目标还没映射就先映射（CPU 访问有自动映射，DMA 是 Python 直接写内存，走不到那个钩子）"""
        a = addr & ~0xFFFF
        while a < addr + n:
            if not self.m.mapped(a):
                self.m.share(a, 0x10000)
            a += 0x10000

    def dma_out(self, data):
        uc = self.m.cores[0].uc
        if self.adma():
            p = 0
            for addr, ln in self.descs():
                self.ensure(addr, ln)
                uc.mem_write(addr, data[p:p + ln])
                p += ln
                if p >= len(data):
                    break
        else:
            self.ensure(self.u32(0x00), len(data))
            uc.mem_write(self.u32(0x00), data)

    def dma_in(self, n):
        uc = self.m.cores[0].uc
        if self.adma():
            out = b''
            for addr, ln in self.descs():
                out += bytes(uc.mem_read(addr, ln))
                if len(out) >= n:
                    break
            return out[:n]
        return bytes(uc.mem_read(self.u32(0x00), n))


def attach(m, ctl):
    """把一个 Sdhci 挂到多核仿真的每个核上"""
    from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
    base = ctl.base
    if not m.mapped(base & ~0xFFFF):
        m.share(base & ~0xFFFF, 0x10000)
    ctl.reset_regs()

    def r(uc, access, addr, sz, value, _):
        ctl.on_read(addr - base, sz)

    def w(uc, access, addr, sz, value, _):
        off = addr - base
        old = struct.unpack('<I', bytes(uc.mem_read(base + (off & ~3), 4)))[0]
        m.post.append((ctl, off, sz, value, old))
    for c in m.cores:
        c.uc.hook_add(UC_HOOK_MEM_READ, r, begin=base, end=base + 0xFF)
        c.uc.hook_add(UC_HOOK_MEM_WRITE, w, begin=base, end=base + 0xFF)
