"""V8 质感出图：参数、查找表、颗粒纹理，以及和 src/tex_fx.c 逐位一致的参考模型（numpy，全部整数运算）。

出图位置：JpegEncodeMacroProcess::Execute 发编码请求前（0x535048E4，src/v8_film.s 的 jpeg_hook → jpeg_tex → tex_run）。
处理对象：主图（配置 +0x3C）和同比例、宽 ≥ 320 的其他图（配置 +0x40/+0x44/+0x48：机内预览图等；带黑边的 160x120 缩略图比例不同，不动）。
每张图的顺序：画幅黑边 → HDF 柔光 → 时间戳 → 颗粒（黑边以外的"有效画面"里做）。

  · 画幅：遮幅（黑边，Y=0、CbCr=128），图像尺寸不变；4:3 / 1:1 / 2.35:1 / 16:9 / 4:5 / 6:7 / 65:24，3:2 = 不处理。
  · 颗粒：256x256 的颗粒纹理（高斯白噪声做周期高斯模糊 σ=0.9 像素、标准差 32），每 128x128 一块随机错位取样；
    幅度按亮度加权（中灰最大、两端 0.3 倍），中灰处标准差 弱 4 / 中 7 / 强 11 级（0..255）；只改 Y。
  · HDF 柔光（黑柔焦镜的高光晕开）：高光图（阈值以上平方映射）缩小成格子图 → 三遍横向 + 三遍纵向盒式模糊（近似高斯）
    → 双线性放大后按"滤色"叠到 Y 上，再整体抬一点暗部（杂光）；只改 Y（加的是中性光，CbCr 不变）。
  · 时间戳：橙色七段数码（向右斜 7°，带一圈光晕），印在有效画面右下角；'26 11 27 或 '26 11 27  18:30；
    大小按整幅短边的 4.6%（日期背相对机身固定，遮幅不改变字的大小）。
表文件 src/tex_tables.bin（汇编里 .incbin，C 里按偏移取）：
  +0       颗粒纹理 256x256 s8
  +65536   颗粒幅度 3 档 x 256 s16（按 Y 取）
  +67072   HDF 高光映射 3 档 x 256 u8
  +67840   HDF 抬暗部 3 档 x 256 u8
用法：.venv/bin/python -I tools/tex_model.py   → 重新生成 src/tex_tables.bin 并打印摘要
"""
import math
import sys
from pathlib import Path

import numpy as np

LAB = Path(__file__).resolve().parents[1]
TABLES = LAB / 'src/tex_tables.bin'

T_TILE, T_K, T_H, T_LIFT, T_LEN = 0, 65536, 65536 + 1536, 65536 + 2304, 65536 + 3072
WORK_LEN = 98304
MAP_CAP = WORK_LEN - 4096

TILE_STD = 32
GRAIN_STD = (4.0, 7.0, 11.0)          # 中灰处颗粒标准差（Y 级）
HDF_T = (180, 165, 150)               # 高光阈值
HDF_S = (77, 128, 192)                # 晕光强度 /256
HDF_SIG = (45, 70, 100)               # 晕开半径（高斯 σ），有效画面长边的万分之几
HDF_LIFT = (2, 4, 6)                  # 暗部抬升（Y 级）
ASPECT = ((3, 2), (4, 3), (1, 1), (47, 20), (16, 9), (4, 5), (6, 7), (65, 24))
STAMP_RGB = (255, 128, 36)
SEG7 = (0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F)
APOS, COLON, BLANK, GAP = 10, 11, 12, 13
U32 = 0xFFFFFFFF


def ycc(rgb):
    r, g, b = rgb
    y = 0.299 * r + 0.587 * g + 0.114 * b
    return (int(round(y)), int(round(128 + (b - y) / 1.772)), int(round(128 + (r - y) / 1.402)))


STAMP_YCC = ycc(STAMP_RGB)            # (155, 61, 199)：JFIF 全范围，CbCr 平面里 Cb 在偶数字节


# ---------------------------------------------------------------- 表
def grain_tile(seed=20261127, sigma=0.9):
    rng = np.random.default_rng(seed)
    n = rng.standard_normal((256, 256))
    f = np.fft.fftfreq(256)
    g = np.exp(-2 * (math.pi * sigma) ** 2 * (f[:, None] ** 2 + f[None, :] ** 2))
    t = np.real(np.fft.ifft2(np.fft.fft2(n) * g))
    t = t / t.std() * TILE_STD
    return np.clip(np.round(t), -127, 127).astype(np.int8)


