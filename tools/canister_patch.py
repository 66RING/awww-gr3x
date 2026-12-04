"""把重新渲染的胶片桶换进 IIIx 胶片页（work/pages720/orig），只改桶上印刷变了的地方。

页面上的三个桶 = GR1 的正面渲染图（full-preview/named-cartridges/{编号-1}.webp）按 CSS 摆上去的：
  .reel img { transform: rotate(--tilt); transform-origin: 50% 94%; filter: saturate(--saturation) brightness(--light) }
  截图时的尺寸（capture_gr1_sd.cjs 全屏）：  主桶 高 40.5cqw、-6°、亮度 1.08、彩色；
                                              近桶 高 22cqw、4°、亮度 .42、灰；  远桶 高 15.5cqw、6°、亮度 .34、灰。
  1cqw = 6.4 像素（640 宽），桶图 634x649，按"高 650"缩放。
所以旋转和缩放是已知的，只有位置要拟合：用旧桶图按候选位置画出来，和页面上桶身不透明处比，先粗搜再细到 1/8 像素。
然后在桶身印刷区（桶图坐标 SLEEVE 内、完全不透明处）直接换成新桶：和截图一样先按 2 倍画、再 Lanczos 缩回 1 倍，
颜色按"画出来的旧桶 ↔ 页面"逐通道线性校准（旧桶图就是当初上页面的那张时）；边缘 1 像素羽化，别的地方不动。
（试过"页面 += 新 − 旧"：页面上的字比重画的锐，减不干净，留残影，所以改成整块替换。）
注意 GR1 的 named-cartridges/17.webp 已被 V43 改成 TRI-X，不再是页面上那张 Classic Mono，所以第 18 卷不做颜色校准。
胶片桶区（x < 383）在 720 版和 640 母版里像素相同（重排插入的列都在右边），所以直接改 720 版。

哪些页受影响：GR1 浏览顺序（film_order.OLD）里每页的主桶 = 本卷、近桶 = 下一卷、远桶 = 下下卷。
新桶图：work/canister_new/{编号-1}.webp（tools/canister/render_reels.py --named-cartridges --film-id 编号 渲染）；
第 18 卷背景桶换成 V43 TRI-X（电脑交互预览里嵌的那张，和 R18 页面主桶同一张图）。
之后：tune_canister（orig → tuned，只跑改过的页）→ renumber → make_pages → make_film_icons。
用法：.venv/bin/python -I tools/canister_patch.py 3 6 8 11 18
"""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from film_order import OLD

GR1 = LAB / 'assets/named-cartridges'
NEW = LAB / 'work/canister_new'
ORIG = LAB / 'work/pages720/orig'
CQW = 6.4
SLOTS = {   # 偏移: (高 cqw, 倾角, 亮度, 饱和度)
    0: (40.5, -6.0, 1.08, 1),
    1: (22.0, 4.0, .42, 0),
    2: (15.5, 6.0, .34, 0),
}
WINDOW = (0, 60, 383, 440)      # 桶区（x0, y0, x1, y1）
SLEEVE = (336, 100, 622, 600)   # 桶图上桶身印刷区（侧边条右边起），634x649 坐标
# 三个桶的位置所有页相同（同一个模板）；下面是 R03/R06/R08/R11/R21/R30 等桶图可信页拟合出来的一致值。
# 标签和旧图对不上的页（第 18 卷背景桶、远桶被遮挡多的页）单独拟合会跑偏，所以直接用定值。
FIXED_T = {0: (159.75, 357.875), 1: (257.375, 298.75), 2: (305.875, 260.625)}
SEARCH = {0: ((60, 260), (300, 430)), 1: ((190, 340), (190, 360)), 2: ((250, 383), (140, 300))}


def sprite(path):
    return np.asarray(Image.open(path).convert('RGBA'), float)


def trix_sprite():
    import base64
    import io
    from make_r18_trix import SPRITE_HTML
    t = SPRITE_HTML.read_text(encoding='utf-8')
    media = json.loads(t.partition('const media = ')[2].partition('\n')[0][:-1])
    return np.asarray(Image.open(io.BytesIO(base64.b64decode(media['cartridges']['17'].split(',', 1)[1]))).convert('RGBA'), float)


def css_filter(a, light, sat):
    rgb = a[..., :3]
    if sat == 0:
        rgb = (rgb @ np.array([.2126, .7152, .0722]))[..., None].repeat(3, 2)
    rgb = np.clip(rgb * light, 0, 255)
    al = a[..., 3:] / 255
    return np.concatenate([rgb * al, al], 2)          # 预乘


