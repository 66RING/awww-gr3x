"""在仿真 eMMC 里建 FAT 数据盘（只在内存里，不落盘、不碰相机）。

依据（RTOS 1.60）：
  · 固件包 FDRVPARA 段 = 9 个字：0、数据盘起始扇区 0x1A4000、再 7 个盘的扇区数
    （0x10000, 0x10000, 0x40000, 0x20000, 0x20000, 0x104000, 0x400000）；
  · 冷启动仿真里 RTOS 依次读 0x1A4000 / 0x1B4000 / 0x1C4000 / 0x204000 / 0x244000 / 0x348000 的第 0 扇区
    （各读 3 次，读不到合法引导扇区就报 "eMMC Mount Fail... : X Drive"），所以每个盘是从自己起始扇区开始的
    裸 FAT 卷（没有 MBR）。对上盘符：A、B、E、F、（G，开机不挂）、H、内置存储（"Internal Mount fail" 那个）。
  · FAT 库是 MWNF（富士通 / 索喜），认标准 FAT12/16/32；
  · RES 段：每项 32 字节文件名（带盘符，如 A:\\sound\\AF_Beep.bin）+ 4 字节长度 + 数据，A 盘 22 个、B 盘 13 个。
【模型假设】真机这些盘由出厂 / 升级流程格式化，具体 FAT 类型、簇大小、卷标、目录里还有哪些文件都不知道；
这里按微软规范的常见取法格式化，只放 RES 里的文件，其余盘是空的。
"""
import struct

SECTOR = 512
DRIVE_LETTERS = 'ABEFGH'          # 加上最后一个内置存储盘（盘符不确定，键名 'INTERNAL'）


def drives(fdrvpara):
    w = struct.unpack('<9I', fdrvpara[:36])
    lba = w[1]
    out = []
    for name, n in zip(list(DRIVE_LETTERS) + ['INTERNAL'], w[2:]):
        out.append((name, lba, n))
        lba += n
    return out


def res_files(body):
    """RES 段 → {盘符: {路径: 数据}}"""
    out = {}
    o = 0
    while o + 36 <= len(body):
        name = body[o:o + 32].split(b'\0')[0].decode('ascii')
        n = struct.unpack_from('<I', body, o + 32)[0]
        if not name or name[1:3] != ':\\':
            break
        out.setdefault(name[0], {})[name[3:]] = body[o + 36:o + 36 + n]
        o += 36 + n
    return out


def _short(name, used):
    base, _, ext = name.rpartition('.') if '.' in name else (name, '', '')
    b = ''.join(c for c in base.upper() if c.isalnum() or c in '_-~')
    e = ''.join(c for c in ext.upper() if c.isalnum() or c in '_-~')[:3]
    if len(b) <= 8 and b == base.upper() and e == ext.upper():
        cand = b
    else:
        k = 1
        while True:
            cand = b[:8 - 2 - len(str(k)) + 1][:6] + '~' + str(k)
            if (cand.ljust(8) + e.ljust(3)) not in used:
                break
            k += 1
    s = cand.ljust(8)[:8] + e.ljust(3)
    used.add(s)
    return s.encode('ascii')


def _lfn_entries(name, short):
    chk = 0
    for c in short:
        chk = (((chk & 1) << 7) + (chk >> 1) + c) & 0xFF
    u = name.encode('utf-16-le') + b'\0\0'
    chunks = []
    for i in range(0, len(name) + 1, 13):
        part = u[i * 2:(i + 13) * 2]
        part = part + b'\xff' * (26 - len(part))
        chunks.append(part)
    ents = []
    for i, p in enumerate(chunks):
        seq = i + 1 | (0x40 if i == len(chunks) - 1 else 0)
        e = bytes([seq]) + p[0:10] + bytes([0x0F, 0, chk]) + p[10:22] + b'\0\0' + p[22:26]
        ents.append(e)
    return list(reversed(ents))


def _dirent(short, attr, clus, size):
    return short + bytes([attr, 0, 0]) + struct.pack('<HHHHHHHI', 0, 0x5021, 0x5021, clus >> 16, 0, 0x5021, clus & 0xFFFF, size)


def _entries(name, short, attr, clus, size):
    out = []
    if name.upper() != name or len(name.partition('.')[0]) > 8:
        out += _lfn_entries(name, short)
    out.append(_dirent(short, attr, clus, size))
    return out


