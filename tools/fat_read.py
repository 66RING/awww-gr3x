"""读 FAT16 / FAT32 卷（冷启动仿真跑完以后核对固件真写进内置存储 / SD 卡的文件）。

read(sector) 给卷内扇区号返回 512 字节；Volume(read).walk() 列出所有文件 {路径: (大小, 首簇)}，.data(路径) 取内容。
只做核对用：长文件名、子目录、簇链都按规范解析，簇链有环或越界直接报错。
"""
import struct

SECTOR = 512


class FatVolume:
    def __init__(self, read):
        self.read = read
        b = read(0)
        assert b[510:512] == b'\x55\xAA', '卷首没有 55AA'
        self.bps, self.spc, self.rsv, self.nfat, self.nroot = struct.unpack_from('<HBHBH', b, 11)
        assert self.bps == SECTOR
        tot16, fat16 = struct.unpack_from('<H', b, 19)[0], struct.unpack_from('<H', b, 22)[0]
        tot32 = struct.unpack_from('<I', b, 32)[0]
        self.fat32 = fat16 == 0
        self.fatsz = struct.unpack_from('<I', b, 36)[0] if self.fat32 else fat16
        self.total = tot16 or tot32
        self.root_sec = (self.nroot * 32 + SECTOR - 1) // SECTOR
        self.data0 = self.rsv + self.nfat * self.fatsz + self.root_sec
        self.root_clus = struct.unpack_from('<I', b, 44)[0] if self.fat32 else 0
        self.nclus = (self.total - self.data0) // self.spc
        self._fat = {}

    def fat(self, c):
        bpe = 4 if self.fat32 else 2
        off = c * bpe
        sec = self.rsv + off // SECTOR
        if sec not in self._fat:
            self._fat[sec] = self.read(sec)
        v = struct.unpack_from('<I' if self.fat32 else '<H', self._fat[sec], off % SECTOR)[0]
        return v & 0x0FFFFFFF if self.fat32 else v

    def chain(self, c):
        out, end = [], 0x0FFFFFF8 if self.fat32 else 0xFFF8
        while 2 <= c < end:
            assert c < self.nclus + 2, f'簇号越界 {c:#x}'
            assert len(out) <= self.nclus, '簇链有环'
            out.append(c)
            c = self.fat(c)
        return out

    def clus_bytes(self, c):
        s = self.data0 + (c - 2) * self.spc
        return b''.join(self.read(s + i) for i in range(self.spc))

    def dir_bytes(self, clus):
        if clus == 0 and not self.fat32:
            return b''.join(self.read(self.rsv + self.nfat * self.fatsz + i) for i in range(self.root_sec))
        return b''.join(self.clus_bytes(c) for c in self.chain(clus))

    def entries(self, clus):
        raw, lfn = self.dir_bytes(clus), {}
        for i in range(0, len(raw), 32):
            e = raw[i:i + 32]
            if e[0] == 0:
                break
            if e[0] == 0xE5:
                lfn = {}
                continue
            attr = e[11]
            if attr == 0x0F:
                seq = e[0] & 0x1F
                part = e[1:11] + e[14:26] + e[28:32]
                lfn[seq] = part.decode('utf-16-le', 'replace')
                continue
            if attr & 0x08:
                lfn = {}
                continue
            short = e[0:8].decode('latin-1').rstrip() + ('.' + e[8:11].decode('latin-1').rstrip() if e[8:11].strip() else '')
            name = ''.join(lfn[k] for k in sorted(lfn)).split('\x00')[0] if lfn else short
            lfn = {}
            hi = struct.unpack_from('<H', e, 20)[0] if self.fat32 else 0
            c = (hi << 16) | struct.unpack_from('<H', e, 26)[0]
            size = struct.unpack_from('<I', e, 28)[0]
            if name in ('.', '..'):
                continue
            yield name, short, attr, c, size

    def walk(self, clus=None, prefix=''):
        out = {}
        for name, short, attr, c, size in self.entries(self.root_clus if clus is None else clus):
            p = prefix + name
            if attr & 0x10:
                out[p + '\\'] = (0, c)
                out.update(self.walk(c, p + '\\'))
            else:
                out[p] = (size, c)
        return out

    def data(self, path):
        size, c = self.walk()[path]
        return b''.join(self.clus_bytes(x) for x in self.chain(c))[:size]
