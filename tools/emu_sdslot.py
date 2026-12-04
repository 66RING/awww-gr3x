"""SD 卡槽 + SD 卡 + 卡上内容（给冷启动仿真用；只在内存里，不落盘、不碰相机、不碰真 SD 卡）。
（tools/emu_sdcard.py 是另一回事：取景仿真里把文件系统层换成电脑文件夹。这里是硬件层。）

卡槽：SD 控制器在 0x1B020000，是 Milbeaut 版 SDHCI：0x00..0xFF 标准 SDHCI 寄存器（复用 emu_sdhci.Sdhci），
0x200 起是厂家寄存器（布局同 Linux sdhci-milbeaut：0x200 软复位 RSTX、0x210 写保护 / 插卡 / LED、0x224、0x230 CDR），
按普通内存处理。RTOS 的插卡检测（0x530A7C1C / 0x530A7E0C）：0x200 bit16 = 1 走另一个控制器（0x19130000），
bit0 = 1 走这个；清 0x30 的插入 / 拔出位，读 0x24 bit16（卡在位），在位就写 0x28 给卡上电，然后初始化。
升级程序读的文件是 C:\\FWDC%ldB.BIN（C 盘 = SD 卡），所以卡上根目录放 FWDC243B.BIN。

卡按 SD 物理层规范 3.0 的 SDHC 卡做：CMD0/2/3/6/7/8/9/10/12/13/16/17/18/19/23/24/25/55，ACMD6/13/22/23/41/42/51。
不支持 1.8 V 切换（OCR S18A = 0），所以不会走 UHS。存储稀疏，没写过的扇区读 0。
【模型假设】容量约 8 GB、CID / CSD / SCR 用常见值；卡上分区 = MBR + 一个 FAT32 分区（从 8192 扇区起），根目录只有升级文件。
"""
import struct

from emu_sdhci import SECTOR, TUNING_4BIT
from fat_image import Volume

SD_BASE = 0x1B020000
SD_SECTORS = 0xED0000                       # ≈ 7.4 GiB，常见“8 GB”卡
PART_START = 8192


