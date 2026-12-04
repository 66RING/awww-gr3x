"""V19 出图参考模型：tools/tex_model11.py 照用（不改那份），只换时间戳 = 胶片机日期背（机主 2026-12-01 定稿，
外观照 tools/model_datebk19.py）。src/tex_fx19.c 的时间戳和这里逐位一致（整数运算一样）。
表：src/tex_tables19.bin = V11 的表 + 字芯 T_CORE、曝光量 T_XT / T_OT、光晕高斯核 T_GK。
用法：.venv/bin/python -I tools/tex_model19.py            重生成表
      .venv/bin/python -I tools/tex_model19.py 原图 输出 [胶片号] [档位]   出一张预览（缩到 2000 宽）
"""
import math
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tex_model11 as B
from tex_model11 import (U32, ASPECT, active_rect, bars, halo, hdf, vignette, grain, seed_of, a256_of, mix,  # noqa: F401
                         FILM_HALO, T_TILE, T_K, T_H, T_LIFT, T_HALO, T_HALOW, T_PAR, T_VIG)

LAB = B.LAB
TABLES = LAB / 'src/tex_tables19.bin'
T_CORE = T_VIG + 3 * 2048
T_XT = T_CORE + 512
T_OT = T_XT + 512
T_GK = T_OT + 4096
T_LEN = T_GK + 24 * 4
QMAX = 4095
GK_R = 11
SLANT = 36
STG_CELLS = 4096
APOS, COLON, SPACE = 10, 11, 12
SEG7 = (0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F)
MONO = {18, 31, 32, 33, 34, 42, 43, 44, 45, 50, 51, 52}      # film_order.MONO8 + 31 高反差黑白
GAIN_C = ((819, 344, 49), (410, 410, 410))
GAIN_H = ((141, 31, 3), (56, 56, 56))
CORE_R, CORE_SIG, HALO_SIG_CELLS = 0.065, 0.045, 3.6          # 段半宽、片基散射 σ（字高）；光晕 σ（格，= 0.45 字高）
BIG = 0x3FFFFFFF


def _srgb2lin(a):
    return np.where(a <= .04045, a / 12.92, ((a + .055) / 1.055) ** 2.4)


def _lin2srgb(a):
    return np.where(a <= .0031308, a * 12.92, 1.055 * np.clip(a, 0, None) ** (1 / 2.4) - .055)


def stamp_tables():
    e = (np.arange(256) + .5) / 1024
    Phi = lambda z: 0.5 * (1 + np.vectorize(math.erf)(z / math.sqrt(2)))
    core = np.round(256 * (Phi((CORE_R - e) / CORE_SIG) - Phi((-CORE_R - e) / CORE_SIG))).astype('<u2')
    lin = _srgb2lin(np.arange(256) / 255)
    xt = np.round(256 * -np.log(np.clip(1 - .985 * lin, 1e-4, 1))).astype('<u2')
    q = np.arange(4096) / 256
    ot = np.round(255 * _lin2srgb(np.clip((1 - np.exp(-q)) / .985, 0, 1))).astype(np.uint8)
    k = np.arange(-GK_R, GK_R + 1)
    g = np.exp(-k * k / (2 * HALO_SIG_CELLS ** 2))
    gk = np.round(65536 * g / g.sum()).astype(np.int64)
    gk[GK_R] += 65536 - gk.sum()
    gk = np.concatenate([gk, [0]]).astype('<u4')
    return core.tobytes() + xt.tobytes() + ot.tobytes() + gk.tobytes()


def tables():
    b = B.tables()
    assert len(b) == T_CORE
    out = b + stamp_tables()
    assert len(out) == T_LEN
    return out


def load_tables():
    b = TABLES.read_bytes()
    old = B.TABLES
    try:
        B.TABLES = TABLES
        base = B.load_tables()
    finally:
        B.TABLES = old
    ST = dict(core=np.frombuffer(b, '<u2', 256, T_CORE).astype(np.int64),
              xt=np.frombuffer(b, '<u2', 256, T_XT).astype(np.int64),
              ot=np.frombuffer(b, np.uint8, 4096, T_OT).astype(np.int64),
              gk=np.frombuffer(b, '<u4', 23, T_GK).astype(np.int64))
    return base + (ST,)


