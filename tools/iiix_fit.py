"""把 GR1 的胶片配方（work/g2p/Lnn.cube，由 tools/g2p.py 从 G2P 算出）拟合成 IIIx 原厂调色参数。

目标：IIIx"标准"出图 s（sRGB，0..1）经过胶片后应当是 G2P(s)。GR1 上 G2P 也是套在原厂出图上的，这里沿用同一个前提。
用法：iiix_fit.py <G2P 目录> <输出目录> [L05 L13 …]。训练样本见 training_set（网格 + 近灰 + 低中饱和加密）。

IIIx 一卷能用的参数（地址和格式见 reports/stage4-color.md / gr3-film-mods FINDINGS）：
  K  风格矩阵相对标准的变化，线性域 3×3，行和 1（真机：Look_film = K · Look_std，Q13）
  C  R/G/B 三条曲线，作用在基础 gamma 之后的值上（真机：256 点 14 位，曲线库）
  P  曲线后的 3×3（行和 1；真机写进 RGB→YCbCr 矩阵：CSP = BT601 · P，9 位、256 = 1.0）
  M  可选：12 区色相矩阵（真机 MultiAxial，默认关着）。位置按 gr3-film-mods §30b/§33b 的实拍结论：线性域、风格矩阵之后、
     gamma 之前，按该信号的 Cb/Cr 色相硬分区，GR IV 边界；矩阵 = I + 4/1024·int8（每项偏离 ≤0.496）。

模型：s → 线性（按 sRGB 近似基础 gamma）→ K → [M] → 回到 gamma 域 → C → P
基础 gamma 用 sRGB 近似（真机标准曲线还没找到），只影响 K 的估计，曲线和 P 会补回来。

求解：交替最小二乘。曲线、P、M 给定其余参数时都是线性问题，直接解；K 用数值 Gauss-Newton。
评价：ΔE2000（sRGB D65），在 33³ 网格上算中位、p95；另看"常见色"（输入彩度 C*<40）。
权重：照片里低彩度的颜色多，拟合时按输入彩度加权（weights），避免高饱和角落把灰阶拉偏。
"""
import json
import sys
from pathlib import Path

import sys
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))

LAB = Path(__file__).resolve().parents[1]
MONO = {'L18', 'L32', 'L33', 'L34',     # 黑白卷：走单色模型
        'L42', 'L43', 'L44', 'L45', 'L50', 'L51', 'L52'}   # V8 加的 V49 黑白卷（IIIx 编号，见 work/g2p_v49/SOURCE.json）
KNOTS = 129                 # 真机曲线 256 点；129 个节点足够贴住胶片的暗部趾部
EDGES_GR4 = np.array([359.8, 27.4, 62.2, 92.6, 112.0, 142.8, 179.2, 211.4, 238.6, 267.2, 306.0, 326.5])
YCC = np.array([[.299, .587, .114], [-.168736, -.331264, .5], [.5, -.418688, -.081312]])


# ---------- 色彩工具 ----------
def to_lin(s):
    s = np.clip(s, 0, 1)
    return np.where(s <= .04045, s / 12.92, ((s + .055) / 1.055) ** 2.4)


def to_srgb(l):
    l = np.clip(l, 0, 1)
    return np.where(l <= .0031308, l * 12.92, 1.055 * l ** (1 / 2.4) - .055)


def to_lab(s):
    M = np.array([[.4124564, .3575761, .1804375], [.2126729, .7151522, .0721750], [.0193339, .1191920, .9503041]])
    xyz = to_lin(s) @ M.T / np.array([.95047, 1., 1.08883])
    f = np.where(xyz > 216 / 24389, np.cbrt(xyz), (24389 / 27 * xyz + 16) / 116)
    return np.stack([116 * f[:, 1] - 16, 500 * (f[:, 0] - f[:, 1]), 200 * (f[:, 1] - f[:, 2])], -1)


