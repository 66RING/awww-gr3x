"""V11 质感出图（在 tools/tex_model10.py 上改，V10 那份不动；reports/v11-plan.md 第 6–8 节）：
  · 时间戳照机主给的真胶片参考图复刻：不跟相机方向转（像胶片日期后背一样固定在画面右下）、按裁切后画面短边算：
    字高 2.5%、末位右边离右边 18.7%、字底离下边 9.0%；七段数码直立、段间细缝；前面两小竖 "；橙色 (224,152,75)、芯 (240,189,97)；
  · 暗角三档（弱 0.22 / 中 0.38 / 强 0.55 = 四角亮度降低的比例，按裁切后画面算，四角一样暗；中心 35% 半径以内不动）；
    顺序：画幅 → 红晕 → HDF → 暗角 → 时间戳 → 颗粒（日期是机背打上去的，不吃镜头暗角）。
以下是 V10 的说明：
V10 质感出图（在 tools/tex_model9.py 上改，V9 那份不动）：参数、查找表、颗粒纹理，以及和 src/tex_fx10.c 逐位一致的参考模型。
V10 只改颗粒纹理和颗粒幅度曲线（机主 V9 真机："颗粒太硬……应该按胶片本身那种质感去做"，对照图 tools/grain_compare10.py），
算法、表的布局都和 V9 相同。以下是 V9 的说明：

出图位置：JpegEncodeMacroProcess::Execute 发编码请求前（0x535048E4，src/v9_film.s 的 jpeg_hook → jpeg_tex → tex_run）。
处理对象：主图（配置 +0x3C）和同比例、宽 ≥ 320 的其他图（配置 +0x40/+0x44/+0x48：机内预览图等；带黑边的 160x120 缩略图比例不同，不动）。
每张图的顺序：画幅黑边 → 红晕（只 800T / 400D）→ HDF 柔光 → 时间戳 → 颗粒（黑边以外的"有效画面"里做）。

  · 画幅：遮幅（黑边，Y=0、CbCr=128），图像尺寸不变；4:3 / 1:1 / 2.35:1 / 16:9 / 4:5 / 6:7 / 65:24，3:2 = 不处理。
  · 颗粒：256x256 的颗粒纹理（高斯白噪声做周期高斯模糊 σ=1.3 像素、标准差 32），每 128x128 一块随机错位取样；
    幅度按亮度加权（中灰最大、两端 0.3 倍），中灰处标准差 弱 6 / 中 10 / 强 16 级（0..255；V8 是 4 / 7 / 11、σ=0.9）；只改 Y。
  · HDF 柔光（黑柔焦镜的高光晕开）：高光图（阈值以上平方映射）缩小成格子图 → 三遍横向 + 三遍纵向盒式模糊（近似高斯）
    → 双线性放大后按"滤色"叠到 Y 上，再整体抬一点暗部（杂光）；只改 Y。V9：半径 1.5 / 2.5 / 4%（V8 0.45–1%）、阈值更低、更强。
  · 红晕（CineStill 800T / 400D，胶片号 10 / 36，和质感档位无关）：接近过曝的高光做格子图、模糊；每个像素
    "周围比自己亮多少"按曲线换成强度 w，CbCr 往红橙拉、Y 稍加亮——亮灯周围一圈红光，灯芯本身不染。
  · 时间戳：橙色七段数码（向右斜 7°，带一圈光晕），印在有效画面"转正以后"的右下角（按相机方向：竖拍时字也是正的）；
    '26 11 27 或 '26 11 27  18:30；大小按整幅短边的 4.6%。
表文件 src/tex_tables10.bin（汇编里 .incbin，C 里按偏移取）：
  +0       颗粒纹理 256x256 s8
  +65536   颗粒幅度 3 档 x 256 s16（按 Y 取）
  +67072   HDF 高光映射 3 档 x 256 u8
  +67840   HDF 抬暗部 3 档 x 256 u8
  +68608   红晕高光映射 256 u8
  +68864   红晕强度曲线 256 u8
  +69120   参数 u16 x 16：HDF 强度 3、HDF 半径 3、红晕半径、红晕加亮、红晕 Cb、Cr
用法：.venv/bin/python -I tools/tex_model10.py   → 重新生成 src/tex_tables10.bin 并打印摘要
"""
import math
import sys
from pathlib import Path

