# -*- coding: utf-8 -*-
"""AWWW 视频素材图录：把 GR1 和 GR IIIx 开发时出过的效果图 / 预览画面按时间收齐，去重，
导出一份原图文件夹 + 一本 PDF 图录。只读两个工程，输出到 work/v21/video_assets。
里面有用机主样张做的对照图，所以只给机主自己剪视频用，不放进对外的交付压缩包。"""
import datetime
import hashlib
import re
import shutil
import subprocess
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import manual21 as M21
from manual21 import Doc, esc, LAB

GR1 = LAB.parent / 'GR-2013-Color-Lab'
OUT = LAB / 'work/v21/video_assets'
IMG = OUT / '原图'
EXT = {'.png', '.jpg', '.jpeg'}
CJK = re.compile(r'[一-鿿]')
SKIP_DIRS = ('样张_只读_勿外传', '验证', 'manual', '回放图标', '关机默认图')


def files(root, recursive=True):
    it = root.rglob('*') if recursive else root.glob('*')
    for p in sorted(it):
        if p.is_file() and p.suffix.lower() in EXT and not p.name.startswith('._') \
                and not any(s in p.parts for s in SKIP_DIRS):
            yield p


def collect():
    items = []   # (部分, 版本标签, 路径)

    # ---- GR1 设计稿（九宫格风格研究）：完整画面 + 焦点逐格画面，不要零散图标和背景底图
    for d in sorted((GR1 / 'previews').glob('*-study')):
        for p in files(d, False):
            if CJK.search(p.stem) or p.stem.startswith('focus-'):
                items.append(('GR1', '菜单设计稿 · ' + d.name.replace('-study', ''), p))
    # ---- GR1 电脑里跑原厂代码出的菜单画面
    for d in sorted(GR1.glob('reports/menu-*')) + [GR1 / 'reports/submenu-background-fix', GR1 / 'reports/editor-interaction-v3']:
        if d.exists():
            for p in files(d):
                items.append(('GR1', '菜单离线画面 · ' + d.name.replace('menu-', ''), p))
    # ---- GR1 各版交付的预览图
    for d in sorted((GR1 / 'deliverables').iterdir()):
        if d.is_dir():
            m = re.search(r'V(\d+)', d.name)
            lab = d.name.replace('理光GR ', 'GR1 ').replace('AWWW ', 'GR1 AWWW ')
            for p in files(d):
                items.append(('GR1', lab, p))

    # ---- IIIx 各版给机主看的图
    W = LAB / 'work'
    for v in ['v1', 'v2', 'v4d', 'v7', 'v8', 'v9', 'v10', 'v11', 'v12', 'v13', 'v18', 'v19']:
        for p in files(W / v):
            if v == 'v19' and (p.stem.startswith('inv_') or p.stem.startswith('_')):
                continue
            items.append(('IIIx', 'IIIx ' + v.upper(), p))
    for d, lab in [('emu', '仿真画面'), ('hint', '提示页'), ('overlay', '叠加预览'), ('texture', '时间戳建模'),
                   ('iiix_fit', '色彩拟合'), ('g2p', '胶片样张'), ('gr1-reskin', 'GR1 素材改画'),
                   ('canister_v49', '胶卷桶')]:
        for p in files(W / d, False):
            if d == 'g2p' and re.fullmatch(r'L\d+', p.stem):   # 单卷色卡测试图，不是效果图
                continue
            items.append(('IIIx', 'IIIx ' + lab, p))
    # ---- 最终界面全集（V19 定稿的 720×480 页面）
    for p in files(W / 'pages720/v19', False):
        items.append(('FINAL', 'IIIx 定稿界面', p))
    return items


def mtime(p):
    return datetime.datetime.fromtimestamp(p.stat().st_mtime)


def build_set():
    seen, keep = set(), []
    raw = collect()
    for part, lab, p in raw:
        h = hashlib.sha256(p.read_bytes()).hexdigest()
        if h in seen:
            continue
        seen.add(h)
        keep.append((part, lab, p, mtime(p)))
    order = {'GR1': 0, 'IIIx': 1, 'FINAL': 2}
    keep.sort(key=lambda x: (order[x[0]], x[3] if x[0] != 'FINAL' else x[2].name))
    return keep, len(raw)


def safe(s):
    return re.sub(r'[\\/:*?"<>|\s]+', '_', s).strip('_')