def de2000(l1, l2):
    L1, a1, b1 = l1.T
    L2, a2, b2 = l2.T
    C1, C2 = np.hypot(a1, b1), np.hypot(a2, b2)
    Cm = (C1 + C2) / 2
    G = .5 * (1 - np.sqrt(Cm ** 7 / (Cm ** 7 + 25 ** 7)))
    a1p, a2p = a1 * (1 + G), a2 * (1 + G)
    C1p, C2p = np.hypot(a1p, b1), np.hypot(a2p, b2)
    h1p, h2p = np.degrees(np.arctan2(b1, a1p)) % 360, np.degrees(np.arctan2(b2, a2p)) % 360
    dL, dC = L2 - L1, C2p - C1p
    dh = h2p - h1p
    dh = np.where(np.abs(dh) > 180, dh - 360 * np.sign(dh), dh)
    dh = np.where(C1p * C2p == 0, 0, dh)
    dH = 2 * np.sqrt(C1p * C2p) * np.sin(np.radians(dh / 2))
    Lm, Cmp = (L1 + L2) / 2, (C1p + C2p) / 2
    hs = h1p + h2p
    hm = np.where(C1p * C2p == 0, hs, np.where(np.abs(h1p - h2p) > 180, np.where(hs < 360, (hs + 360) / 2, (hs - 360) / 2), hs / 2))
    T = 1 - .17 * np.cos(np.radians(hm - 30)) + .24 * np.cos(np.radians(2 * hm)) + .32 * np.cos(np.radians(3 * hm + 6)) - .2 * np.cos(np.radians(4 * hm - 63))
    SL = 1 + .015 * (Lm - 50) ** 2 / np.sqrt(20 + (Lm - 50) ** 2)
    SC, SH = 1 + .045 * Cmp, 1 + .015 * Cmp * T
    RT = -2 * np.sqrt(Cmp ** 7 / (Cmp ** 7 + 25 ** 7)) * np.sin(np.radians(60 * np.exp(-((hm - 275) / 25) ** 2)))
    return np.sqrt((dL / SL) ** 2 + (dC / SC) ** 2 + (dH / SH) ** 2 + RT * (dC / SC) * (dH / SH))


def read_cube(path):
    rows = [list(map(float, l.split())) for l in Path(path).read_text().splitlines()[1:] if l.strip()]
    t = np.array(rows)
    n = round(len(t) ** (1 / 3))
    g = np.linspace(0, 1, n)
    b, gg, r = np.meshgrid(g, g, g, indexing='ij')
    return np.stack([r, gg, b], -1).reshape(-1, 3), t


# ---------- 模型 ----------
def hat(x):
    """分段线性曲线的基函数：x (N,) → (N, KNOTS)"""
    t = np.clip(x, 0, 1) * (KNOTS - 1)
    i = np.minimum(t.astype(int), KNOTS - 2)
    f = t - i
    B = np.zeros((len(x), KNOTS))
    B[np.arange(len(x)), i] = 1 - f
    B[np.arange(len(x)), i + 1] = f
    return B


def sectors(rgb):
    ycc = rgb @ YCC.T
    hue = np.degrees(np.arctan2(ycc[:, 2], ycc[:, 1])) % 360
    e = EDGES_GR4
    out = np.zeros(len(rgb), int)
    for k in range(12):
        out[((hue - e[k]) % 360) < ((e[(k + 1) % 12] - e[k]) % 360)] = k
    return out