def tables():
    out = bytearray(T_LEN)
    out[T_TILE:T_TILE + 65536] = grain_tile().tobytes()
    y = np.arange(256)
    u = y / 255
    wl = 0.3 + 2.8 * u * (1 - u)
    for k, s in enumerate(GRAIN_STD):
        K = np.round(4096 * s * wl / TILE_STD).astype('<i2')
        out[T_K + k * 512:T_K + (k + 1) * 512] = K.tobytes()
    for k, t in enumerate(HDF_T):
        h = np.round(255 * np.clip((y - t) / (255 - t), 0, 1) ** 2).astype(np.uint8)
        out[T_H + k * 256:T_H + (k + 1) * 256] = h.tobytes()
    for k, lift in enumerate(HDF_LIFT):
        lt = (lift + (y * (255 - lift) + 127) // 255).astype(np.uint8)
        out[T_LIFT + k * 256:T_LIFT + (k + 1) * 256] = lt.tobytes()
    return bytes(out)


def load_tables():
    b = TABLES.read_bytes()
    tile = np.frombuffer(b, np.int8, 65536, T_TILE).reshape(256, 256)
    K = np.frombuffer(b, '<i2', 768, T_K).reshape(3, 256).astype(np.int64)
    H = np.frombuffer(b, np.uint8, 768, T_H).reshape(3, 256)
    LT = np.frombuffer(b, np.uint8, 768, T_LIFT).reshape(3, 256)
    return tile, K, H, LT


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


def hdf(Y, rect, level, H, LT, info=None):
    x0, y0, aw, ah = rect
    k = level - 1
    c, mw, mh = hdf_cell(aw, ah)
    if not c:
        return
    A = Y[y0:y0 + ah, x0:x0 + aw]
    hl = H[k][A].astype(np.int64)
    sub = (((np.arange(ah) % c) % 2 == 0)[:, None] & ((np.arange(aw) % c) % 2 == 0)[None, :]).astype(np.int64)
    S = np.add.reduceat(np.add.reduceat(hl * sub, np.arange(0, ah, c), 0), np.arange(0, aw, c), 1)
    N = np.add.reduceat(np.add.reduceat(sub, np.arange(0, ah, c), 0), np.arange(0, aw, c), 1)
    M = (S + N // 2) // N
    r = hdf_radius(HDF_SIG[k], max(aw, ah), c)
    for _ in range(3):
        M = box_pass(M, r, 1)
    for _ in range(3):
        M = box_pass(M, r, 0)
    j0, fy = interp_axis(ah, c, mh)
    i0, fx = interp_axis(aw, c, mw)
    j1 = np.minimum(j0 + 1, mh - 1)
    i1 = np.minimum(i0 + 1, mw - 1)
    V = M[j0] * (256 - fy)[:, None] + M[j1] * fy[:, None]
    g = (V[:, i0] * (256 - fx)[None, :] + V[:, i1] * fx[None, :]) >> 16
    G = (g * HDF_S[k]) >> 8
    a = A.astype(np.int64)
    d = ((255 - a) * G + 128) >> 8
    A[:] = LT[k][a + d]
    if info is not None:
        info.update(cell=c, mw=mw, mh=mh, r=r)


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
    g = [APOS, (y % 100) // 10, y % 10, GAP, mo // 10 if mo >= 10 else BLANK, mo % 10, GAP,
         d // 10 if d >= 10 else BLANK, d % 10]
    if level == 2:
        g += [GAP, GAP, h // 10 if h >= 10 else BLANK, h % 10, COLON, mi // 10, mi % 10]
    return g


def stamp_geo(dh):
    H = 4 * dh
    return dict(H=H, W=H * 55 // 100, r=max(4, H * 7 // 100), k=H * 5 // 100, adv=H * 78 // 100,
                gap=H * 40 // 100, P=H * 34 // 100, RG=max(4, H * 7 // 100) + H * 28 // 100)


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
        else:
            wid.append(g['P'])
            x += g['P']
    tw = X[-1] + wid[-1]
    return X, wid, tw


def glyph_d2(c, X, px, py, g):
    """px, py: 正片坐标（四分之一像素）数组 → 到这个字形各段中轴的最小距离平方"""
    BIG = np.int64(1) << 31
    r, H, W, k = g['r'], g['H'], g['W'], g['k']

    def dh(x1, x2, y):
        dx = np.where(px < x1, x1 - px, np.where(px > x2, px - x2, 0))
        dy = py - y
        return dx * dx + dy * dy

    def dv(x, y1, y2):
        dy = np.where(py < y1, y1 - py, np.where(py > y2, py - y2, 0))
        dx = px - x
        return dx * dx + dy * dy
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
        cx = X + g['P'] // 2
        best = dv(cx, r, H * 22 // 100)
    elif c == COLON:
        cx = X + g['P'] // 2
        best = np.minimum(dv(cx, H * 30 // 100, H * 30 // 100), dv(cx, H * 72 // 100, H * 72 // 100))
    return best


def stamp(Y, C, fmt, rect, t, level, info=None):
    x0, y0, aw, ah = rect
    h_img, w_img = Y.shape
    yy, mo, d, hh, mi = t[:5]
    if not (2000 <= yy <= 2099 and 1 <= mo <= 12 and 1 <= d <= 31 and hh < 24 and mi < 60):
        return
    dh = (min(w_img, h_img) * 46 + 500) // 1000
    if dh < 12:
        return
    g = stamp_geo(dh)
    glyphs = stamp_glyphs(t, level)
    X, wid, tw = layout(glyphs, g)
    H, RG = g['H'], g['RG']
    right, bottom = dh * 140 // 100, dh * 110 // 100
    ox = x0 + aw - right - (tw + 3) // 4
    oy = y0 + ah - bottom - dh
    if ox < x0 + dh or oy < y0 + dh:
        return
    ext = RG // 4 + 2
    bx0 = max(ox - ext, x0) & ~1
    bx1 = min(ox + (tw + H * 15 // 128 + RG + 3) // 4 + ext, x0 + aw)
    bx1 = (bx1 + 1) & ~1
    by0 = max(oy - ext, y0) & ~1
    by1 = min(oy + dh + ext, y0 + ah)
    by1 = (by1 + 1) & ~1
    ys, xs = np.mgrid[by0:by1, bx0:bx1]
    qx = 4 * (xs - ox) + 2
    qy = 4 * (ys - oy) + 2
    qx = qx - (((H - qy) * 15) >> 7)
    best = np.full(qx.shape, np.int64(1) << 31)
    for c, Xk, wk in zip(glyphs, X, wid):
        if c in (GAP, BLANK):
            continue
        sel = (qx >= Xk - RG) & (qx <= Xk + wk + RG)
        if sel.any():
            best = np.where(sel, np.minimum(best, glyph_d2(c, Xk, qx, qy, g)), best)
    r = g['r']
    R1, R0 = r + 2, max(r - 2, 0)
    invc = (256 << 16) // (R1 * R1 - R0 * R0)
    invg = (256 << 16) // (RG * RG)
    a = np.where(best <= R0 * R0, 256, np.where(best >= R1 * R1, 0, ((R1 * R1 - best) * invc) >> 16))
    a = np.clip(a, 0, 256)
    tg = np.where(best >= RG * RG, 0, 256 - ((np.minimum(best, RG * RG) * invg) >> 16))
    tg = np.clip(tg, 0, 256)
    ag = (tg * tg) >> 8
    w = 256 - (((256 - ((90 * ag) >> 8)) * (256 - a)) >> 8)
    Yo, Cbo, Cro = STAMP_YCC
    blk = Y[by0:by1, bx0:bx1].astype(np.int64)
    Y[by0:by1, bx0:bx1] = blk + (((Yo - blk) * w + 128) >> 8)
    if fmt == 1:
        wc = (w[:, 0::2] + w[:, 1::2] + 1) >> 1
        crow = slice(by0, by1)
    else:
        wc = (w[0::2, 0::2] + w[0::2, 1::2] + w[1::2, 0::2] + w[1::2, 1::2] + 2) >> 2
        crow = slice(by0 // 2, by1 // 2)
    cb = C[crow, bx0:bx1:2].astype(np.int64)
    cr = C[crow, bx0 + 1:bx1:2].astype(np.int64)
    C[crow, bx0:bx1:2] = cb + (((Cbo - cb) * wc + 128) >> 8)
    C[crow, bx0 + 1:bx1:2] = cr + (((Cro - cr) * wc + 128) >> 8)
    if info is not None:
        info.update(dh=dh, box=(bx0, by0, bx1, by1), origin=(ox, oy), text_w=(tw + 3) // 4)


# ---------------------------------------------------------------- 整张图
def process(Y, C, fmt, lv, t, a256, seed, tabs, info=None, work_ok=True):
    """lv = (颗粒, HDF, 时间戳, 画幅)；t = (年, 月, 日, 时, 分, 秒, 毫秒)"""
    tile, K, H, LT = tabs
    gr, hd, st, asp = lv
    h, w = Y.shape
    rect = active_rect(w, h, asp)
    if info is not None:
        info['rect'] = rect
    if asp:
        bars(Y, C, fmt, rect)
    if hd and work_ok:
        hdf(Y, rect, hd, H, LT, info)
    if st:
        stamp(Y, C, fmt, rect, t, st, info)
    if gr:
        grain(Y, rect, gr, a256, seed, tile, K)


def main():
    b = tables()
    old = TABLES.read_bytes() if TABLES.exists() else None
    TABLES.write_bytes(b)
    tile = grain_tile()
    print(f'{TABLES.relative_to(LAB)}：{len(b)} 字节', '（未变）' if old == b else '（已更新）')
    print(f'颗粒纹理：std {tile.std():.2f}，范围 {tile.min()}..{tile.max()}；相邻像素相关 '
          f'{np.corrcoef(tile[:, :-1].ravel(), tile[:, 1:].ravel())[0, 1]:.2f}')
    print('时间戳颜色 YCbCr', STAMP_YCC)
    for a in range(8):
        print('画幅', a, ASPECT[a], active_rect(6000, 4000, a), active_rect(1920, 1280, a))
    for k in range(3):
        c, mw, mh = hdf_cell(6000, 4000)
        print('HDF', k + 1, '格子', c, (mw, mh), '盒半径', hdf_radius(HDF_SIG[k], 6000, c))
    return 0


if __name__ == '__main__':
    sys.exit(main())