def draw(pm, slot, T, ss=1):
    """预乘 RGBA 桶图 → 桶区画布（窗口坐标，ss 倍超采样后平均回 1 倍）。T = 转轴点在页面上的位置"""
    h, tilt, _, _ = SLOTS[slot]
    s = h * CQW / 650
    th = np.radians(tilt)
    c, si = np.cos(th), np.sin(th)
    piv = np.array([.5 * pm.shape[1], .94 * pm.shape[0]])
    x0, y0, x1, y1 = WINDOW
    W, H = (x1 - x0) * ss, (y1 - y0) * ss
    # 输出像素 (X, Y) → 页面 q = (X+.5)/ss + (x0, y0) → 桶图 p = piv + R(-tilt)(q - T)/s
    a, b = c / s / ss, si / s / ss
    d, e = -si / s / ss, c / s / ss
    qx0, qy0 = .5 / ss + x0 - T[0], .5 / ss + y0 - T[1]
    cx = piv[0] + (c * qx0 + si * qy0) / s - .5
    cy = piv[1] + (-si * qx0 + c * qy0) / s - .5
    out = []
    for k in range(4):
        im = Image.fromarray(pm[..., k].astype(np.float32))
        out.append(np.asarray(im.transform((W, H), Image.Transform.AFFINE, (a, b, cx + .5, d, e, cy + .5),
                                           resample=Image.Resampling.BICUBIC), float))
    o = np.stack(out, 2)
    if ss > 1:      # 和截图一样：高倍画完用 Lanczos 缩回（预乘通道各自缩）
        o = np.stack([np.asarray(Image.fromarray(o[..., k].astype(np.float32)).resize(
            (W // ss, H // ss), Image.Resampling.LANCZOS), float) for k in range(4)], 2)
    return o


def sleeve_mask(shape):
    m = np.zeros(shape[:2] + (4,), float)
    x0, y0, x1, y1 = SLEEVE
    m[y0:y1, x0:x1, 3] = 1
    return m


def fit(page, pm, slot, cover=None):
    """拟合转轴点位置：只比桶图完全不透明、又没被前面的桶挡住的像素（截尾平均，防遮挡）"""
    def err(T):
        o = draw(pm, slot, T)
        m = o[..., 3] > .995
        if cover is not None:
            m &= cover < .005
        if m.sum() < 200:
            return 1e9
        d = np.abs(o[..., :3] - page).max(2)[m]
        return np.sort(d)[: int(len(d) * .9)].mean()
    (xa, xb), (ya, yb) = SEARCH[slot]
    best = min(((err((x, y)), (x, y)) for x in range(xa, xb, 4) for y in range(ya, yb, 4)))
    for step in (2, 1, .5, .25, .125):
        x, y = best[1]
        best = min([best] + [(err((x + dx * step, y + dy * step)), (x + dx * step, y + dy * step))
                             for dx in (-1, 0, 1) for dy in (-1, 0, 1)])
    return best[1], best[0]


def main(films):
    films = [int(f) for f in films]
    jobs = {}
    for f in films:
        i = OLD.index(f)
        for off in (0, 1, 2):
            if f == 18 and off == 0:
                continue            # R18 主桶已由 make_r18_trix 换好
            jobs.setdefault(OLD[(i - off) % 30], []).append((off, f))
    report = {}
    x0, y0, x1, y1 = WINDOW
    for p, items in sorted(jobs.items()):
        path = ORIG / f'R{p:02d}A.png'
        page = np.asarray(Image.open(path).convert('RGB'), float)
        win = page[y0:y1, x0:x1]
        delta = np.zeros_like(win)
        # 遮挡：近桶被主桶挡，远桶被主桶和近桶挡（用这一页实际在前面的两张旧桶图画出覆盖范围）
        i = OLD.index(p)
        front = [css_filter(sprite(GR1 / f'{p - 1}.webp'), *SLOTS[0][2:]),
                 css_filter(sprite(GR1 / f'{OLD[(i + 1) % 30] - 1}.webp'), *SLOTS[1][2:])]
        covers = {0: None,
                  1: draw(front[0], 0, FIXED_T[0], 2)[..., 3]}
        covers[2] = 1 - (1 - covers[1]) * (1 - draw(front[1], 1, FIXED_T[1], 2)[..., 3])
        for off, f in sorted(items):
            h, tilt, light, sat = SLOTS[off]
            old = css_filter(sprite(GR1 / f'{f - 1}.webp'), light, sat)
            new = css_filter(trix_sprite() if f == 18 else sprite(NEW / f'{f - 1}.webp'), light, sat)
            T, cover = FIXED_T[off], covers[off]
            m = draw(old, off, T)
            sel = m[..., 3] > .995
            if cover is not None:
                sel &= cover < .005
            e = float(np.abs(m[..., :3] - win).max(2)[sel].mean())
            dn = draw(new, off, T, 2)
            do = draw(old, off, T, 2)
            area = draw(sleeve_mask(new.shape) * (new[..., 3:] > .999), off, T, 2)[..., 3]
            area = np.clip((area - .5) * 2, 0, 1)                 # 收进去半像素，边上羽化
            if off and cover is not None:
                area *= 1 - np.clip(cover * 1.5, 0, 1)
            # 颜色校准：旧桶画出来 vs 页面，逐通道 page ≈ k * 画 + b（只在 f≠18 时，旧图可信）
            k, b = np.ones(3), np.zeros(3)
            sel = area > .99
            if f != 18 and sel.sum() > 300:
                for c in range(3):
                    k[c], b[c] = np.polyfit(do[..., c][sel], win[..., c][sel], 1)
            rgb = np.clip(dn[..., :3] * k + b, 0, 255)
            base = win + delta
            delta += (rgb - base) * area[..., None]
            report[f'R{p:02d} {["主桶", "近桶", "远桶"][off]} 第{f}卷'] = dict(
                T=T, 拟合误差=round(float(e), 2), 校准=[round(float(v), 3) for v in k] + [round(float(v), 1) for v in b],
                替换像素=int((area > .5).sum()))
        out = page.copy()
        out[y0:y1, x0:x1] = np.clip(win + delta, 0, 255)
        Image.fromarray(out.round().astype(np.uint8)).save(path)
    for k, v in report.items():
        print(k, v)
    return sorted(jobs)


if __name__ == '__main__':
    pages = main(sys.argv[1:])
    print('改过的页：', ' '.join(f'R{p:02d}A' for p in pages))