class Film:
    def __init__(self, use_ma=False, mono=False):
        self.mono = mono          # 黑白：K 的三行相同（亮度混合），不用 P 和色相区；对应真机单色类记录
        self.sw = None
        self.K = np.eye(3)
        self.C = np.tile(np.linspace(0, 1, KNOTS), (3, 1))
        self.P = np.eye(3)
        self.M = np.tile(np.eye(3), (12, 1, 1))
        self.use_ma = use_ma

    ma_lin = True        # 色相区在线性域（风格矩阵之后、gamma 之前）：gr3-film-mods §30b / §33b 实拍确认的位置

    def stage1(self, s):
        """色相区开着且在线性域时返回线性值（色相区的输入），否则返回 gamma 域值（曲线的输入）"""
        x = to_lin(s) @ self.K.T
        if self.use_ma and self.ma_lin:
            return np.clip(x, 0, 1)
        return to_srgb(x)

    def stage_ma(self, s1):
        if not self.use_ma:
            return s1, None
        sec = sectors(s1)
        y = np.clip(np.einsum('nij,nj->ni', self.M[sec], s1), 0, 1)
        return (to_srgb(y) if self.ma_lin else y), sec

    def curves(self, x):
        return np.stack([hat(x[:, c]) @ self.C[c] for c in range(3)], -1)

    def __call__(self, s):
        s1 = self.stage1(s)
        s2, _ = self.stage_ma(s1)
        return np.clip(self.curves(s2) @ self.P.T, 0, 1)

    # ---- 各块的线性求解 ----
    def solve_curves(self, s, t):
        """三条曲线一起解，误差算在最终输出上：out_r = Σ_ch P[r,ch]·curve_ch(x_ch)，对曲线节点是线性的。
        曲线基函数每行只有两个非零，正规方程按块累加，不建大矩阵。"""
        s2, _ = self.stage_ma(self.stage1(s))
        w = self.sw ** 2
        idx, frac = [], []
        for c in range(3):
            tt = np.clip(s2[:, c], 0, 1) * (KNOTS - 1)
            i = np.minimum(tt.astype(int), KNOTS - 2)
            idx.append(i)
            frac.append(tt - i)
        n = 3 * KNOTS
        AtA = np.zeros((n, n))
        Atb = np.zeros(n)
        P = self.P
        for c1 in range(3):
            g1 = [(idx[c1], 1 - frac[c1]), (idx[c1] + 1, frac[c1])]
            for c2 in range(3):
                coef = (P[:, c1] * P[:, c2]).sum()
                g2 = [(idx[c2], 1 - frac[c2]), (idx[c2] + 1, frac[c2])]
                blk = np.zeros((KNOTS, KNOTS))
                for i1, f1 in g1:
                    for i2, f2 in g2:
                        np.add.at(blk, (i1, i2), w * f1 * f2 * coef)
                AtA[c1 * KNOTS:(c1 + 1) * KNOTS, c2 * KNOTS:(c2 + 1) * KNOTS] += blk
            y = (t * P[:, c1]).sum(1) * w              # Σ_r P[r,c1]·t_r
            for i1, f1 in g1:
                np.add.at(Atb, c1 * KNOTS + i1, y * f1)
        D = np.diff(np.eye(KNOTS), 2, axis=0)
        lam = 1e-3 * w.sum() / KNOTS * (KNOTS / 33) ** 3   # 平滑强度和节点数无关
        for c in range(3):
            sl = slice(c * KNOTS, (c + 1) * KNOTS)
            AtA[sl, sl] += lam * D.T @ D + 1e-9 * np.eye(KNOTS)
        sol = np.linalg.solve(AtA, Atb)
        self.C = np.clip(sol.reshape(3, KNOTS), 0, 1)

    def solve_post(self, s, t):
        c = self.curves(self.stage_ma(self.stage1(s))[0])
        # 行和为 1：P = I + D，D 每行和为 0 → 每行 2 个自由量
        Bs = np.array([[1, 0], [0, 1], [-1, -1]], float)    # D_row = Bs @ q
        X = (c @ Bs) * self.sw[:, None]                      # (N, 2)
        for r in range(3):
            q = np.linalg.lstsq(X, (t[:, r] - c[:, r]) * self.sw, rcond=None)[0]
            self.P[r] = np.eye(3)[r] + Bs @ q

    def solve_ma(self, s, t, iters=3):
        """12 区各自 6 个自由量（行和 1），每区只影响落在本区的点：逐区 Gauss-Newton，误差算在最终输出上"""
        s1 = self.stage1(s)
        sec = sectors(s1)
        Bs = np.array([[1, 0], [0, 1], [-1, -1]], float)

        def out(M, x):
            y = np.clip(x @ M.T, 0, 1)
            if self.ma_lin:
                y = to_srgb(y)
            return np.clip(self.curves(y) @ self.P.T, 0, 1)

        def mat(q):
            return np.eye(3) + (Bs @ q.reshape(3, 2).T).T

        for k in range(12):
            m = sec == k
            if m.sum() < 30:
                continue
            x, tt, sw = s1[m], t[m], self.sw[m, None]
            q = (self.M[k] - np.eye(3)) @ np.linalg.pinv(Bs).T          # 当前矩阵 → 6 个量
            q = q.reshape(-1)
            for _ in range(iters):
                r0 = ((out(mat(q), x) - tt) * sw).ravel()
                J = np.empty((len(r0), 6))
                for j in range(6):
                    dq = q.copy()
                    dq[j] += 1e-3
                    J[:, j] = (((out(mat(dq), x) - tt) * sw).ravel() - r0) / 1e-3
                step = np.linalg.lstsq(J.T @ J + 1e-4 * np.eye(6), -J.T @ r0, rcond=None)[0]
                e0, lam = (r0 ** 2).sum(), 1.0
                for _ in range(6):
                    if ((((out(mat(q + lam * step), x) - tt) * sw) ** 2).sum()) < e0:
                        q = q + lam * step
                        break
                    lam /= 2
            self.M[k] = limit_ma(mat(q))

    def solve_K(self, s, t, iters=4):
        if self.mono:
            def params():
                return self.K[0, :2].copy()

            def setp(p):
                self.K = np.tile([p[0], p[1], 1 - p[0] - p[1]], (3, 1))
        else:
            def params():
                return np.array([self.K[0, 1], self.K[0, 2], self.K[1, 0], self.K[1, 2], self.K[2, 0], self.K[2, 1]])

            def setp(p):
                K = np.zeros((3, 3))
                K[0, 1], K[0, 2], K[1, 0], K[1, 2], K[2, 0], K[2, 1] = p
                K[np.diag_indices(3)] = 1 - K.sum(1)
                self.K = K
        p = params()
        for _ in range(iters):
            setp(p)
            r0 = ((self(s) - t) * self.sw[:, None]).ravel()
            J = np.empty((len(r0), len(p)))
            for j in range(len(p)):
                q = p.copy()
                q[j] += 1e-3
                setp(q)
                J[:, j] = (((self(s) - t) * self.sw[:, None]).ravel() - r0) / 1e-3
            step = np.linalg.lstsq(J.T @ J + 1e-3 * np.eye(len(p)), -J.T @ r0, rcond=None)[0]
            e0, lam = (r0 ** 2).sum(), 1.0
            for _ in range(6):                          # 回溯：误差不降就把步子减半
                setp(p + lam * step)
                if self.objective(s, t) < e0:
                    p = p + lam * step
                    break
                lam /= 2
        setp(p)

    def objective(self, s, t):
        return float((((self(s) - t) * self.sw[:, None]) ** 2).sum())

    def guarded(self, fn, s, t):
        """跑一个求解块；总误差没降就退回去（交替求解每一步都不变差）"""
        keep = (self.K.copy(), self.C.copy(), self.P.copy(), self.M.copy())
        e0 = self.objective(s, t)
        fn(s, t)
        if self.objective(s, t) > e0:
            self.K, self.C, self.P, self.M = keep

    def fit(self, s, t, rounds=6):
        if getattr(self, 'sw', None) is None:
            self.sw = np.sqrt(weights(s))
        if self.mono:
            self.K = np.tile([.299, .587, .114], (3, 1))
        for _ in range(rounds):
            self.guarded(self.solve_curves, s, t)
            if not self.mono:
                self.guarded(self.solve_post, s, t)
            if self.use_ma:
                self.guarded(self.solve_ma, s, t)
                self.guarded(self.solve_curves, s, t)
            self.guarded(self.solve_K, s, t)
        self.guarded(self.solve_curves, s, t)
        return self

    def export(self):
        """换成真机格式"""
        look = np.round(self.K * 8192).astype(int)
        curves = np.round(np.stack([np.interp(np.linspace(0, 1, 256), np.linspace(0, 1, KNOTS), c) for c in self.C]) * 16383).astype(int)
        csp = np.round(YCC @ self.P * 256).astype(int)
        out = dict(K_q13=look.tolist(), curves_14bit=curves.tolist(), csp_q8=csp.tolist(),
                   csp_in_range=bool(np.all((csp >= -256) & (csp <= 255))))
        if self.use_ma:
            out['ma_int8'] = np.array([quantize_ma(m)[0] for m in self.M]).tolist()   # 矩阵 = I + 4/1024·int8，线性域
            out['ma_rgb_q10'] = np.round(self.M * 1024).astype(int).tolist()
        return out


