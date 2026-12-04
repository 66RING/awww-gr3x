"""电脑上验证"改 SPS 裁切窗口 = 真画幅录像"：拿一段原厂 MOV 的副本，只改 avcC 里 SPS 的裁切值和 tkhd / avc1 宽高，
画面数据（mdat）一个字节不动。GR IIIx 的码流里不带 SPS，SPS 只在 MOV 封装写的 avcC 里（tools/mov_probe.py 核对过）。
用法：.venv/bin/python -I tools/mov_crop_demo.py 原片.MOV 输出.MOV 宽 高      （例如 1920 816 = 2.35:1，1080 1080 = 1:1）
"""
import struct
import sys
sys.path.insert(0, __import__('os').path.dirname(__file__))
from mov_probe import find, sps


class W:
    def __init__(self):
        self.bits = []

    def u(self, n, v):
        self.bits += [(v >> (n - 1 - k)) & 1 for k in range(n)]

    def ue(self, v):
        v += 1
        n = v.bit_length()
        self.u(n - 1, 0)
        self.u(n, v)


def crop_sps(b, w, h):
    info = sps(b)
    W0, H0 = info['coded']
    raw, start, rest = info['_bits']
    nbits = len(raw) * 8
    allbits = [(raw[k >> 3] >> (7 - (k & 7))) & 1 for k in range(nbits)]
    # 去掉末尾 rbsp 停止位后的补零
    while allbits[-1] == 0:
        allbits.pop()
    l = r_ = (W0 - w) // 4
    t = (H0 - 8 - h) // 4
    bo = (H0 - h) // 2 - t
    assert l * 4 == W0 - w and 2 * (t + bo) == H0 - h
    wr = W()
    wr.bits = allbits[:start]
    wr.u(1, 1)
    for v in (l, r_, t, bo):
        wr.ue(v)
    wr.bits += allbits[rest:]
    while len(wr.bits) % 8:
        wr.bits.append(0)
    by = bytes(int(''.join(map(str, wr.bits[k:k + 8])), 2) for k in range(0, len(wr.bits), 8))
    out, z = bytearray(), 0           # 加回防竞争字节
    for x in by:
        if z >= 2 and x <= 3:
            out.append(3)
            z = 0
        out.append(x)
        z = z + 1 if x == 0 else 0
    return bytes([b[0]]) + bytes(out)


def parents(d, pos):
    """包住 pos 的所有盒子起点（moov 一路到最里层）"""
    out, a, b = [], 0, len(d)
    while True:
        for t, s, c, e in __import__('mov_probe').boxes(bytes(d), a, b):
            if s <= pos < e and t in ('moov', 'trak', 'mdia', 'minf', 'stbl', 'stsd', 'avc1', 'avcC'):
                out.append(s)
                a, b = c + {'stsd': 8, 'avc1': 78}.get(t, 0), e
                break
        else:
            return out


def splice(d, pos, old_len, new, inside):
    """把 d[pos:pos+old_len] 换成 new，inside = 包住它、要跟着改大小的盒子起点"""
    delta = len(new) - old_len
    for s in inside:
        struct.pack_into('>I', d, s, struct.unpack_from('>I', d, s)[0] + delta)
    d[pos:pos + old_len] = new


def main(src, dst, w, h, mode='sps'):
    """mode：sps = 只改 SPS 裁切 + 宽高；clap = SPS 不动、avc1 保持编码尺寸，加 clap（干净孔径，居中）+ tkhd 改显示尺寸；
    both = SPS 裁切 + avc1 宽高 + clap"""
    d = bytearray(open(src, 'rb').read())
    i = d.find(b'avcC')
    av = d.rfind(b'avc1', 0, i) - 4
    W0, H0 = struct.unpack_from('>HH', d, av + 8 + 24)
    if mode in ('sps', 'both'):
        n = struct.unpack_from('>H', d, i + 4 + 6)[0]
        a = i + 4 + 8
        new = crop_sps(bytes(d[a:a + n]), w, h)
        struct.pack_into('>H', d, i + 4 + 6, len(new))
        splice(d, a, n, new, parents(d, a))
        struct.pack_into('>HH', d, av + 8 + 24, w, h)
    if mode in ('clap', 'both'):
        cw, ch = (w, h)
        clap = struct.pack('>I4s8I', 40, b'clap', cw, 1, ch, 1, 0, 1, 0, 1)
        avsz = struct.unpack_from('>I', d, av)[0]
        end = av + avsz
        splice(d, end, 0, clap, parents(d, av + 8))
    for s, c, e in find(bytes(d), 0, len(d), ['moov', 'trak']):
        for hs, hc, he in find(bytes(d), c, e, ['tkhd']):
            if struct.unpack_from('>I', d, he - 8)[0]:
                struct.pack_into('>II', d, he - 8, w << 16, h << 16)
    assert d.find(b'moov') > struct.unpack_from('>I', d, d.find(b'stco') + 16)[0], 'moov 要在 mdat 后面，stco 才不用改'
    open(dst, 'wb').write(d)
    print(mode, '宽高', w, h)


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), *(sys.argv[5:6]))
