"""补的四卷胶片的色彩目标（33³ CUBE，sRGB 全范围进出），给 tools/iiix_fit.py 拟合用。输出 work/g2p_new/Lnn.cube。

L35 Fujicolor C200：Andrea Volpato 的 spektrafilm v0.3.3，fujifilm_c200 负片 + fujifilm_crystal_archive_typeii 相纸，
  参数和 GR1 V33 的 L04 Superia 400 完全一样（GRLife-GR1-Research/work/v30/film/build_profiles.py simulate()）。
  CC BY-SA 4.0（SPEKTRAFILM_LICENSE.txt），衍生数据同许可。要用 spektrafilm 的运行环境：
    PYTHONPATH=/private/tmp/gr1-cinema/deps:/private/tmp/gr1-cinema/spektrafilm-0.3.3/src  codex python 3.12
  （命令见 main 的 --c200）。
L32 HP5 Plus 400 / L33 T-MAX 400 / L34 Acros 100 II（默认，2026-11-25 起）：RawTherapee Film Simulation Collection 2015-09-20
  的 HaldCLUT（Pat David、Pavlov Dmitry、Michael Ezra，CC BY-SA 4.0，和 L18 TRI-X 同一来源），cedeber/hald-clut
  提交 3b3180f82d4dcea1e6e8c5648473539a910d7f49 的 HaldCLUT/Film Simulation/Black and White/ 下
  Ilford/Ilford HP5 Plus 400.png、Kodak/Kodak T-Max 400.png、Fuji/Fuji Neopan Acros 100.png，
  存在 work/haldclut_bw/（SHA-256 见 SOURCE.txt）。12 级 Hald（144³，R 最快），三线性插值采到 33³。衍生数据同许可。
--provisional：之前本项目自建的暂定模型（只留作对照）：线性 RGB 按感色性混成亮度 → 影调曲线。
    HP5：标准全色，低反差、暗部抬起、高光柔（宽容度大）；
    T-MAX：全色偏蓝一点，中等反差、灰阶干净；
    Acros：红敏感低一点（红色和蓝天都偏暗），暗部更深、中间调略硬。
"""
import sys
from pathlib import Path

import numpy as np

LAB = Path(__file__).resolve().parents[1]
OUT = LAB / 'work/g2p_new'
N = 33


def grid():
    b, g, r = np.meshgrid(*([np.linspace(0, 1, N)] * 3), indexing='ij')
    return np.stack([r, g, b], -1).reshape(-1, 3)      # R 变化最快，和 build_profiles / .cube 一致


def write(path, values):
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, 'w') as h:
        h.write(f'LUT_3D_SIZE {N}\n')
        np.savetxt(h, np.clip(values, 0, 1).reshape(-1, 3), fmt='%.8f')


def to_lin(s):
    return np.where(s <= .04045, s / 12.92, ((s + .055) / 1.055) ** 2.4)


def to_srgb(l):
    l = np.clip(l, 0, 1)
    return np.where(l <= .0031308, l * 12.92, 1.055 * l ** (1 / 2.4) - .055)


def tone(y, contrast, toe, shoulder, black):
    """y 线性亮度 → sRGB 值。contrast：中间调斜率（log 域，1 = 不变）；toe：暗部压 / 抬；shoulder：高光滚降；black：最低值"""
    e = np.log2(np.maximum(y, 1e-5) / .18) * contrast           # 以 18% 灰为中心
    v = .18 * 2 ** e
    v = v / (1 + v * shoulder)                                   # 高光滚降
    v = v * (1 + shoulder)
    v = np.where(v < .05, v * (1 + toe * (1 - v / .05)), v)      # 暗部趾部
    return np.clip(black + (1 - black) * to_srgb(v), 0, 1)


BW = {
    32: dict(w=(.30, .59, .11), contrast=.88, toe=.35, shoulder=.35, black=.025),   # HP5 Plus 400
    33: dict(w=(.25, .58, .17), contrast=1.0, toe=.0, shoulder=.2, black=.012),     # T-MAX 400
    34: dict(w=(.20, .62, .18), contrast=1.08, toe=-.25, shoulder=.15, black=.0),   # Acros 100 II
}


def bw(n):
    p = BW[n]
    s = grid()
    y = to_lin(s) @ np.array(p['w'])
    v = tone(y, p['contrast'], p['toe'], p['shoulder'], p['black'])
    # 归一：白进白出（曲线顶端对齐 1）
    top = tone(np.array([1.0]), p['contrast'], p['toe'], p['shoulder'], p['black'])[0]
    v = np.clip(v / top, 0, 1)
    return np.repeat(v[:, None], 3, 1)


HALD = {32: 'L32_HP5_Plus_400.png', 33: 'L33_T-Max_400.png', 34: 'L34_Neopan_Acros_100.png'}


def hald(n):
    from PIL import Image
    a = np.asarray(Image.open(LAB / 'work/haldclut_bw' / HALD[n]).convert('RGB'), float) / 255
    L = round(a.shape[0] ** (2 / 3))                     # 1728 → 144
    assert L ** 3 == a.shape[0] * a.shape[1]
    lut = a.reshape(L, L, L, 3)                          # [b, g, r]
    x = grid() * (L - 1)
    i0 = np.clip(np.floor(x).astype(int), 0, L - 2)
    f = x - i0
    out = 0
    for dr in (0, 1):
        for dg in (0, 1):
            for db in (0, 1):
                w = ((f[:, 0] if dr else 1 - f[:, 0]) * (f[:, 1] if dg else 1 - f[:, 1]) * (f[:, 2] if db else 1 - f[:, 2]))
                out = out + w[:, None] * lut[i0[:, 2] + db, i0[:, 1] + dg, i0[:, 0] + dr]
    return out


def c200():
    from spektrafilm.runtime.params_builder import digest_params, init_params
    from spektrafilm.runtime.pipeline import SimulationPipeline
    params = init_params(film_profile='fujifilm_c200', print_profile='fujifilm_crystal_archive_typeii')
    params.debug.lut_mode = True
    params.io.scan_film = False
    params.io.input_color_space = params.io.output_color_space = 'sRGB'
    params.io.input_cctf_decoding = params.io.output_cctf_encoding = True
    params.settings.use_scanner_lut = False
    sim = SimulationPipeline(digest_params(params))
    v = sim.process(grid().reshape(N * N, N, 3).astype('float32'))
    v = np.asarray(v, float).reshape(-1, 3)
    assert np.isfinite(v).all()
    return np.clip(v, 0, 1)


if __name__ == '__main__':
    if '--c200' in sys.argv:
        write(OUT / 'L35.cube', c200())
        print('L35 C200 写好')
    elif '--provisional' in sys.argv:
        for n in BW:
            write(OUT / f'L{n}.cube', bw(n))
            print(f'L{n} 暂定黑白写好')
    else:
        for n in HALD:
            v = hald(n)
            write(OUT / f'L{n}.cube', v)
            print(f'L{n} ← {HALD[n]}，通道最大差 {np.ptp(v, 1).max():.4f}，范围 {v.min():.3f}–{v.max():.3f}')