MA_STEP, MA_MAX = 4 / 1024, 127 * 4 / 1024


def limit_ma(M):
    """真机格式：矩阵 = 1024·I + 4·int8（gr3-film-mods §33），每项偏离单位阵最多 ±0.496。超了整体缩回（行和仍为 1）"""
    d = M - np.eye(3)
    m = np.abs(d).max()
    return np.eye(3) + d * (MA_MAX / m if m > MA_MAX else 1)


def quantize_ma(M):
    data = np.clip(np.round((M - np.eye(3)) / MA_STEP), -127, 127).astype(int)
    return data, np.eye(3) + data * MA_STEP


def weights(s):
    """照片里常见的颜色权重高：按输入彩度衰减，中性色最高"""
    lab = to_lab(s)
    C = np.hypot(lab[:, 1], lab[:, 2])
    return .15 + np.exp(-C / 25)


def score(model, s, t):
    d = de2000(to_lab(t), to_lab(model(s)))
    lab = to_lab(s)
    common = np.hypot(lab[:, 1], lab[:, 2]) < 40
    return dict(median=float(np.median(d)), p95=float(np.percentile(d, 95)), max=float(d.max()),
                common_median=float(np.median(d[common])), common_p95=float(np.percentile(d[common], 95)))


def transplant_lin(p, s):
    """色相区在线性域时的起点：K = P = 单位，曲线 = G2P 曲线；每个区的矩阵用最小二乘把"G2P 在 sRGB 上乘矩阵"
    换算成"线性域上乘矩阵"（区按线性信号的色相分，和真机一样），行和 1，再限到真机范围。"""
    import g2p
    m = Film(use_ma=True)
    x = np.linspace(0, 1, KNOTS)
    m.C = np.stack([np.interp(x * 1023, np.arange(1024), p['curves'][k + 1]) / 255 for k in range(3)])
    lin = to_lin(s)
    y = to_lin(np.clip(np.einsum('nij,nj->ni', p['mats'][g2p.hue_sector(s)], s), 0, 1))
    sec = sectors(lin)
    Bs = np.array([[1, 0], [0, 1], [-1, -1]], float)
    for k in range(12):
        sel = sec == k
        if sel.sum() < 30:
            continue
        X = lin[sel] @ Bs
        M = np.eye(3)
        for r in range(3):
            q = np.linalg.lstsq(X, y[sel, r] - lin[sel, r], rcond=None)[0]
            M[r] = np.eye(3)[r] + Bs @ q
        m.M[k] = limit_ma(M)
    return m


