"""V9 质感出图预览：用参考模型（tools/tex_model9.py，和固件逐字节一致）出各档效果，拼成一张图（在 tools/tex_preview.py 上改）。
样片：同 V8（GR1 实拍 ZC000302 左上部分，只读引用），放大到 6000x4000、YCbCr 4:2:2；红晕另用一张合成的夜景（暗底 + 灯）。
输出：work/v9/质感出图预览.png。只在本机看，不发出去。
用法：.venv/bin/python -I tools/tex_preview9.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tex_model9 as TM
from tex_preview import SRC, W, H, T, to_ycc, to_rgb, label
from build_awww import LAB

OUT = LAB / 'work/v9/质感出图预览.png'


def render(Y0, C0, lv, tabs, d=0, film=0, fmt=1):
    Y, C = Y0.copy(), C0.copy()
    TM.process(Y, C, fmt, lv, T, 256, TM.seed_of(T), tabs, d=d, film=film)
    return to_rgb(Y, C)


def night():
    """暗底 + 路灯 / 窗 / 车灯（亮点芯 255）"""
    rng = np.random.default_rng(5)
    yy, xx = np.mgrid[0:H, 0:W]
    rgb = np.zeros((H, W, 3))
    rgb[...] = (18, 22, 34)
    rgb[H * 2 // 3:] = (40, 38, 36)
    for _ in range(26):
        cx, cy, r = rng.integers(200, W - 200), rng.integers(200, H - 400), rng.integers(10, 60)
        m = np.exp(-((xx - cx) ** 2 + (yy - cy) ** 2) / (2.0 * r * r))
        rgb += m[..., None] * np.array((255, 235, 200)) * 1.6
    for x in (900, 2400, 4100):                          # 亮窗
        rgb[1600:2100, x:x + 500] = (255, 250, 230)
    return to_ycc(np.clip(rgb, 0, 255).astype(np.uint8))


def main():
    src = Image.open(SRC).convert('RGB').crop((0, 0, 4200, 2800)).resize((W, H), Image.LANCZOS)
    Y0, C0 = to_ycc(np.asarray(src))
    tabs = TM.load_tables()
    tiles = []
    small = lambda a: Image.fromarray(a).resize((900, 600), Image.LANCZOS)
    tiles.append(label(small(to_rgb(Y0, C0)), '原图（缩小）'))
    for k, name in ((1, '弱'), (2, '中'), (3, '强')):
        tiles.append(label(small(render(Y0, C0, (0, k, 0, 0), tabs)), f'V9 HDF 柔光 {name}（缩小）'))
    box = (2600, 2350, 3500, 2950)
    tiles.append(label(Image.fromarray(to_rgb(Y0, C0)).crop(box), '颗粒 关（1:1 局部）'))
    for k, name in ((1, '弱 6'), (2, '中 10'), (3, '强 16')):
        tiles.append(label(Image.fromarray(render(Y0, C0, (k, 0, 0, 0), tabs)).crop(box), f'V9 颗粒 {name}（1:1 局部）'))
    for k, name in ((1, '弱'), (3, '强')):                 # 手机看整张的感觉：1:3 缩小
        a = Image.fromarray(render(Y0, C0, (k, 0, 0, 0), tabs)).crop((1500, 1200, 4200, 3000)).resize((900, 600), Image.LANCZOS)
        tiles.append(label(a, f'V9 颗粒 {name}（1:3）'))
    nY, nC = night()
    tiles.append(label(small(to_rgb(nY, nC)), '夜景 原图（缩小）'))
    tiles.append(label(small(render(nY, nC, (0, 0, 0, 0), tabs, film=10)), 'V9 800T 红晕（缩小）'))
    crop = (2200, 1400, 3100, 2000)
    tiles.append(label(Image.fromarray(to_rgb(nY, nC)).crop(crop), '夜景 原图（1:1 局部）'))
    tiles.append(label(Image.fromarray(render(nY, nC, (0, 0, 0, 0), tabs, film=10)).crop(crop), 'V9 800T 红晕（1:1 局部）'))
    for d, name, k in ((1, '机顶朝左', -1), (3, '机顶朝右', 1), (2, '倒置', 2)):
        a = np.rot90(render(Y0, C0, (0, 0, 2, 0), tabs, d=d), k)
        tiles.append(label(Image.fromarray(np.ascontiguousarray(a)).resize((600, 900) if d != 2 else (900, 600), Image.LANCZOS)
                           .crop((0, 0, 900, 600)) if d == 2 else
                           Image.fromarray(np.ascontiguousarray(a)).resize((400, 600), Image.LANCZOS), f'时间戳 {name}（转正）'))
    tiles.append(label(small(render(Y0, C0, (2, 2, 2, 3), tabs)), '组合：颗粒中 + HDF 中 + 日期时间 + 2.35:1'))
    cols = 2
    rows = -(-len(tiles) // cols)
    sheet = Image.new('RGB', (cols * 910 + 10, rows * 610 + 10), (30, 30, 30))
    for i, t in enumerate(tiles):
        r, c = divmod(i, cols)
        sheet.paste(t, (10 + c * 910, 10 + r * 610))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(OUT)
    print(f'{OUT.relative_to(LAB)}：{len(tiles)} 格')


if __name__ == '__main__':
    main()
