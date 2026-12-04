"""看 GR IIIx 录的 MOV：tkhd 显示尺寸、avc1 编码尺寸、SPS 里的裁切窗口（frame_cropping）。
用途：V11 研究"画幅比例能不能用到录像"——原厂是不是已经用 SPS 裁切把 1088 行裁成 1080 行。
用法：.venv/bin/python -I tools/mov_probe.py R0001234.MOV
"""
import struct
import sys


def boxes(d, a, b):
    while a + 8 <= b:
        n, t = struct.unpack_from('>I4s', d, a)
        h = 8
        if n == 1:
            n, h = struct.unpack_from('>Q', d, a + 8)[0], 16
        elif n == 0:
            n = b - a
        yield t.decode('latin-1'), a, a + h, a + n
        a += n


def find(d, a, b, path):
    for t, s, c, e in boxes(d, a, b):
        if t == path[0]:
            if len(path) == 1:
                yield s, c, e
            else:
                skip = {'stsd': 8, 'avc1': 78}.get(t, 0)
                yield from find(d, c + skip, e, path[1:])


class Bits:
    def __init__(self, b):
        out, z = bytearray(), 0          # 去掉防竞争字节 00 00 03
        for x in b:
            if z >= 2 and x == 3:
                z = 0
                continue
            out.append(x)
            z = z + 1 if x == 0 else 0
        self.b, self.i = bytes(out), 0

    def u(self, n):
        v = 0
        for _ in range(n):
            v = (v << 1) | ((self.b[self.i >> 3] >> (7 - (self.i & 7))) & 1)
            self.i += 1
        return v

    def ue(self):
        z = 0
        while self.u(1) == 0:
            z += 1
        return (1 << z) - 1 + self.u(z)

    def se(self):
        v = self.ue()
        return (v + 1) // 2 if v & 1 else -(v // 2)


def sps(b):
    r = Bits(b[1:])
    prof = r.u(8); r.u(8); lvl = r.u(8); r.ue()
    if prof in (100, 110, 122, 244, 44, 83, 86, 118, 128):
        cf = r.ue()
        if cf == 3:
            r.u(1)
        r.ue(); r.ue(); r.u(1)
        if r.u(1):
            for i in range(8 if cf != 3 else 12):
                if r.u(1):
                    last, nxt = 8, 8
                    for _ in range(16 if i < 6 else 64):
                        if nxt:
                            nxt = (last + r.se()) & 0xFF
                        last = nxt or last
    r.ue()
    poc = r.ue()
    if poc == 0:
        r.ue()
    elif poc == 1:
        r.u(1); r.se(); r.se()
        for _ in range(r.ue()):
            r.se()
    r.ue(); r.u(1)
    w, h = r.ue() + 1, r.ue() + 1
    fmo = r.u(1)
    if not fmo:
        r.u(1)
    r.u(1)
    at = r.i
    crop = [r.ue() for _ in range(4)] if r.u(1) else [0, 0, 0, 0]
    W, H = w * 16, h * 16 * (2 - fmo)
    return dict(profile=prof, level=lvl, coded=(W, H), crop_lrtb=crop,
                shown=(W - 2 * (crop[0] + crop[1]), H - 2 * (2 - fmo) * (crop[2] + crop[3])),
                _bits=(r.b, at, r.i))


def main(p):
    d = open(p, 'rb').read()
    for s, c, e in find(d, 0, len(d), ['moov', 'trak']):
        hd = next(find(d, c, e, ['tkhd']))
        w, h = struct.unpack_from('>II', d, hd[2] - 8)
        print('tkhd 显示', w / 65536, 'x', h / 65536)
        for _, ac, ae in find(d, c, e, ['mdia', 'minf', 'stbl', 'stsd', 'avc1']):
            print('avc1 编码', struct.unpack_from('>HH', d, ac + 24))
            for _, cc, ce in find(d, ac + 78, ae, ['avcC']):
                n = d[cc + 5] & 0x1F
                a = cc + 6
                for _ in range(n):
                    ln = struct.unpack_from('>H', d, a)[0]
                    print('SPS', {k: v for k, v in sps(d[a + 2:a + 2 + ln]).items() if k[0] != '_'})
                    a += 2 + ln
            for t, _, _, _ in boxes(d, ac + 78, ae):
                print('  avc1 子盒', t)


if __name__ == '__main__':
    main(sys.argv[1])