def transplant(p, mono=False):
    """色相区版直接从 G2P 起步：G2P 本身就是"12 区矩阵 → 每通道曲线"，和本模型的 M → C 同构。
    K = P = 单位，M = G2P 矩阵，C = G2P 曲线重采样。从拟合起步会卡在局部解（L22 常见色 3.9），从这里起步约 0.2。
    差别只在分区边界（这里用 GR IV 边界，G2P 的边界偏 0.6–2.2°）。"""
    m = Film(use_ma=True, mono=mono)
    m.M = p['mats'].copy()
    x = np.linspace(0, 1, KNOTS)
    m.C = np.stack([np.interp(x * 1023, np.arange(1024), p['curves'][k + 1]) / 255 for k in range(3)])
    return m


def cube_target(path):
    """33³ .cube（R 最快）→ 三线性插值求值函数，给没有 G2P、只有色彩表的卷（补的 32–35 卷，tools/new_film_targets.py）"""
    rows = [l for l in Path(path).read_text().splitlines() if l and l[0] in '0123456789.-']
    lut = np.array([[float(v) for v in l.split()] for l in rows]).reshape(33, 33, 33, 3)    # [b, g, r]

    def f(s):
        x = np.clip(s, 0, 1) * 32
        i = np.minimum(np.floor(x).astype(int), 31)
        d = x - i
        out = 0
        for cb in (0, 1):
            for cg in (0, 1):
                for cr in (0, 1):
                    w = ((d[:, 2] if cb else 1 - d[:, 2]) * (d[:, 1] if cg else 1 - d[:, 1]) *
                         (d[:, 0] if cr else 1 - d[:, 0]))
                    out = out + w[:, None] * lut[i[:, 2] + cb, i[:, 1] + cg, i[:, 0] + cr]
        return out
    return f