class Volume:
    def __init__(self, nsec, label=b'NO NAME    '):
        self.nsec = nsec
        if nsec >= 0x200000:                      # ≥ 1 GB：FAT32
            self.fat32, self.spc, self.rsv, self.nroot = True, 32, 32, 0   # 簇数要 ≥ 65525 才算 FAT32
        else:
            self.fat32, self.rsv, self.nroot = False, 1, 512
            self.spc = next(s for s in (4, 8, 16, 32, 64) if nsec // s < 65000)
        self.label = label
        bpe = 4 if self.fat32 else 2
        root_sec = self.nroot * 32 // SECTOR
        # 先估簇数再定 FAT 大小（迭代一次够用）
        fatsz = 1
        for _ in range(4):
            clusters = (nsec - self.rsv - 2 * fatsz - root_sec) // self.spc
            fatsz = ((clusters + 2) * bpe + SECTOR - 1) // SECTOR
        self.fatsz = fatsz
        self.root_sec = root_sec
        self.data0 = self.rsv + 2 * fatsz + root_sec
        self.clusters = (nsec - self.data0) // self.spc
        self.fat = {0: 0x0FFFFFF8 if self.fat32 else 0xFFF8, 1: 0x0FFFFFFF if self.fat32 else 0xFFFF}
        self.next = 2
        self.secs = {}
        self.root = []                            # FAT16 根目录项（FAT32 根目录在簇里）
        self.root_clus = self.alloc(1) if self.fat32 else 0
        self.dirs = {'': (self.root_clus, [])}    # 路径 → (簇, 目录项列表)

    def alloc(self, n):
        first = self.next
        for i in range(n):
            c = first + i
            self.fat[c] = c + 1 if i < n - 1 else (0x0FFFFFFF if self.fat32 else 0xFFFF)
        self.next += n
        return first

    def clus_sec(self, c):
        return self.data0 + (c - 2) * self.spc

    def mkdir(self, path):
        if path in self.dirs:
            return self.dirs[path][0]
        parent, _, name = path.rpartition('\\')
        pclus = self.mkdir(parent)
        c = self.alloc(1)
        ents = [_dirent(b'.          ', 0x10, c, 0), _dirent(b'..         ', 0x10, pclus if parent else 0, 0)]
        self.dirs[path] = (c, ents)
        pd = self.dirs[parent][1]
        used = getattr(self, '_used_' + str(pclus), set())
        setattr(self, '_used_' + str(pclus), used)
        pd += _entries(name, _short(name, used), 0x10, c, 0)
        return c

    def add(self, path, data):
        parent, _, name = path.rpartition('\\')
        pclus = self.mkdir(parent)
        n = max(1, (len(data) + self.spc * SECTOR - 1) // (self.spc * SECTOR))
        c = self.alloc(n) if data else 0
        if data:
            base = self.clus_sec(c)
            for i in range(0, len(data), SECTOR):
                self.secs[base + i // SECTOR] = data[i:i + SECTOR].ljust(SECTOR, b'\0')
        used = getattr(self, '_used_' + str(pclus), set())
        setattr(self, '_used_' + str(pclus), used)
        self.dirs[parent][1].extend(_entries(name, _short(name, used), 0x20, c, len(data)))

    def boot(self):
        b = bytearray(SECTOR)
        b[0:3] = b'\xEB\x58\x90' if self.fat32 else b'\xEB\x3C\x90'
        b[3:11] = b'MSWIN4.1'
        struct.pack_into('<HBHBHHBHHHII', b, 11, SECTOR, self.spc, self.rsv, 2, self.nroot,
                         self.nsec if self.nsec < 0x10000 else 0, 0xF8, 0 if self.fat32 else self.fatsz,
                         63, 255, 0, self.nsec if self.nsec >= 0x10000 else 0)
        if self.fat32:
            struct.pack_into('<IHHIHH', b, 36, self.fatsz, 0, 0, self.root_clus, 1, 6)
            o = 64
        else:
            o = 36
        b[o] = 0x80
        b[o + 2] = 0x29
        struct.pack_into('<I', b, o + 3, 0x12345678)
        b[o + 7:o + 18] = self.label
        b[o + 18:o + 26] = b'FAT32   ' if self.fat32 else b'FAT16   '
        b[510:512] = b'\x55\xAA'
        return bytes(b)

    def sectors(self):
        """{卷内扇区号: 512 字节}，只给非零的"""
        out = dict(self.secs)
        bs = self.boot()
        out[0] = bs
        if self.fat32:
            fs = bytearray(SECTOR)
            struct.pack_into('<I', fs, 0, 0x41615252)
            struct.pack_into('<III', fs, 484, 0x61417272, self.clusters - (self.next - 2), self.next)
            fs[510:512] = b'\x55\xAA'
            out[1] = bytes(fs)
            out[6] = bs
            out[7] = bytes(fs)
        # 目录内容
        for path, (c, ents) in self.dirs.items():
            if path == '' and not self.fat32:
                blob = b''.join(ents)
                assert len(blob) <= self.nroot * 32
                base = self.rsv + 2 * self.fatsz
                for i in range(0, len(blob), SECTOR):
                    out[base + i // SECTOR] = blob[i:i + SECTOR].ljust(SECTOR, b'\0')
                continue
            blob = b''.join(ents)
            assert len(blob) <= self.spc * SECTOR, path
            base = self.clus_sec(c)
            for i in range(0, max(len(blob), 1), SECTOR):
                out[base + i // SECTOR] = blob[i:i + SECTOR].ljust(SECTOR, b'\0')
        # FAT（两份）
        bpe = 4 if self.fat32 else 2
        fat = bytearray((self.next) * bpe)
        for k, v in self.fat.items():
            struct.pack_into('<I' if self.fat32 else '<H', fat, k * bpe, v)
        for copy in range(2):
            base = self.rsv + copy * self.fatsz
            for i in range(0, len(fat), SECTOR):
                out[base + i // SECTOR] = bytes(fat[i:i + SECTOR]).ljust(SECTOR, b'\0')
        return out


def build_drives(card, fdrvpara, res_body):
    """把各数据盘格式化好写进卡的用户区，返回 [(盘, 起始扇区, 扇区数, FAT 类型, 文件数)]"""
    files = res_files(res_body)
    out = []
    for name, lba, n in drives(fdrvpara):
        v = Volume(n)
        for path, data in files.get(name, {}).items():
            v.add(path, data)
        for s, blk in v.sectors().items():
            card.write(lba + s, blk, part=0)
        out.append((name, hex(lba), hex(n), 'FAT32' if v.fat32 else 'FAT16', len(files.get(name, {}))))
    return out