import numpy as np

LAB = Path(__file__).resolve().parents[1]
TABLES = LAB / 'src/tex_tables11.bin'

T_TILE, T_K, T_H, T_LIFT = 0, 65536, 65536 + 1536, 65536 + 2304
T_HALO, T_HALOW, T_PAR = 65536 + 3072, 65536 + 3328, 65536 + 3584
T_VIG = T_PAR + 32                     # V11：暗角增益 3 档 x 1024 u16（/256，按 r² 取）
T_LEN = T_VIG + 3 * 1024 * 2
WORK_LEN = 98304
MAP_CAP = WORK_LEN - 4096

TILE_STD = 32
HDF_T = (160, 135, 110)               # 高光阈值
HDF_S = (150, 210, 256)               # 晕光强度 /256
HDF_SIG = (200, 320, 500)             # 晕开半径（高斯 σ），有效画面长边的万分之几
HDF_LIFT = (5, 10, 16)                 # 暗部抬升（Y 级）
HALO_T0, HALO_T1 = 232, 250           # 红晕：高光映射从 T0 起、到 T1 满
HALO_SIG = 110                        # 红晕半径（长边的万分之几）
HALO_WMAX, HALO_F0 = 120, 40.0        # 红晕强度曲线 w = WMAX * (1 - exp(-f / F0))，f = 周围比自己亮多少
HALO_YL = 90                          # 红晕加亮 /256
HALO_RGB = (255, 96, 48)              # 红晕颜色
ASPECT = ((3, 2), (4, 3), (1, 1), (47, 20), (16, 9), (4, 5), (6, 7), (65, 24))
STAMP_RGB = (224, 152, 75)            # V11：参考图主体色
STAMP_CORE_RGB = (240, 189, 97)       # 参考图字芯最亮处
VIG_S = (0.22, 0.38, 0.55)            # 暗角：四角亮度降低的比例
SEG7 = (0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F)
APOS, COLON, BLANK, GAP = 10, 11, 12, 13
U32 = 0xFFFFFFFF


def ycc(rgb):
    r, g, b = rgb
    y = 0.299 * r + 0.587 * g + 0.114 * b
    return (int(round(y)), int(round(128 + (b - y) / 1.772)), int(round(128 + (r - y) / 1.402)))


STAMP_YCC = ycc(STAMP_RGB)            # JFIF 全范围，CbCr 平面里 Cb 在偶数字节
STAMP_CORE_YCC = ycc(STAMP_CORE_RGB)
HALO_YCC = ycc(HALO_RGB)
PAR = tuple(HDF_S) + tuple(HDF_SIG) + (HALO_SIG, HALO_YL, HALO_YCC[1], HALO_YCC[2]) + (0,) * 6
assert len(PAR) == 16 and max(HDF_S) <= 256 and HALO_YL <= 256


# ---------------------------------------------------------------- 表
GRAIN_V10 = 'B'                        # 机主选的候选（2026-11-28 机主：先改颗粒 B；tools/grain_compare10.py）
GRAIN_SET = {                          # (细颗粒 σ, 团簇 σ, 团簇方差占比, 压尖峰, 中灰标准差 弱 / 中 / 强)
    'A': (0.9, 1.6, 0.30, 2.4, (5.0, 8.0, 12.0)),
    'B': (1.05, 1.5, 0.25, 2.2, (5.0, 8.0, 13.0)),
}
GRAIN_STD = GRAIN_SET[GRAIN_V10][4]


def _blur_noise(rng, sigma):
    n = rng.standard_normal((256, 256))
    f = np.fft.fftfreq(256)
    g = np.exp(-2 * (math.pi * sigma) ** 2 * (f[:, None] ** 2 + f[None, :] ** 2))
    t = np.real(np.fft.ifft2(np.fft.fft2(n) * g))
    return t / t.std()


