"""拟合结果样张：每行一卷，列 = 原图 / G2P 目标 / IIIx 全局拟合 / IIIx 加色相区。参数从 work/iiix_fit/Lnn.json（真机格式）读回，
所以样张反映的是量化后的真机参数。另打印样张上逐像素 ΔE2000 中位数。
用法：fit_compare.py <G2P 目录> <样图> <输出 PNG>"""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
import g2p
from iiix_fit import KNOTS, YCC, Film, de2000, to_lab

ROWS = [('L05', 'Portra 400'), ('L06', 'Ektar 100'), ('L22', 'Superia 800'), ('L12', 'Provia 100F'), ('L13', 'Velvia 50'), ('L29', '电影黄')]


def from_export(e, ma):
    m = Film(use_ma=ma)
    m.K = np.array(e['K_q13']) / 8192
    c = np.array(e['curves_14bit']) / 16383
    m.C = np.stack([np.interp(np.linspace(0, 1, KNOTS), np.linspace(0, 1, 256), r) for r in c])
    m.P = np.linalg.solve(YCC, np.array(e['csp_q8']) / 256)
    if ma:
        m.M = np.array(e['ma_rgb_q10']) / 1024
    return m


def main(g2p_dir, sample, out, fit_dir='work/iiix_fit_lin'):
    img = Image.open(sample).convert('RGB')
    img.thumbnail((300, 300))
    s = np.asarray(img, float).reshape(-1, 3) / 255
    h, w = img.size[1], img.size[0]
    font = ImageFont.truetype('/System/Library/Fonts/Hiragino Sans GB.ttc', 16)
    heads = ['原图', 'G2P 目标', 'IIIx 全局', 'IIIx 加色相区']
    sheet = Image.new('RGB', (110 + 4 * (w + 8), 30 + len(ROWS) * (h + 8)), (24, 24, 24))
    d = ImageDraw.Draw(sheet)
    for j, t in enumerate(heads):
        d.text((110 + j * (w + 8), 6), t, fill=(230, 230, 230), font=font)
    for i, (n, name) in enumerate(ROWS):
        fit = json.loads((Path(fit_dir) / f'{n}.json').read_text())
        tgt = g2p.apply(g2p.load(Path(g2p_dir) / f'{n}.G2P'), s) / 255
        outs = [s, tgt, from_export(fit['global_fit'], False)(s), from_export(fit['with_ma'], True)(s)]
        lt = to_lab(tgt)
        print(n, name, '样张 ΔE 中位  全局', round(float(np.median(de2000(to_lab(outs[2]), lt))), 2),
              ' 加色相区', round(float(np.median(de2000(to_lab(outs[3]), lt))), 2))
        y = 30 + i * (h + 8)
        d.text((8, y + h // 2 - 10), name, fill=(230, 230, 230), font=font)
        for j, o in enumerate(outs):
            sheet.paste(Image.fromarray((o.reshape(h, w, 3) * 255).round().clip(0, 255).astype(np.uint8)), (110 + j * (w + 8), y))
    sheet.save(out)


if __name__ == '__main__':
    main(*sys.argv[1:])
