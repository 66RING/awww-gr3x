# -*- coding: utf-8 -*-
"""V25 录像机内回放"画面花了"定位样片（机主 2026-12-04：V12 起录的画幅录像在相机里回放花屏）。
V12 一次改了三处：avcC 里 SPS 裁切窗口（居中裁）、avc1 后加 clap、视频轨 tkhd 宽高改裁后的。这里每样片只改其中一处
（或组合），在相机里各放一遍就知道是哪一处让相机解码 / 显示出错。画面数据（mdat）一字节不动。
原片：work/v12/录像_只读_勿外传/R0003960.MOV（机主卡上原厂录的，只读）。输出 work/v25/回放诊断样片_勿外传/（只给机主自己放进相机看）。
文件名按 DCF（R0009901–R0009908.MOV），机主拷进卡上 DCIM\\104RICOH 后在相机回放里看。"""
import hashlib
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mov_crop_demo import parents, splice, crop_sps, find

LAB = Path(__file__).resolve().parent.parent
SRC = LAB / 'work/v12/录像_只读_勿外传/R0003960.MOV'
OUT = LAB / 'work/v25/回放诊断样片_勿外传'


def make(parts, w, h):
    d = bytearray(SRC.read_bytes())
    if 'sps' in parts:
        i = d.find(b'avcC')
        n = struct.unpack_from('>H', d, i + 4 + 6)[0]
        a = i + 4 + 8
        new = crop_sps(bytes(d[a:a + n]), w, h)
        struct.pack_into('>H', d, i + 4 + 6, len(new))
        splice(d, a, n, new, parents(d, a))
    if 'clap' in parts:
        i = d.find(b'avcC')
        av = d.rfind(b'avc1', 0, i) - 4
        clap = struct.pack('>I4s8I', 40, b'clap', w, 1, h, 1, 0, 1, 0, 1)
        end = av + struct.unpack_from('>I', d, av)[0]
        splice(d, end, 0, clap, parents(d, av + 8))
    if 'tkhd' in parts:
        for s_, c, e in find(bytes(d), 0, len(d), ['moov', 'trak']):
            for hs, hc, he in find(bytes(d), c, e, ['tkhd']):
                if struct.unpack_from('>I', d, he - 8)[0]:
                    struct.pack_into('>II', d, he - 8, w << 16, h << 16)
    assert d.find(b'moov') > struct.unpack_from('>I', d, d.find(b'stco') + 16)[0]
    return bytes(d)


SETS = [  # 文件号, 说明, 改哪几处, 宽, 高
    (9901, '原片（对照）', (), 1920, 1080),
    (9902, '6:7 只加 clap', ('clap',), 924, 1080),
    (9903, '6:7 只改 tkhd 宽高', ('tkhd',), 924, 1080),
    (9904, '6:7 只改 SPS 裁切（左右裁）', ('sps',), 924, 1080),
    (9905, '6:7 V12 全套（SPS + clap + tkhd）', ('sps', 'clap', 'tkhd'), 924, 1080),
    (9906, '2.35:1 只改 SPS 裁切（上下裁）', ('sps',), 1920, 816),
    (9907, '2.35:1 V12 全套', ('sps', 'clap', 'tkhd'), 1920, 816),
    (9908, '6:7 SPS + clap（tkhd 原样）', ('sps', 'clap'), 924, 1080),
]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    lines = []
    for no, desc, parts, w, h in SETS:
        data = make(parts, w, h)
        p = OUT / f'R000{no}.MOV'
        p.write_bytes(data)
        lines.append(f'R000{no}.MOV  {desc}  sha256 {hashlib.sha256(data).hexdigest()[:16]}')
    (OUT / '说明.txt').write_text('相机回放逐个看，记下哪几个画面花了：\n' + '\n'.join(lines) + '\n')
    print('\n'.join(lines))


if __name__ == '__main__':
    main()