class SdCard:
    def __init__(self, sectors=SD_SECTORS):
        self.parts = {0: {}}
        self.sectors = sectors
        self.state = 'idle'
        self.rca = 0
        self.blocklen = SECTOR
        self.blkcnt = 0
        self.app = False
        self.width = 1
        self.written = 0                    # 上一条写命令实际写进的块数（ACMD22 回报）
        self.log = []

    # ---------- 存储（接口同 emu_sdhci.EmmcCard）----------
    def read(self, lba, n=1, part=None):
        p = self.parts[0]
        return b''.join(p.get(lba + i, bytes(SECTOR)) for i in range(n))

    def write(self, lba, data, part=None):
        p = self.parts[0]
        for i in range(0, len(data), SECTOR):
            p[lba + i // SECTOR] = bytes(data[i:i + SECTOR].ljust(SECTOR, b'\0'))
        self.written += (len(data) + SECTOR - 1) // SECTOR

    def load(self, part, lba, data):
        self.write(lba, data)

    # ---------- 寄存器 ----------
    def status(self):
        st = {'idle': 0, 'ready': 1, 'ident': 2, 'stby': 3, 'tran': 4, 'data': 5, 'rcv': 6, 'prg': 7}[self.state]
        return (st << 9) | (1 << 8) | (0x20 if self.app else 0)

    @staticmethod
    def cid():
        return bytes.fromhex('0353445344303847801234567801a400')       # 厂商 3、"SD08G"、序列号是假的

    def csd(self):
        c_size = self.sectors // 1024 - 1                               # CSD 2.0：容量 = (C_SIZE + 1) × 512 KB
        v = (1 << 126) | (0x0E << 112) | (0x5A << 96) | (0x5B5 << 84) | (9 << 80) | (c_size << 48) \
            | (1 << 46) | (0x7F << 39) | (2 << 26) | (9 << 22) | 1
        return v.to_bytes(16, 'big')

    @staticmethod
    def scr():
        return bytes.fromhex('0235800000000000')     # SD 3.0，1 / 4 位总线，SDHC 安全版本

    def sd_status(self):
        b = bytearray(64)
        b[0] = 0x80 if self.width == 4 else 0
        return bytes(b)

    @staticmethod
    def switch_status(arg):
        """CMD6 返回的 64 字节：只支持功能组 1 的默认速度（0）和高速（1）"""
        b = bytearray(64)
        struct.pack_into('>H', b, 0, 100)                    # 最大电流 100 mA
        for g in range(6):
            struct.pack_into('>H', b, 2 + 2 * (5 - g), 0x8003 if g == 0 else 0x8001)
        sel = []
        for g in range(6):
            want = (arg >> (4 * g)) & 0xF
            ok = (0, 1) if g == 0 else (0,)
            sel.append(want if want in ok else (0 if want == 0xF else 0xF))
        b[14] = (sel[5] << 4) | sel[4]
        b[15] = (sel[3] << 4) | sel[2]
        b[16] = (sel[1] << 4) | sel[0]
        b[17] = 1                                           # 数据结构版本
        return bytes(b)

    # ---------- 命令 ----------
    def command(self, idx, arg):
        """返回 (响应, 读数据 or None, 写 ('write', lba) or 0)；接口同 emu_sdhci.EmmcCard。响应为 None = 不应答（超时）"""
        app, self.app = self.app, False
        self.log.append((('A' if app else '') + str(idx), arg))
        if app:
            if idx == 41:
                self.state = 'ready'
                return 0xC0FF8000, None, 0                  # 上电完成、高容量（CCS）、不支持 1.8 V
            if idx == 6:
                self.width = 4 if arg & 3 == 2 else 1
                return self.status(), None, 0
            if idx == 51:
                return self.status(), self.scr(), 0
            if idx == 13:
                return self.status(), self.sd_status(), 0
            if idx == 22:                                   # SEND_NUM_WR_BLOCKS：上次写成功的块数（RTOS 写完都会问，回 0 就当写失败、重新初始化卡）
                return self.status(), struct.pack('>I', self.written), 0
            return self.status(), None, 0                   # ACMD23 / ACMD42 等
        if idx in (5, 52, 53):
            return None, None, 0                            # SDIO 命令：存储卡不应答（驱动先探测 SDIO，靠超时判断）
        if idx == 0:
            self.state = 'idle'
            self.rca = 0
            return 0, None, 0
        if idx == 8:
            return arg & 0xFFF, None, 0                     # R7：电压 + 校验图样原样回
        if idx == 55:
            self.app = True
            return self.status() | 0x20, None, 0
        if idx == 2:
            self.state = 'ident'
            return self.cid(), None, 0
        if idx == 3:
            self.rca = 0x1234
            self.state = 'stby'
            return (self.rca << 16) | 0x0500, None, 0       # R6：RCA + 状态（stby、READY_FOR_DATA）
        if idx == 9:
            return self.csd(), None, 0
        if idx == 10:
            return self.cid(), None, 0
        if idx == 7:
            self.state = 'tran' if (arg >> 16) == self.rca and self.rca else 'stby'
            return self.status(), None, 0
        if idx == 6:
            return self.status(), self.switch_status(arg), 0
        if idx == 19:
            return self.status(), TUNING_4BIT, 0
        if idx == 16:
            self.blocklen = arg
            return self.status(), None, 0
        if idx == 23:
            self.blkcnt = arg & 0xFFFF
            return self.status(), None, 0
        if idx == 12:
            self.state = 'tran'
            return self.status(), None, 0
        if idx in (17, 18):
            return self.status(), ('read', arg), 0
        if idx in (24, 25):
            self.written = 0
            return self.status(), None, ('write', arg)
        return self.status(), None, 0


def build_card(files, sectors=SD_SECTORS):
    """files = {路径（不带盘符）: 数据}。返回装好内容的 SdCard：MBR + FAT32 分区"""
    card = SdCard(sectors)
    n = sectors - PART_START
    mbr = bytearray(SECTOR)
    struct.pack_into('<B3sB3sII', mbr, 446, 0, b'\xFE\xFF\xFF', 0x0C, b'\xFE\xFF\xFF', PART_START, n)
    mbr[510:512] = b'\x55\xAA'
    card.write(0, bytes(mbr))
    v = Volume(n)
    for path, data in files.items():
        v.add(path, data)
    for s, blk in v.sectors().items():
        card.write(PART_START + s, blk)
    return card


SDXC_SECTORS = 0x7700000                    # ≈ 59.5 GiB，常见“64 GB”SDXC 卡（exFAT 是 SDXC 的格式；8 GB 的 SDHC 卡原厂不挂 exFAT，仿真实测 C: 没挂上）


def build_card_exfat(files, sectors=SDXC_SECTORS):
    """V18（2026-11-30）：机主的卡是 exFAT（相机格式化），FAT32 仿真卡看不出长名 / 短名的差别 → 卡镜像 = 我们写的 MBR（类型 0x07、从 PART_START 起，
    同 build_card）+ macOS newfs_exfat 格式化的分区（整个分区单独做成镜像再挂上拷文件）。files 同 build_card（路径不带盘符，反斜杠分隔）。"""
    import os
    import subprocess
    import tempfile
    n = sectors - PART_START
    card = SdCard(sectors)
    mbr = bytearray(SECTOR)
    struct.pack_into('<B3sB3sII', mbr, 446, 0, b'\xFE\xFF\xFF', 0x07, b'\xFE\xFF\xFF', PART_START, n)
    mbr[510:512] = b'\x55\xAA'
    card.write(0, bytes(mbr))
    with tempfile.TemporaryDirectory() as td:
        img = os.path.join(td, 'part.img')
        with open(img, 'wb') as f:
            f.truncate(n * SECTOR)
        out = subprocess.run(['hdiutil', 'attach', '-imagekey', 'diskimage-class=CRawDiskImage', '-nomount', img],
                             check=True, capture_output=True, text=True).stdout
        dev = out.split()[0]
        mnt = os.path.join(td, 'mnt')
        os.makedirs(mnt)
        try:
            subprocess.run(['newfs_exfat', '-v', 'AWWWEMU', dev], check=True, capture_output=True)
            subprocess.run(['diskutil', 'mount', '-mountPoint', mnt, dev], check=True, capture_output=True)
            for path, data in files.items():
                p = os.path.join(mnt, *path.split('\\'))
                os.makedirs(os.path.dirname(p), exist_ok=True)
                with open(p, 'wb') as f:
                    f.write(data)
            for root, _, names in os.walk(mnt):
                for nm in names:
                    if nm.startswith('._'):
                        os.remove(os.path.join(root, nm))
            subprocess.run(['diskutil', 'unmount', mnt], check=True, capture_output=True)
        finally:
            subprocess.run(['hdiutil', 'detach', dev], capture_output=True)
        chunk = 2048 * SECTOR
        size = n * SECTOR
        with open(img, 'rb') as f:
            fd = f.fileno()
            pos = 0
            while pos < size:
                try:
                    pos = os.lseek(fd, pos, os.SEEK_DATA)        # 稀疏文件：跳过空洞
                except OSError:
                    break
                f.seek(pos)
                blk = f.read(chunk)
                if not blk:
                    break
                for i in range(0, len(blk), SECTOR):
                    sct = blk[i:i + SECTOR]
                    if any(sct):
                        card.parts[0][PART_START + (pos + i) // SECTOR] = sct
                pos += len(blk)
    return card