def training_set(g2p_params, seed=20261124):
    """训练样本：33³ 均匀网格 + 照片里常见的颜色（近灰、低中饱和）加密。目标值直接用 G2P 求值（给函数就用函数）。"""
    import g2p
    rng = np.random.default_rng(seed)
    g = np.linspace(0, 1, 33)
    b, gg, r = np.meshgrid(g, g, g, indexing='ij')
    grid = np.stack([r, gg, b], -1).reshape(-1, 3)
    lum = rng.uniform(0, 1, (30000, 1))
    near = np.clip(lum + rng.normal(0, .03, (30000, 3)), 0, 1)          # 近灰（墙、天、阴影）
    lum = rng.uniform(.05, .95, (30000, 1))
    mid = np.clip(lum + rng.normal(0, .10, (30000, 3)), 0, 1)           # 低中饱和（肤色、植物、建筑）
    s = np.vstack([grid, near, mid])
    if callable(g2p_params):
        return s, g2p_params(s)
    return s, g2p.apply(g2p_params, s) / 255


def main(g2p_dir, out_dir, films=None):
    import g2p
    g2p_dir, out_dir = Path(g2p_dir), Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    report_path = out_dir / 'report.json'
    report = json.loads(report_path.read_text()) if report_path.exists() and films else {}
    have = {f.stem for f in g2p_dir.glob('L*.G2P')}
    targets = sorted(list(g2p_dir.glob('L*.G2P')) + [c for c in g2p_dir.glob('L*.cube') if c.stem not in have])
    for f in targets:
        if films and f.stem not in films:
            continue
        is_cube = f.suffix == '.cube'
        s, t = training_set(cube_target(f) if is_cube else g2p.load(f))
        ident = Film()
        base = score(ident, s, t)
        mono = f.stem in MONO
        a = Film(mono=mono)
        a.sw = np.ones(len(s))
        a.fit(s, t)
        if mono:
            b = Film(mono=True)
            b.K, b.C, b.P, b.sw = a.K.copy(), a.C.copy(), a.P.copy(), a.sw
            b.fit(s, t, rounds=1)
        else:
            # 两个起点各拟合一次取好的：G2P 矩阵换算到线性域 / 全局结果（色相区从单位阵开始）。
            # 只用一个起点时，偏色为主的几卷（L14、L29、L30）会比全局还差。
            tries = []
            for start in (('global',) if is_cube else ('g2p', 'global')):
                if start == 'g2p':
                    c = transplant_lin(g2p.load(f), s)
                else:
                    c = Film(use_ma=True)
                    c.K, c.C, c.P = a.K.copy(), a.C.copy(), a.P.copy()
                c.sw = a.sw
                c.fit(s, t, rounds=3)
                c.M = np.array([quantize_ma(m)[1] for m in c.M])     # 评分用量化后的真机值
                tries.append((score(c, s, t)['common_median'], start, c))
            _, start, b = min(tries, key=lambda x: x[0])
            b.start = start
        ra, rb = score(a, s, t), score(b, s, t)
        report[f.stem] = dict(no_change=base, global_fit=ra, with_ma=rb, ma_start=getattr(b, 'start', 'mono'))
        (out_dir / f'{f.stem}.json').write_text(json.dumps(dict(global_fit=a.export(), with_ma=b.export(),
                                                                score=report[f.stem]), indent=1))
        print(f.stem, '不调', round(base['common_median'], 2),
              '| 全局 常见色', round(ra['common_median'], 2), round(ra['common_p95'], 2), '全部', round(ra['median'], 2), round(ra['p95'], 2),
              '| 加色相区 常见色', round(rb['common_median'], 2), round(rb['common_p95'], 2), '全部', round(rb['median'], 2), round(rb['p95'], 2), flush=True)
    report_path.write_text(json.dumps(report, indent=1, ensure_ascii=False))


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], sys.argv[3:] or None)