def grain_tile(seed=20261128):
    """细颗粒 + 少量团簇两层按方差混合，tanh 压圆尖峰（没有孤立的亮 / 暗点），再归一到标准差 TILE_STD"""
    fine, clump, wc, soft, _ = GRAIN_SET[GRAIN_V10]
    rng = np.random.default_rng(seed)
    a, b = _blur_noise(rng, fine), _blur_noise(rng, clump)
    t = math.sqrt(1 - wc) * a + math.sqrt(wc) * b
    t = np.tanh(t / soft) * soft
    t = t / t.std() * TILE_STD
    return np.clip(np.round(t), -127, 127).astype(np.int8)


def grain_curve():
    """颗粒幅度随亮度：峰在 u≈0.4（中间偏暗），亮部收得快（负片冲印后高光干净），暗部留一点"""
    u = np.arange(256) / 255
    c = np.exp(-((u - 0.40) / 0.28) ** 2)
    c = c * (1 - 0.6 * np.clip((u - 0.6) / 0.4, 0, 1))
    return 0.2 + 0.95 * c / c.max() * 1.2


def vig_curve(sv):
    """按 q = r²（0 中心 … 1 角，1024 格）给增益 /256：r < 0.35 不动，往外 smoothstep^1.15 压暗，角上 1 - s（tools/vignette_preview11.py）"""
    r = np.sqrt(np.arange(1024) / 1023)
    t = np.clip((r - 0.35) / 0.65, 0, 1)
    return np.round(256 * (1 - sv * (t * t * (3 - 2 * t)) ** 1.15)).astype(np.int64)