def export(keep):
    for d in (IMG, OUT / 'pdf_img'):
        if d.exists():
            shutil.rmtree(d)
    rows = []
    for i, (part, lab, p, t) in enumerate(keep, 1):
        sub = {'GR1': '1 初代GR', 'IIIx': '2 GR IIIx', 'FINAL': '3 IIIx定稿界面'}[part]
        name = f'{i:03d}_{t:%m%d}_{safe(lab)}_{safe(p.stem)}{p.suffix.lower()}'
        dst = IMG / sub / name
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(p, dst)
        with Image.open(p) as im:
            w, h = im.size
        small = OUT / 'pdf_img' / f'{i:03d}.jpg'
        small.parent.mkdir(parents=True, exist_ok=True)
        with Image.open(p) as im:
            im = im.convert('RGB')
            im.thumbnail((1600, 1600), Image.LANCZOS)
            im.save(small, quality=88)
        rows.append((i, part, lab, p, t, small, w, h))
    return rows


CSS_EXTRA = r"""
.gal{display:grid;grid-template-columns:1fr 1fr;gap:5mm 6mm}
.gal.g3{grid-template-columns:1fr 1fr 1fr;gap:4mm 4mm}
.it img{display:block;width:100%;max-height:56mm;object-fit:contain;background:#f5f5f7;border-radius:1.4mm}
.g3 .it img{max-height:36mm}
.it .c{font-size:7pt;line-height:1.4;color:#424245;margin-top:1.2mm;word-break:break-all}
.it .c b{color:#a8823f;font-weight:600;margin-right:1mm}
.sec{font-size:8pt;color:#6e6e73;margin:-2mm 0 4mm}
"""


def gallery_pages(d, rows, title, eyebrow, per, cls):
    first = True
    for k in range(0, len(rows), per):
        chunk = rows[k:k + per]
        head = (f'<p class="eyebrow">{eyebrow}</p><h1 style="font-size:22pt">{esc(title)}</h1>'
                f'<p class="sec">{len(rows)} 张，按当时出图的时间排。编号和「原图」文件夹里的文件名开头一致。</p>') if first else \
            f'<p class="eyebrow">{eyebrow}</p>'
        first = False
        cells = ''.join(
            f'<div class="it"><img src="{dst.relative_to(OUT).as_posix()}"><div class="c"><b>{i:03d}</b>'
            f'{t:%m.%d %H:%M}　{esc(lab)}<br>{esc(p.stem)}　{w}×{h}</div></div>'
            for i, part, lab, p, t, dst, w, h in chunk)
        d.page(head + f'<div class="gal {cls}">{cells}</div>')


def main():
    keep, nraw = build_set()
    rows = export(keep)
    shutil.copytree(LAB / 'work/v21/diary_long/assets', OUT / 'assets', dirs_exist_ok=True)
    M21.CSS += CSS_EXTRA
    d = Doc('AWWW 视频素材图录', 'AWWW 相机 · 视频素材图录（自用，勿外传）')
    g1 = [r for r in rows if r[1] == 'GR1']
    g2 = [r for r in rows if r[1] == 'IIIx']
    g3 = [r for r in rows if r[1] == 'FINAL']
    d.page(f"""
<div style="position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center">
  <img src="assets/stamp.png" style="width:36mm;margin-bottom:18mm;opacity:.92">
  <div style="font-size:8.5pt;font-weight:600;color:#a8823f;letter-spacing:3pt;margin-bottom:5mm">VISUAL ARCHIVE</div>
  <div style="font-size:38pt;font-weight:600;letter-spacing:-1pt">视频素材图录</div>
  <div style="font-size:12pt;color:#6e6e73;margin-top:4mm;font-weight:300">两台 GR 开发时出过的全部效果图和预览画面，{len(rows)} 张</div>
  <div class="note warn" style="margin-top:16mm;width:150mm"><p style="margin:0">每张图的编号和「原图」文件夹里文件名开头的编号一致：在 PDF 里翻到要用的图，按编号去「原图」文件夹把原始文件拖进时间线，清晰度最高。
  里面有用你的样张做的对照图，只给自己剪视频用，不放进对外分享的压缩包。</p></div>
</div>""", 'cover', footer=False)
    gallery_pages(d, g1, '第一部分　初代 GR', 'PART 1 · RICOH GR (2013)', 6, '')
    gallery_pages(d, g2, '第二部分　GR IIIx', 'PART 2 · RICOH GR IIIx', 6, '')
    gallery_pages(d, g3, '附　IIIx 定稿界面全集', 'APPENDIX · FINAL SCREENS', 12, 'g3')
    h = OUT / '图录.html'
    h.write_text(d.html())
    pdf = OUT / 'AWWW 视频素材图录.pdf'
    subprocess.run([str(M21.tool('html2pdf_big')), str(h), str(pdf)], check=True, timeout=1500)
    print(f'收集 {nraw} 张，去重后 {len(rows)} 张（GR1 {len(g1)} / IIIx {len(g2)} / 定稿 {len(g3)}），PDF {len(d.pages)} 页')


if __name__ == '__main__':
    main()
