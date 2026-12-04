"""GR1 胶片配方 G2P2（4384 字节）的解码和求值。

格式（对照 AWWW V30 留存的 13 张 64³ 查色图反推，见 reports/stage4-color.md）：
  0x000  "G2P2"
  0x004  u16 BE 4（曲线条数）、u16 0；之后 24 字节，27 卷是三组 (u32 LE 1, u32 LE 0)，L29 不同（见 HEADER_L29）
  0x020  4 条曲线 × 1024 个 u8：输入 0..1 等分 1024 点 → 输出 0..255
         第 0 条是恒等（所有文件都是），第 1/2/3 条分别作用在 R/G/B 上
  0x1020 "G2LM"，u8 0、u8 14、u8 12（分区数）、u8 20（选择表长度）
  0x1028 20 字节选择表 0,1,2,2,2,3,4,5,5,5,6,7,8,8,8,9,10,11,11,11（和 GR IV 色相分区一样；求值时用不到）
  0x1040 12 个 3×3 矩阵，s16 大端，Q10（1024 = 1.0），每行和为 1024
  0x1118 补零到 4384

求值（sRGB 全范围，0..1）：
  1. 输入颜色按 BT.601 算 Cb = 0.564(B−Y)、Cr = 0.713(R−Y)，色相角 = atan2(Cr, Cb)，0°–360°；
  2. 按 EDGES 分成 12 区（大体每 30° 一区，第二、四象限的边界偏几度），用该区的矩阵乘输入 RGB，结果截到 0..1；
  3. R/G/B 各过自己那条曲线（线性插值），得到 0..255。
灰色（Cb=Cr=0）落在第 0 区，但每个矩阵行和都是 1，所以灰色经过矩阵不变。
"""
import struct
from pathlib import Path

import numpy as np

SIZE = 4384
# 头部 0x04..0x1F 只见过两种。27 卷是 HEADER_STD；只有 L29（电影黄）是 HEADER_L29，它的 12 个矩阵按 R,G,B 输入看是乱的，
# 输入先排成 (B,R,G) 再乘，对角线均值 0.92，和其他卷一样接近单位矩阵（其余 5 种排列都 ≤0.38）。所以推断这个头部
# 表示"输入通道重排"。L29 没有留存查色图，这一条是推断，没有逐像素验证。
HEADER_STD = '00040000010000000000000001000000000000000100000000000000'
HEADER_L29 = '00040000000000000100010000000000000001000000000000000000'


def parse(data):
    data = bytes(data)
    assert len(data) == SIZE and data[:4] == b'G2P2', '不是 G2P2'
    assert data[0x1020:0x1024] == b'G2LM', '缺 G2LM 段'
    curves = np.frombuffer(data[0x20:0x1020], np.uint8).reshape(4, 1024).astype(float)
    sectors, nsel = data[0x1026], data[0x1027]
    assert sectors == 12 and nsel == 20
    mats = np.array(struct.unpack('>108h', data[0x1040:0x1118]), float).reshape(12, 3, 3) / 1024
    header = data[4:0x20].hex()
    if header == HEADER_STD:
        perm = (0, 1, 2)
    elif header == HEADER_L29:
        perm = (2, 0, 1)
    else:
        raise ValueError(f'没见过的 G2P 头部 {header}')
    mats = mats @ np.eye(3)[list(perm)]          # 把输入通道重排折算进矩阵，之后一律按 R,G,B 输入求值
    return dict(curves=curves, selectors=list(data[0x1028:0x1028 + nsel]), mats=mats,
                header=header, perm=perm, version=data[0x1025])


def load(path):
    return parse(Path(path).read_bytes())


# 12 区的起始角（度）。逐条对 13 张查色图拟合（步长 0.2°）：轴向的 0/90/180/270 和第一、三象限是 30° 整倍，
# 第二、四象限的四条偏了 5–7°，和 GR IV 色相分区边界（112.0、142.8、306.0、326.5，FINDINGS §30b）接近但不完全相同。
EDGES = np.array([0, 30, 60, 90, 112.6, 145, 180, 210, 240, 270, 305, 325])


def hue_sector(rgb):
    y = rgb @ np.array([.299, .587, .114])
    cb = .564 * (rgb[..., 2] - y)
    cr = .713 * (rgb[..., 0] - y)
    hue = np.degrees(np.arctan2(cr, cb)) % 360
    return np.searchsorted(EDGES, hue, side='right') - 1


def apply(p, rgb):
    """rgb: (..., 3) 0..1 sRGB → (..., 3) 0..255（浮点）"""
    rgb = np.asarray(rgb, float)
    flat = rgb.reshape(-1, 3)
    m = p['mats'][hue_sector(flat)]
    x = np.clip(np.einsum('nij,nj->ni', m, flat), 0, 1)
    out = np.stack([np.interp(x[:, k] * 1023, np.arange(1024), p['curves'][k + 1]) for k in range(3)], -1)
    return out.reshape(rgb.shape)


def hald8_input():
    """64³ 查色图（512×512，Hald 8 级排列）对应的输入颜色"""
    i = np.arange(512 * 512)
    return (np.stack([i % 64, (i // 64) % 64, i // 4096], -1) / 63).reshape(512, 512, 3)


def write_cube(p, path, n=33):
    """导出 .cube（红色变化最快），给后面拟合 IIIx 参数用"""
    g = np.linspace(0, 1, n)
    b, gg, r = np.meshgrid(g, g, g, indexing='ij')
    rgb = np.stack([r, gg, b], -1).reshape(-1, 3)
    out = apply(p, rgb) / 255
    with open(path, 'w') as fh:
        fh.write(f'LUT_3D_SIZE {n}\n')
        np.savetxt(fh, out, fmt='%.6f')


if __name__ == '__main__':
    import sys
    from PIL import Image
    # 用法：g2p.py <G2P 所在目录> <输出目录>：每卷写一张 64³ 查色图 PNG 和一个 33³ .cube
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    dst.mkdir(parents=True, exist_ok=True)
    inp = hald8_input()
    for f in sorted(src.glob('L*.G2P')):
        p = load(f)
        Image.fromarray(np.round(apply(p, inp)).clip(0, 255).astype(np.uint8)).save(dst / f'{f.stem}.png')
        write_cube(p, dst / f'{f.stem}.cube')
    print('写出', len(list(dst.glob('*.cube'))), '卷')