# ---------------------------------------------------------------- 时间戳（和 src/tex_fx19.c 一样的整数运算）
def tdiv(a, b):
    """C 的整数除法（向零取整）；这里只用在非负数上，留着防错"""
    assert (np.asarray(a) >= 0).all() and b > 0
    return a // b


def glyphs(t, level):
    y, mo, d, h, mi = t[:5]
    g = [APOS, (y % 100) // 10, y % 10, SPACE]
    g += ([mo // 10] if mo >= 10 else []) + [mo % 10, SPACE] + ([d // 10] if d >= 10 else []) + [d % 10]
    if level == 2:
        g += [SPACE, SPACE] + ([h // 10] if h >= 10 else []) + [h % 10, COLON, mi // 10, mi % 10]
    return g


def geo(H4):
    t = H4 * 13 // 100
    g = dict(H4=H4, r=t // 2, gap=t * 32 // 100, w=H4 * 52 // 100, ecut=H4 // 4, ya=t * 30 // 100, yb=H4 * 28 // 100,
             cw=H4 * 20 // 100)
    g['adv'] = g['w'] + H4 * 30 // 100
    g['ax'] = g['w'] // 5
    g['ask'] = ((g['w'] // 10) << 16) // (g['yb'] - g['ya'])
    return g


def _eh(px, py, x1, x2, y):
    o = np.where(px < x1, x1 - px, np.where(px > x2, px - x2, 0))
    return np.abs(py - y) + o


def _ev(px, py, x, y1, y2):
    o = np.where(py < y1, y1 - py, np.where(py > y2, py - y2, 0))
    return np.abs(px - x) + o


def g_e(c, X, px, py, g):
    best = np.full(np.shape(px), BIG, np.int64)
    if c < 10:
        m, r, gp, H4 = SEG7[c], g['r'], g['gap'], g['H4']
        L, R, T, M, Bt = X + r, X + g['w'] - r, r, H4 // 2, H4 - r
        hx1, hx2 = L + gp + r, R - gp - r
        segs = [(1, lambda: _eh(px, py, hx1, hx2, T)), (2, lambda: _ev(px, py, R, T + gp + r, M - gp - r)),
                (4, lambda: _ev(px, py, R, M + gp + r, Bt - gp - r)), (8, lambda: _eh(px, py, hx1, hx2, Bt)),
                (16, lambda: _ev(px, py, L, M + gp + r, Bt - gp - r)), (32, lambda: _ev(px, py, L, T + gp + r, M - gp - r)),
                (64, lambda: _eh(px, py, hx1, hx2, M))]
        for bit, f in segs:
            if m & bit:
                best = np.minimum(best, f())
    elif c == APOS:
        sx = px + (((py - g['ya']) * g['ask']) >> 16)
        best = _ev(sx, py, X + g['ax'], g['ya'] + g['r'], g['yb'] - g['r'])
    elif c == COLON:
        cx, a, b = X + g['cw'] // 2, g['H4'] * 30 // 100, g['H4'] * 70 // 100
        best = np.minimum(_ev(px, py, cx, a, a), _ev(px, py, cx, b, b))
    return best


def run_e(g, ax4, ay4):
    qx, qy = ax4 - g['ox'], ay4 - g['oy']
    px = qx + (((qy - g['H4'] // 2) * SLANT) >> 8)
    best = np.full(np.broadcast(px, qy).shape, BIG, np.int64)
    for c, X, wd in zip(g['code'], g['X'], g['wid']):
        if c == SPACE:
            continue
        inr = (px >= X - g['ecut']) & (px <= X + wd + g['ecut'])
        if inr.any():
            best = np.where(inr, np.minimum(best, g_e(c, X, px, qy, g)), best)
    return best


def stamp_prep(rect, t, level, film, gk, work_ok):
    x0, y0, aw, ah = rect
    yy, mo, d, hh, mi = t[:5]
    if not (2000 <= yy <= 2099 and 1 <= mo <= 12 and 1 <= d <= 31 and hh <= 23 and mi <= 59):
        return None
    S = min(aw, ah)
    H = ((S * 30 + 500) // 1000) & ~1
    if H < 8:
        return None
    H4 = 4 * H
    g = geo(H4)
    g['mono'] = 1 if film in MONO else 0
    code = glyphs(t, level)
    X, wid, x = [], [], 0
    for c in code:
        X.append(x)
        if c < 10:
            wid.append(g['w']); x += g['adv']
        elif c == APOS:
            wid.append(g['ax'] + g['r']); x += g['w'] * 55 // 100
        elif c == COLON:
            wid.append(g['cw']); x += g['cw'] + H4 * 15 // 100
        else:
            wid.append(0); x += g['adv'] * 55 // 100
    g.update(code=code, X=X, wid=wid)
    tw = X[-1] + wid[-1]
    right, bottom = (S * 100 + 500) // 1000, (S * 75 + 500) // 1000
    g['ox'] = 4 * (x0 + aw - right) - H4 * 60 // 100 - tw
    g['oy'] = 4 * (y0 + ah - bottom) - H4 * 20 // 100 - H4
    ext = H4 * 140 // 100
    if g['ox'] - ext < 4 * x0 or g['oy'] - ext < 4 * y0:
        return None
    bx0, bx1 = (g['ox'] - ext) >> 2, (g['ox'] + tw + ext + 3) >> 2
    by0, by1 = (g['oy'] - ext) >> 2, (g['oy'] + H4 + ext + 3) >> 2
    bx1, by1 = min(bx1, x0 + aw), min(by1, y0 + ah)
    g['bx0'], g['by0'], g['bx1'], g['by1'] = bx0 & ~1, by0 & ~1, (bx1 + 1) & ~1, (by1 + 1) & ~1
    if g['bx1'] > x0 + aw:
        g['bx1'] -= 2
    if g['by1'] > y0 + ah:
        g['by1'] -= 2
    c4 = H4 // 8
    gw = (4 * (g['bx1'] - g['bx0']) + c4 - 1) // c4
    gh = (4 * (g['by1'] - g['by0']) + c4 - 1) // c4
    g.update(c4=c4, gw=gw, gh=gh, G=None)
    if not work_ok or gw * gh > STG_CELLS:
        g['gw'] = 0
        return g
    ix, jy = np.arange(gw), np.arange(gh)
    cnt = np.zeros((gh, gw), np.int64)
    for l in range(4):
        for k in range(4):
            sx = 4 * g['bx0'] + ix * c4 + ((2 * k + 1) * c4) // 8
            sy = 4 * g['by0'] + jy * c4 + ((2 * l + 1) * c4) // 8
            cnt += run_e(g, sx[None, :], sy[:, None]) <= g['r']
    A = cnt * 16
    Bf = np.zeros_like(A)
    for k in range(-GK_R, GK_R + 1):
        lo, hi = max(0, -k), min(gw, gw - k)
        if lo < hi:
            Bf[:, lo:hi] += gk[k + GK_R] * A[:, lo + k:hi + k]
    Bf = (Bf + 2048) >> 12
    V = np.zeros_like(A)
    for k in range(-GK_R, GK_R + 1):
        lo, hi = max(0, -k), min(gh, gh - k)
        if lo < hi:
            V[lo:hi] += gk[k + GK_R] * Bf[lo + k:hi + k]
    g['G'] = (V + 32768) >> 16
    return g


def halo_at(g, x, y):
    """x: (w,) y: (h,) → (h, w)"""
    if not g['gw']:
        return np.zeros((len(y), len(x)), np.int64)
    fx = ((4 * (x - g['bx0']) + 2) << 8) // g['c4'] - 128
    fy = ((4 * (y - g['by0']) + 2) << 8) // g['c4'] - 128
    i0, ax, j0, ay = fx >> 8, fx & 255, fy >> 8, fy & 255
    P = np.pad(g['G'], 1)                              # 外面一圈 0；下标 +1
    def cell(i, j):
        i, j = np.clip(i + 1, 0, g['gw'] + 1), np.clip(j + 1, 0, g['gh'] + 1)
        return P[j[:, None], i[None, :]]
    t0 = cell(i0, j0) * (256 - ax)[None, :] + cell(i0 + 1, j0) * ax[None, :]
    t1 = cell(i0, j0 + 1) * (256 - ax)[None, :] + cell(i0 + 1, j0 + 1) * ax[None, :]
    return (t0 * (256 - ay)[:, None] + t1 * ay[:, None] + 32768) >> 16


def stamp(Y, C, fmt, rect, t, level, film, tabs, work_ok=True, info=None):
    tile, ST = tabs[0], tabs[-1]
    g = stamp_prep(rect, t, level, film, ST['gk'], work_ok)
    if g is None:
        return
    bx0, bx1, by0, by1 = g['bx0'], g['bx1'], g['by0'], g['by1']
    if bx1 <= bx0 or by1 <= by0:
        return
    xs, ys = np.arange(bx0, bx1), np.arange(by0, by1)
    e = run_e(g, (4 * xs + 2)[None, :], (4 * ys + 2)[:, None])
    core = np.where(e < g['ecut'], ST['core'][np.clip((e << 10) // g['H4'], 0, 255)], 0)
    h = halo_at(g, xs, ys)
    lit = (core | h) != 0
    nz = tile.astype(np.int64)[((ys + 41) & 255)[:, None], ((xs + 97) & 255)[None, :]]
    fc, fh = 256 + ((nz * 22) >> 5), 256 + ((nz * 11) >> 5)
    Yb = Y[by0:by1, bx0:bx1].astype(np.int64)
    if fmt == 1:
        Cr_rows = C[by0:by1]
    else:
        Cr_rows = C[by0 // 2:by1 // 2].repeat(2, 0)
    cb = Cr_rows[:, bx0:bx1:2].astype(np.int64).repeat(2, 1) - 128
    cr = Cr_rows[:, bx0 + 1:bx1:2].astype(np.int64).repeat(2, 1) - 128
    c8 = lambda v: np.clip(v, 0, 255)
    v = [c8(Yb + ((359 * cr + 128) >> 8)), c8(Yb + ((-88 * cb - 183 * cr + 128) >> 8)), c8(Yb + ((454 * cb + 128) >> 8))]
    dv = []
    for c in range(3):
        E = ((core * fc * GAIN_C[g['mono']][c]) >> 16) + ((h * fh * GAIN_H[g['mono']][c]) >> 20)
        X = ST['xt'][v[c]]
        q = np.minimum(X + E, QMAX)
        dv.append(np.where(lit, c8(v[c] + ST['ot'][q] - ST['ot'][X]) - v[c], 0))
    dy = (77 * dv[0] + 150 * dv[1] + 29 * dv[2] + 128) >> 8
    db = -43 * dv[0] - 85 * dv[1] + 128 * dv[2]
    dr = 128 * dv[0] - 107 * dv[1] - 21 * dv[2]
    # 只有 2x2 块里有像素被照到才写（C：any）；没照到的像素 d = 0，写不写一样
    Y[by0:by1, bx0:bx1] = c8(Yb + dy)
    if fmt == 1:
        sb = db[:, 0::2] + db[:, 1::2]
        sr = dr[:, 0::2] + dr[:, 1::2]
        C[by0:by1, bx0:bx1:2] = c8(C[by0:by1, bx0:bx1:2].astype(np.int64) + ((sb + 256) >> 9))
        C[by0:by1, bx0 + 1:bx1:2] = c8(C[by0:by1, bx0 + 1:bx1:2].astype(np.int64) + ((sr + 256) >> 9))
    else:
        sb = db[0::2, 0::2] + db[0::2, 1::2] + db[1::2, 0::2] + db[1::2, 1::2]
        sr = dr[0::2, 0::2] + dr[0::2, 1::2] + dr[1::2, 0::2] + dr[1::2, 1::2]
        rows = slice(by0 // 2, by1 // 2)
        C[rows, bx0:bx1:2] = c8(C[rows, bx0:bx1:2].astype(np.int64) + ((sb + 512) >> 10))
        C[rows, bx0 + 1:bx1:2] = c8(C[rows, bx0 + 1:bx1:2].astype(np.int64) + ((sr + 512) >> 10))
    if info is not None:
        info.update(stamp_box=(bx0, by0, bx1, by1), stamp_H=g['H4'] // 4, stamp_mono=g['mono'], stamp_grid=(g['gw'], g['gh']))


def process(Y, C, fmt, lv, t, a256, seed, tabs, info=None, work_ok=True, film=0):
    """同 tex_model11.process，时间戳换 V19；tabs = load_tables()（多一项时间戳表）"""
    tile, K, H, LT, HH, HW, P, VG = tabs[:8]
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
        stamp(Y, C, fmt, rect, t, st, film, tabs, work_ok, info)
    if gr and work_ok:
        grain(Y, rect, gr, a256, seed, tile, K)


def preview(src, out, film=5, level=1, t=(2026, 12, 1, 9, 5, 0, 0), fmt=1):
    """原图 → JFIF YCbCr（4:2:2）→ 只盖时间戳 → RGB 存 JPEG（缩到 2000 宽）"""
    from PIL import Image
    im = Image.open(src).convert('RGB')
    a = np.asarray(im).astype(np.float64)
    h, w = a.shape[:2]
    w &= ~1; h &= ~1
    a = a[:h, :w]
    Yf = .299 * a[..., 0] + .587 * a[..., 1] + .114 * a[..., 2]
    Cb = 128 - .168736 * a[..., 0] - .331264 * a[..., 1] + .5 * a[..., 2]
    Crr = 128 + .5 * a[..., 0] - .418688 * a[..., 1] - .081312 * a[..., 2]
    Y = np.clip(np.round(Yf), 0, 255).astype(np.uint8)
    C = np.zeros((h, w), np.uint8)
    C[:, 0::2] = np.clip(np.round((Cb[:, 0::2] + Cb[:, 1::2]) / 2), 0, 255)
    C[:, 1::2] = np.clip(np.round((Crr[:, 0::2] + Crr[:, 1::2]) / 2), 0, 255)
    tabs = load_tables()
    stamp(Y, C, fmt, (0, 0, w, h), t, level, film, tabs)
    y = Y.astype(np.float64)
    cb = C[:, 0::2].astype(np.float64).repeat(2, 1) - 128
    cr = C[:, 1::2].astype(np.float64).repeat(2, 1) - 128
    rgb = np.stack([y + 1.402 * cr, y - .344136 * cb - .714136 * cr, y + 1.772 * cb], -1)
    o = Image.fromarray(np.clip(np.round(rgb), 0, 255).astype(np.uint8))
    return o


def main():
    b = tables()
    old = TABLES.read_bytes() if TABLES.exists() else None
    if old != b:
        TABLES.write_bytes(b)
    print(f'{TABLES.relative_to(LAB)}：{len(b)} 字节', '（未变）' if old == b else '（已更新）')
    return 0


if __name__ == '__main__':
    if len(sys.argv) >= 3:
        main()
        o = preview(sys.argv[1], None, int(sys.argv[3]) if len(sys.argv) > 3 else 5, int(sys.argv[4]) if len(sys.argv) > 4 else 1)
        o.resize((2000, int(2000 * o.height / o.width))).save(sys.argv[2], quality=92)
        print(sys.argv[2])
    else:
        sys.exit(main())
