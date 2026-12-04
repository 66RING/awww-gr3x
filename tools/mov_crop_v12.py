"""V12 录像画幅新写法（机主 2026-11-29：clap+改 tkhd 的样片在剪辑软件里"2.35:1 纵向压缩、1:1 横向压缩"）。
原因：那个剪辑软件不认 clap（干净孔径），只按 tkhd 显示宽高把整幅 1920×1080 缩放进去 → 变形。
新写法 clapfull：只加 clap，tkhd / avc1 / SPS 都保持原厂 1920×1080。认 clap 的（苹果全家）居中裁；
不认的只显示完整 16:9（不变形）。画面数据（mdat）一字节不动。
写法 spsclap：SPS 裁切窗口改成居中裁（所有解码器都认 SPS 裁切，原厂 1088→1080 就靠它）+ clap 居中 + tkhd 改裁后宽高，
avc1 保持 1920×1080（avc1 也改成裁后的，苹果会取最上面 / 最左边，19.x.1 第三行）。
用法：.venv/bin/python -I tools/mov_crop_v12.py 原片.MOV 输出.MOV 宽 高 [clapfull|spsclap]
"""
import struct
import sys
sys.path.insert(0, __import__('os').path.dirname(__file__))
from mov_crop_demo import parents, splice, crop_sps, find


def main(src, dst, w, h, mode='clapfull'):
    d = bytearray(open(src, 'rb').read())
    if mode == 'spsclap':
        i = d.find(b'avcC')
        n = struct.unpack_from('>H', d, i + 4 + 6)[0]
        a = i + 4 + 8
        new = crop_sps(bytes(d[a:a + n]), w, h)
        struct.pack_into('>H', d, i + 4 + 6, len(new))
        splice(d, a, n, new, parents(d, a))
    i = d.find(b'avcC')
    av = d.rfind(b'avc1', 0, i) - 4
    assert d.find(b'clap', av, i + 200) < 0
    clap = struct.pack('>I4s8I', 40, b'clap', w, 1, h, 1, 0, 1, 0, 1)
    end = av + struct.unpack_from('>I', d, av)[0]
    splice(d, end, 0, clap, parents(d, av + 8))
    if mode == 'spsclap':
        for s_, c, e in find(bytes(d), 0, len(d), ['moov', 'trak']):
            for hs, hc, he in find(bytes(d), c, e, ['tkhd']):
                if struct.unpack_from('>I', d, he - 8)[0]:
                    struct.pack_into('>II', d, he - 8, w << 16, h << 16)
    assert d.find(b'moov') > struct.unpack_from('>I', d, d.find(b'stco') + 16)[0], 'moov 要在 mdat 后面，stco 才不用改'
    open(dst, 'wb').write(d)
    print(mode, w, h)


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), *sys.argv[5:6])