def tables():
    out = bytearray(T_LEN)
    out[T_TILE:T_TILE + 65536] = grain_tile().tobytes()
    y = np.arange(256)
    wl = grain_curve()
    for k, s in enumerate(GRAIN_STD):
        K = np.round(4096 * s * wl / TILE_STD).astype('<i2')
        out[T_K + k * 512:T_K + (k + 1) * 512] = K.tobytes()
    for k, t in enumerate(HDF_T):
        h = np.round(255 * np.clip((y - t) / (255 - t), 0, 1) ** 2).astype(np.uint8)
        out[T_H + k * 256:T_H + (k + 1) * 256] = h.tobytes()
    for k, lift in enumerate(HDF_LIFT):
        lt = (lift + (y * (255 - lift) + 127) // 255).astype(np.uint8)
        out[T_LIFT + k * 256:T_LIFT + (k + 1) * 256] = lt.tobytes()
    hh = np.round(255 * np.clip((y - HALO_T0) / (HALO_T1 - HALO_T0), 0, 1)).astype(np.uint8)
    out[T_HALO:T_HALO + 256] = hh.tobytes()
    hw = np.round(HALO_WMAX * (1 - np.exp(-y / HALO_F0))).astype(np.uint8)
    out[T_HALOW:T_HALOW + 256] = hw.tobytes()
    out[T_PAR:T_PAR + 32] = np.array(PAR, '<u2').tobytes()
    for k, sv in enumerate(VIG_S):
        out[T_VIG + k * 2048:T_VIG + (k + 1) * 2048] = vig_curve(sv).astype('<u2').tobytes()
    return bytes(out)


def load_tables():
    b = TABLES.read_bytes()
    tile = np.frombuffer(b, np.int8, 65536, T_TILE).reshape(256, 256)
    K = np.frombuffer(b, '<i2', 768, T_K).reshape(3, 256).astype(np.int64)
    H = np.frombuffer(b, np.uint8, 768, T_H).reshape(3, 256)
    LT = np.frombuffer(b, np.uint8, 768, T_LIFT).reshape(3, 256)
    HH = np.frombuffer(b, np.uint8, 256, T_HALO)
    HW = np.frombuffer(b, np.uint8, 256, T_HALOW).astype(np.int64)
    P = [int(v) for v in np.frombuffer(b, '<u2', 16, T_PAR)]
    VG = np.frombuffer(b, '<u2', 3072, T_VIG).reshape(3, 1024).astype(np.int64)
    return tile, K, H, LT, HH, HW, P, VG


# ---------------------------------------------------------------- 小工具（和 C 一样的整数运算）
def mix(h):
    h &= U32
    h ^= h >> 15
    h = (h * 0x2C1B3C6D) & U32
    h ^= h >> 12
    h = (h * 0x297A2D39) & U32
    h ^= h >> 15
    return h


def seed_of(t):
    y, mo, d, h, mi, s, ms = t
    a = (y * 535680 + mo * 44640 + d * 1440 + h * 60 + mi) & U32
    b = (s * 1000 + ms + 0x1234567) & U32
    return mix(a) ^ mix(b)


def a256_of(w, wmain):
    v = math.isqrt((w << 16) // wmain)
    return max(64, min(256, v))


def active_rect(w, h, a):
    if a <= 0 or a > 7:
        return 0, 0, w, h
    rn, rd = ASPECT[a]
    if w * rd > h * rn:
        nw = ((h * rn * 2 + rd) // (2 * rd)) & ~1
        if nw < w:
            return ((w - nw) // 2) & ~1, 0, nw, h
    else:
        nh = ((w * rd * 2 + rn) // (2 * rn)) & ~1
        if nh < h:
            return 0, ((h - nh) // 2) & ~1, w, nh
    return 0, 0, w, h


# ---------------------------------------------------------------- 各项效果（Y: (h, w) uint8，C: (ch, w) uint8，原地改）
def bars(Y, C, fmt, rect):
    x0, y0, aw, ah = rect
    h, w = Y.shape
    keep = np.zeros((h, w), bool)
    keep[y0:y0 + ah, x0:x0 + aw] = True
    Y[~keep] = 0
    ck = keep if fmt == 1 else keep[::2]
    C[~ck] = 128


def hdf_cell(aw, ah):
    for c in range(2, 65):
        mw, mh = -(-aw // c), -(-ah // c)
        if mw * mh <= MAP_CAP and mw <= 1024 and mh <= 2048:
            return c, mw, mh
    return 0, 0, 0


def hdf_radius(sig, longside, c):
    s16 = (sig * longside * 16) // (10000 * c)
    v = s16 * s16
    best, bd = 1, None
    for r in range(1, 65):
        t = 256 * r * (r + 1)
        d = abs(t - v)
        if bd is None or d < bd:
            best, bd = r, d
    return best


def box_pass(M, r, axis):
    """零延拓、窗口 2r+1、(和 + 半窗) // 窗"""
    win = 2 * r + 1
    a = np.moveaxis(M.astype(np.int64), axis, -1)
    n = a.shape[-1]
    p = np.concatenate([np.zeros(a.shape[:-1] + (r + 1,), np.int64), a, np.zeros(a.shape[:-1] + (r,), np.int64)], -1)
    cs = np.cumsum(p, -1)
    s = cs[..., win:win + n] - cs[..., :n]
    return np.moveaxis((s + win // 2) // win, -1, axis)


def interp_axis(n, c, m):
    """像素 0..n-1 → (格子下标 i0, 权重 f /256)；超出两端夹住（f=0）"""
    den = 2 * c
    num = 2 * np.arange(n) + 1 - c
    i0 = np.where(num > 0, num // den, 0)
    f = np.where(num > 0, ((num % den) * 256) // den, 0)
    over = i0 >= m - 1
    i0 = np.where(over, m - 1, i0)
    f = np.where(over, 0, f)
    return i0, f


def hl_map(A, Htab, c, mw, mh, r):
    """高光格子图（每格隔行隔列取样 Htab[Y] 的平均）+ 三遍横向、三遍纵向盒式模糊"""
    ah, aw = A.shape
    hl = Htab[A].astype(np.int64)
    sub = (((np.arange(ah) % c) % 2 == 0)[:, None] & ((np.arange(aw) % c) % 2 == 0)[None, :]).astype(np.int64)
    S = np.add.reduceat(np.add.reduceat(hl * sub, np.arange(0, ah, c), 0), np.arange(0, aw, c), 1)
    N = np.add.reduceat(np.add.reduceat(sub, np.arange(0, ah, c), 0), np.arange(0, aw, c), 1)
    M = (S + N // 2) // N
    for _ in range(3):
        M = box_pass(M, r, 1)
    for _ in range(3):
        M = box_pass(M, r, 0)
    return M


def upsample(M, ah, aw, c, mw, mh, s256=256):
    """格子图双线性放大到 ah x aw（0..255）；纵向插值以后每格先乘强度 s256 / 256（V11 提速：HDF 的强度不再每像素乘）"""
    j0, fy = interp_axis(ah, c, mh)
    i0, fx = interp_axis(aw, c, mw)
    j1 = np.minimum(j0 + 1, mh - 1)
    i1 = np.minimum(i0 + 1, mw - 1)
    V = ((M[j0] * (256 - fy)[:, None] + M[j1] * fy[:, None]) * s256) >> 8
    return (V[:, i0] * (256 - fx)[None, :] + V[:, i1] * fx[None, :]) >> 16


def hdf(Y, rect, level, H, LT, P, info=None):
    x0, y0, aw, ah = rect
    k = level - 1
    c, mw, mh = hdf_cell(aw, ah)
    if not c:
        return
    A = Y[y0:y0 + ah, x0:x0 + aw]
    r = hdf_radius(P[3 + k], max(aw, ah), c)
    M = hl_map(A, H[k], c, mw, mh, r)
    G = upsample(M, ah, aw, c, mw, mh, P[k])
    a = A.astype(np.int64)
    d = ((255 - a) * G + 128) >> 8
    A[:] = LT[k][a + d]
    if info is not None:
        info.update(cell=c, mw=mw, mh=mh, r=r)


def halo(Y, C, fmt, rect, HH, HW, P, info=None):
    x0, y0, aw, ah = rect
    c, mw, mh = hdf_cell(aw, ah)
    if not c:
        return
    A = Y[y0:y0 + ah, x0:x0 + aw]
    r = hdf_radius(P[6], max(aw, ah), c)
    g = upsample(hl_map(A, HH, c, mw, mh, r), ah, aw, c, mw, mh)
    a = A.astype(np.int64)
    f = g - HH[a].astype(np.int64)
    w = np.where(f > 0, HW[np.clip(f, 0, 255)], 0)
    if fmt == 1:
        wc, rows = w[:, 0::2], slice(y0, y0 + ah)
    else:
        wc, rows = w[0::2, 0::2], slice(y0 // 2, (y0 + ah) // 2)
    cb = C[rows, x0:x0 + aw:2].astype(np.int64)
    cr = C[rows, x0 + 1:x0 + aw:2].astype(np.int64)
    C[rows, x0:x0 + aw:2] = cb + (((P[8] - cb) * wc + 128) >> 8)
    C[rows, x0 + 1:x0 + aw:2] = cr + (((P[9] - cr) * wc + 128) >> 8)
    A[:] = a + (((255 - a) * w * P[7] + 32768) >> 16)
    if info is not None:
        info.update(halo_r=r, halo_px=int((w > 0).sum()))


def grain(Y, rect, level, a256, seed, tile, K):
    x0, y0, aw, ah = rect
    Kl = K[level - 1]
    A = Y[y0:y0 + ah, x0:x0 + aw]
    a = A.astype(np.int64)
    t = np.zeros_like(a)
    for by in range(0, ah, 128):
        for bx in range(0, aw, 128):
            h = mix(seed ^ (((bx >> 7) * 0x9E3779B1) & U32) ^ (((by >> 7) * 0x85EBCA77) & U32))
            ox, oy = h & 255, (h >> 8) & 255
            ye, xe = min(by + 128, ah), min(bx + 128, aw)
            yy = (np.arange(by, ye) + oy) & 255
            xx = (np.arange(bx, xe) + ox) & 255
            t[by:ye, bx:xe] = tile[np.ix_(yy, xx)]
    d = (t * Kl[a] * a256 + (1 << 19)) >> 20
    A[:] = np.clip(a + d, 0, 255)


# ---------------------------------------------------------------- 时间戳
def stamp_glyphs(t, level):
    y, mo, d, h, mi = t[:5]
    """V11：月、日、时都补零（参考图 "25 05 28）"""
    g = [APOS, (y % 100) // 10, y % 10, GAP, mo // 10, mo % 10, GAP, d // 10, d % 10]
    if level == 2:
        g += [GAP, GAP, h // 10, h % 10, COLON, mi // 10, mi % 10]
    return g


def stamp_geo(dh):
    """V11（量自参考图）：H = 4 x 字高（四分之一像素）；字宽 0.60H、同组字距 1.03H、组间多空 0.64H；笔画半宽 0.05H（细笔画，照机主给的计算器屏幕数字）；字宽 0.56H；
    每段是两头 45° 斜切的长六边形（真七段数码管的样子），段端各缩 0.06H，相邻段之间留一道看得见的斜缝、两头是尖的（计算器那种，机主要求）；前面两小竖占 0.96H；冒号占 0.40H；光晕半径 = 笔画 + 0.30H"""
    H = 4 * dh
    r = max(2, H * 7 // 100)
    return dict(H=H, W=H * 63 // 100, r=r, k=max(1, H * 7 // 100),
                adv=H * 87 // 100, gap=H * 52 // 100,
                P=H * 70 // 100, PW=H * 58 // 100, CW=H * 40 // 100, RG=r + H * 30 // 100)


def layout(glyphs, g):
    X, wid, x = [], [], 0
    for c in glyphs:
        X.append(x)
        if c < 10 or c == BLANK:
            wid.append(g['W'])
            x += g['adv']
        elif c == GAP:
            wid.append(0)
            x += g['gap']
        elif c == APOS:
            wid.append(g['PW'])
            x += g['P']
        else:
            wid.append(g['CW'])
            x += g['CW']
    tw = X[-1] + wid[-1]
    return X, wid, tw


def glyph_d2(c, X, px, py, g):
    """px, py: 字形坐标（四分之一像素）数组 → 到这个字形各段中轴的最小距离平方"""
    BIG = np.int64(1) << 31
    r, H, W, k = g['r'], g['H'], g['W'], g['k']

    def dh(x1, x2, y):
        """横段：e = |dy| + 出头量（两端 45° 斜切）；返回 e²，和圆头版本同一套阈值"""
        out = np.where(px < x1, x1 - px, np.where(px > x2, px - x2, 0))
        e = np.abs(py - y) + out
        return e * e

    def dv(x, y1, y2):
        out = np.where(py < y1, y1 - py, np.where(py > y2, py - y2, 0))
        e = np.abs(px - x) + out
        return e * e
    best = np.full(px.shape, BIG, np.int64)
    if c < 10:
        m = SEG7[c]
        L, R, T, M, B = X + r, X + W - r, r, H // 2, H - r
        segs = [(1, dh, (L + k, R - k, T)), (2, dv, (R, T + k, M - k)), (4, dv, (R, M + k, B - k)),
                (8, dh, (L + k, R - k, B)), (16, dv, (L, M + k, B - k)), (32, dv, (L, T + k, M - k)),
                (64, dh, (L + k, R - k, M))]
        for bit, fn, args in segs:
            if m & bit:
                best = np.minimum(best, fn(*args))
    elif c == APOS:
        y1, y2 = H * 24 // 100, H * 46 // 100
        best = np.minimum(dv(X + H * 8 // 100, y1, y2), dv(X + H * 50 // 100, y1, y2))
    elif c == COLON:
        cx = X + g['CW'] // 2
        best = np.minimum(dv(cx, H * 30 // 100, H * 30 // 100), dv(cx, H * 72 // 100, H * 72 // 100))
    return best


STAMP_GLOW = 150                      # 光晕最浓处 /256（照计算器屏幕数字的辉光）


def stamp(Y, C, fmt, rect, t, level, info=None):
    """V11：印在有效画面（裁切后）的右下角，不跟相机方向转；大小、边距按有效画面短边"""
    x0, y0, aw, ah = rect
    yy, mo, day, hh, mi = t[:5]
    if not (2000 <= yy <= 2099 and 1 <= mo <= 12 and 1 <= day <= 31 and hh < 24 and mi < 60):
        return
    S = min(aw, ah)
    dh = (S * 25 + 500) // 1000
    if dh < 8:
        return
    g = stamp_geo(dh)
    glyphs = stamp_glyphs(t, level)
    X, wid, tw = layout(glyphs, g)
    RG, r = g['RG'], g['r']
    right, bottom = (S * 187 + 500) // 1000, (S * 90 + 500) // 1000
    ox = x0 + aw - right - (tw + 3) // 4
    oy = y0 + ah - bottom - dh
    if ox < x0 + dh or oy < y0 + dh:
        return
    ext = RG // 4 + 2
    bx0 = max(ox - ext, x0) & ~1
    by0 = max(oy - ext, y0) & ~1
    bx1 = (min(ox + (tw + 3) // 4 + ext, x0 + aw) + 1) & ~1
    by1 = (min(oy + dh + ext, y0 + ah) + 1) & ~1
    ys, xs = np.mgrid[by0:by1, bx0:bx1]
    qx = 4 * (xs - ox) + 2
    qy = 4 * (ys - oy) + 2
    best = np.full(qx.shape, np.int64(1) << 31)
    for c, Xk, wk in zip(glyphs, X, wid):
        if c in (GAP, BLANK):
            continue
        sel = (qx >= Xk - RG) & (qx <= Xk + wk + RG)
        if sel.any():
            best = np.where(sel, np.minimum(best, glyph_d2(c, Xk, qx, qy, g)), best)
    R1, R0, RC = r + 2, max(r - 2, 0), max(r // 2, 1)
    invc = (256 << 16) // (R1 * R1 - R0 * R0)
    invg = (256 << 16) // (RG * RG)
    invk = (256 << 16) // (RC * RC)
    a = np.where(best <= R0 * R0, 256, np.where(best >= R1 * R1, 0, ((R1 * R1 - best) * invc) >> 16))
    a = np.clip(a, 0, 256)
    tg = np.where(best >= RG * RG, 0, 256 - ((np.minimum(best, RG * RG) * invg) >> 16))
    tg = np.clip(tg, 0, 256)
    ag = (((tg * tg) >> 8) * tg) >> 8         # 三次方衰减：辉光边缘更柔、没有硬边
    w = 256 - (((256 - ((STAMP_GLOW * ag) >> 8)) * (256 - a)) >> 8)
    w = np.where(best >= RG * RG, 0, w)
    cw = np.where(best >= RC * RC, 0, np.clip(256 - ((best * invk) >> 16), 0, 256))
    (Yo, Cbo, Cro), (Yb, Cbb, Crb) = STAMP_YCC, STAMP_CORE_YCC
    blk = Y[by0:by1, bx0:bx1].astype(np.int64)
    yt = Yo + (((Yb - Yo) * cw) >> 8)
    Y[by0:by1, bx0:bx1] = blk + (((yt - blk) * w + 128) >> 8)
    if fmt == 1:
        wc = (w[:, 0::2] + w[:, 1::2] + 1) >> 1
        cc = (cw[:, 0::2] + cw[:, 1::2] + 1) >> 1
        crow = slice(by0, by1)
    else:
        wc = (w[0::2, 0::2] + w[0::2, 1::2] + w[1::2, 0::2] + w[1::2, 1::2] + 2) >> 2
        cc = (cw[0::2, 0::2] + cw[0::2, 1::2] + cw[1::2, 0::2] + cw[1::2, 1::2] + 2) >> 2
        crow = slice(by0 // 2, by1 // 2)
    cb = C[crow, bx0:bx1:2].astype(np.int64)
    cr = C[crow, bx0 + 1:bx1:2].astype(np.int64)
    cbt = Cbo + (((Cbb - Cbo) * cc) >> 8)
    crt = Cro + (((Crb - Cro) * cc) >> 8)
    C[crow, bx0:bx1:2] = cb + (((cbt - cb) * wc + 128) >> 8)
    C[crow, bx0 + 1:bx1:2] = cr + (((crt - cr) * wc + 128) >> 8)
    if info is not None:
        info.update(dh=dh, box=(bx0, by0, bx1, by1), origin=(ox, oy), text_w=(tw + 3) // 4)


# ---------------------------------------------------------------- 暗角（V11）
def vig_k(n):
    """1023 x 2^28 / (2 n²) 的整数近似（C 里只用 32 位除法）"""
    return (1023 << 18) // ((2 * n * n) >> 10)


def vignette(Y, C, fmt, rect, level, VG):
    """q = ((2x+1-中心x2)² / aw² + (2y+1-中心y2)² / ah²) / 2 → 1024 格；Y、CbCr 偏移都乘增益"""
    x0, y0, aw, ah = rect
    G = VG[level - 1]
    k1, k2 = vig_k(aw), vig_k(ah)
    xs = np.arange(x0, x0 + aw, dtype=np.int64)
    ys = np.arange(y0, y0 + ah, dtype=np.int64)
    dx = 2 * xs + 1 - (2 * x0 + aw)
    dy = 2 * ys + 1 - (2 * y0 + ah)
    cx = (dx * dx * k1) >> 28
    cy = (dy * dy * k2) >> 28
    idx = np.minimum(cy[:, None] + cx[None, :], 1023)
    g = G[idx]
    A = Y[y0:y0 + ah, x0:x0 + aw].astype(np.int64)
    gy = np.repeat(g[:, 0::2], 2, axis=1)[:, :aw]     # V11 优化：每对像素（相对 x0 偶数起）用左边那个点的增益
    Y[y0:y0 + ah, x0:x0 + aw] = (A * gy + 128) >> 8
    if fmt == 1:
        gc = g[:, 0::2]
        crow = slice(y0, y0 + ah)
    else:
        gc = g[0::2, 0::2]
        crow = slice(y0 // 2, (y0 + ah) // 2)
    for off in (0, 1):
        c = C[crow, x0 + off:x0 + aw:2].astype(np.int64)
        C[crow, x0 + off:x0 + aw:2] = 128 + (((c - 128) * gc + 128) >> 8)


# ---------------------------------------------------------------- 整张图
FILM_HALO = (10, 36)                  # CineStill 800T / 400D


def process(Y, C, fmt, lv, t, a256, seed, tabs, info=None, work_ok=True, film=0):
    """lv = (颗粒, HDF, 时间戳, 画幅, 暗角)；t = (年, 月, 日, 时, 分, 秒, 毫秒)；film = 胶片号（V11 起不再用相机方向）"""
    tile, K, H, LT, HH, HW, P, VG = tabs
    gr, hd, st, asp, vg = lv
    h, w = Y.shape
    rect = active_rect(w, h, asp)
    if info is not None:
        info['rect'] = rect
    if asp:
        bars(Y, C, fmt, rect)
    if film in FILM_HALO and work_ok:
        halo(Y, C, fmt, rect, HH, HW, P, info)
    if hd and work_ok:
        hdf(Y, rect, hd, H, LT, P, info)
    if vg:
        vignette(Y, C, fmt, rect, vg, VG)
    if st:
        stamp(Y, C, fmt, rect, t, st, info)
    if gr and work_ok:                   # V11：颗粒的预乘表放在工作区，没有工作区就不做（和 HDF 一样）
        grain(Y, rect, gr, a256, seed, tile, K)


def main():
    b = tables()
    old = TABLES.read_bytes() if TABLES.exists() else None
    TABLES.write_bytes(b)
    tile = grain_tile()
    print(f'{TABLES.relative_to(LAB)}：{len(b)} 字节', '（未变）' if old == b else '（已更新）')
    print(f'颗粒纹理：std {tile.std():.2f}，范围 {tile.min()}..{tile.max()}；相邻像素相关 '
          f'{np.corrcoef(tile[:, :-1].ravel(), tile[:, 1:].ravel())[0, 1]:.2f}')
    print('时间戳颜色 YCbCr', STAMP_YCC, '芯', STAMP_CORE_YCC)
    print('暗角 k(6000), k(4000), k(640)', vig_k(6000), vig_k(4000), vig_k(640))
    for a in range(8):
        print('画幅', a, ASPECT[a], active_rect(6000, 4000, a), active_rect(1920, 1280, a))
    for k in range(3):
        c, mw, mh = hdf_cell(6000, 4000)
        print('HDF', k + 1, '格子', c, (mw, mh), '盒半径', hdf_radius(HDF_SIG[k], 6000, c))
    print('红晕 盒半径', hdf_radius(HALO_SIG, 6000, hdf_cell(6000, 4000)[0]), '颜色 YCbCr', HALO_YCC, '参数', PAR)
    return 0


if __name__ == '__main__':
    sys.exit(main())
