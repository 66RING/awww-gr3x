"""V19 卡上页面（机主 2026-12-01：「都按 V18 来」——版式、字号、断行全照 V18，只改下面这些）：
  · A02A 免责协议：加一段「本固件不影响原相机的所有功能，不装卷时，就是原厂的使用方式。」；
  · A03A 开发目的：原文；「理光GR3x」写成「理光 GR IIIx」；最后一句写成「我只是想让你们手里的 GR IIIx 更完美一些，
    因为 — 爱物为玩。」，并进上一段，不单独成段；
  · G02A 怎么导入：第 1 步按新文件名规则写；G03A 注意事项：去掉「这台 GR IIIx 拍的照片原样放进去就行」，
    加一条「文件名 最多 8 个字母或数字，如 AWWW0001.jpg」；
  · 所有标签页右下角放爱物为玩徽章（关于页、胶片页本来就有，同样大小和位置）：
      有面板的页（C / D / G02 / G03）= 关于页同位 48 px；拍摄规则 C04A/B 最后一行字伸到右边 → 28 px 往角里收；
      没面板的页（S 质感、M01A）= 胶片页同位 44 px（右边齐内容边、离底栏 10 px）；
      收藏为空（固件整页叠加 OV_FAV_EMPTY）= 同 44 px，另出一份 src/awww19_overlay.bin；
      关机「选择画面」G01A/B/C 不放：右下角是固件画的「已配置 / 未配置」标签，放不下。
  · 第一个标签「AWWW相机」改叫「相机」（机主 2026-12-01）：128 页顶栏左边全部重画（右边页码不动），
    收藏顶栏叠加 TAB_FAV、收藏空页也照新标签名画；面板里的标题「AWWW 相机」不改。
  · A01A 本机信息：页面不变；测试用的诊断数字是固件盖上去的，V19 固件里去掉（src/v19_film.s）。
其余页、52 个卷盒文件照 V18 原样（work/pages720/v18，tools/pages18.py 生成）。共享源文件一个不改（运行时换字）。
输出 work/pages720/v19（png + blocks.json + KnnA.CAN）、src/awww19_overlay.{bin,inc}；再跑 tools/make_pages19.py。
用法：.venv/bin/python -I tools/pages19.py [--selftest]
"""
import shutil
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import design_v9 as D9
import design_v10 as D10
import v19_text as VT                    # 运行时换字的钩子（版式照 V18，共享源文件不改）
import pages13 as P13
import design_cam13 as C
from build_awww import LAB

SRC = LAB / 'work/pages720/v18'
OUT = LAB / 'work/pages720/v19'
T, G, S = D.TEXT2, D.GOLD, D.SUB

# ---------------------------------------------------------------- 文字：旧（V18 第一段 / 第一条 / 整句）→ 新
ABOUT_PARAS = {
    '本固件由爱物为玩个人开发，免费提供，与理光（RICOH）公司无关，未经理光授权或认可。': [
        '本固件由爱物为玩个人开发，免费提供，与理光（RICOH）公司无关，未经理光授权或认可。',
        '本固件不影响原相机的所有功能，不装卷时，就是原厂的使用方式。',
        '刷入本固件可能使相机无法启动、功能异常或数据丢失，也可能影响官方保修。刷机前请备份，并自行承担全部风险。',
        [('本固件禁止商用和倒卖。', G)],
    ],
    '爱物为玩开发的这个相机内程序，是因为特别喜欢理光相机，所以想让这台理光GR3x更好用。': [
        '爱物为玩开发的这个相机内程序，是因为特别喜欢理光相机，所以想让这台理光 GR IIIx 更好用。',
        [('我把选胶片和调质感放在了取景时伸手就能找到的位置，让你在按快门前就能决定想要的风格。它还是那台熟悉的 GR，只是多了一点可玩的空间。'
          '我只是想让你们手里的 GR IIIx 更完美一些，因为 — ', T), ('爱物为玩。', G)],
    ],
}
SD_TEXT = {'放进文件夹（不用改名）': '放进文件夹（文件名最多 8 位）'}
SD_BULLETS = {'建议 ': [
    [('建议 ', T), ('3:2 横图、720 × 480、单张 400 KB 以内', G)],
    [('文件名', T), ('最多 8 个字母或数字', G), ('，如 AWWW0001.jpg', T)],
    '机内最多存 20 张，按文件名排序',
    [('卡上', T), ('没有这个文件夹', G), ('时，机内的图不动', T)],
    '配置的图被删掉或读不出来，关机照原厂显示',
    '只换关机那一下的画面，不影响拍照和其他功能',
]}

# ---------------------------------------------------------------- 徽章位置 (x, y, 边长)
LOGO_PANEL = (D.PANEL_BOX[2] - 62, D.PANEL_BOX[3] - 62, 48)       # 关于页同位
LOGO_RULES = (656, 376, 28)                                     # 拍摄规则：最后一行字到 x 652、y 385
LOGO_OPEN = (D.W - D.M - 44, D.FOOT - 54, 44)                   # 胶片页同大小、离底栏同距，右边齐内容边 696
TAB0_OLD, TAB0_NEW = 'AWWW相机', '相机'
NO_LOGO = {'G01A', 'G01B', 'G01C'}                              # 右下角是固件画的配置标签


def logo_pos(name):
    if name[0] in 'AR' or name in NO_LOGO:
        return None                                             # 关于页、胶片页本来就有
    if name in ('C04A', 'C04B'):
        return LOGO_RULES
    if name[0] in 'CDG':
        return LOGO_PANEL
    if name[0] in 'SM':
        return LOGO_OPEN
    raise ValueError(name)


def with_hooks(fn):
    VT.TEXT, VT.BULLETS, VT.PARAS = SD_TEXT, SD_BULLETS, ABOUT_PARAS
    VT.ON = True
    p0 = D9.paragraphs
    D9.paragraphs = VT.paragraphs                               # design_v9 是 from-import 的，单独挂一下
    try:
        return fn()
    finally:
        D9.paragraphs = p0
        VT.ON = False


def about(k):
    return P13.repaint_header(D9.about_page(k).convert('RGB'), 5)


def changed_pages():
    return with_hooks(lambda: {'A02A': about(1), 'A03A': about(2),
                               'G02A': P13.sd_template(1), 'G03A': P13.sd_template(2)})


_FAV0 = D10.fav_empty


def fav_empty():
    t0, C.TABS[0] = C.TABS[0], TAB0_OLD
    try:
        im = _FAV0().convert('RGB')
    finally:
        C.TABS[0] = t0
    D.put_logo(im, *LOGO_OPEN)
    return retab(im)


def overlays19():
    """design_v10.overlays 照生成（不改它时和 src/awww13_overlay.bin 逐字节相同，--selftest 查），只换收藏空页"""
    f0 = D10.fav_empty
    with tempfile.TemporaryDirectory() as td:
        (Path(td) / 'src').mkdir()
        lab0 = D10.LAB
        D10.LAB = Path(td)
        D10.fav_empty = fav_empty
        C.TABS[0] = TAB0_NEW
        try:
            D10.overlays()
        finally:
            D10.LAB, D10.fav_empty = lab0, f0
            C.TABS[0] = TAB0_OLD
        blob = (Path(td) / 'src/awww10_overlay.bin').read_bytes()
        inc = (Path(td) / 'src/awww10_overlay.inc').read_text()
    (LAB / 'src/awww19_overlay.bin').write_bytes(blob)
    (LAB / 'src/awww19_overlay.inc').write_text(
        inc.replace('tools/design_v10.py 生成', 'tools/pages19.py 生成（design_v10.overlays + 收藏空页右下角徽章）'))
    return len(blob)


def tab_x(names):
    f = D.font(C.TAB_FONT, 'Semibold')
    xs, x = [], D.M
    for n in names:
        w = f.getlength(n)
        xs.append((x, x + w - 1))
        x += w + C.TAB_GAP
    return xs


def active_tab(im):
    """旧顶栏（V18 标签名）下划线在哪个标签下面"""
    a = np.asarray(im.convert('RGB')).astype(int)
    hits = [k for k, (x0, x1) in enumerate(tab_x([TAB0_OLD] + C.TABS[1:])) if (np.abs(a[53, int(x0) + 2:int(x1) - 1] - D.GOLD).sum(-1) < 40).all()]
    assert len(hits) == 1, hits
    return hits[0]


def retab(im):
    k = active_tab(im)
    d = ImageDraw.Draw(im)
    d.rectangle((0, 0, C.TAB_CLEAR_X, D.HEAD - 1), fill=D.BG)
    t0, C.TABS[0] = C.TABS[0], TAB0_NEW
    try:
        C.header(d, k)
    finally:
        C.TABS[0] = t0
    return im


def build():
    if OUT.exists():
        shutil.rmtree(OUT)
    shutil.copytree(SRC, OUT)
    pages = changed_pages()
    for p in sorted(OUT.glob('*.png')):
        n = p.stem
        im = pages.get(n) or Image.open(p).convert('RGB')
        pos = logo_pos(n)
        if pos:
            D.put_logo(im, *pos)
        retab(im)
        im.save(p)
        pages[n] = im
    return pages


def selftest():
    """不换字时：A02A / A03A / G02A / G03A 和 V18 卡上的逐像素相同；收藏叠加和 awww13 逐字节相同"""
    same = []
    for n, im in {'A02A': about(1), 'A03A': about(2), 'G02A': P13.sd_template(1), 'G03A': P13.sd_template(2)}.items():
        a = np.asarray(im.convert('RGB'))
        b = np.asarray(Image.open(SRC / f'{n}.png').convert('RGB'))
        same.append((n, int((a != b).any(-1).sum())))
    with tempfile.TemporaryDirectory() as td:
        (Path(td) / 'src').mkdir()
        lab0 = D10.LAB
        D10.LAB = Path(td)
        try:
            D10.overlays()
        finally:
            D10.LAB = lab0
        same.append(('overlay', int((Path(td) / 'src/awww10_overlay.bin').read_bytes() != (LAB / 'src/awww13_overlay.bin').read_bytes())))
    print('不同像素 / 字节：', same)
    return all(v == 0 for _, v in same)


def preview(pages):
    """给机主确认：上半 = 改了字的四页（V18 | V19）；下半 = 各类标签页加徽章后的样子"""
    pairs = ['A02A', 'A03A', 'G02A', 'G03A']
    logos = ['C01A', 'C02A', 'C04A', 'D01A', 'S01A', 'S24A', 'M01A', 'FAV']
    pad, lab = 24, 40
    cols = 4
    rows2 = (len(logos) + cols - 1) // cols
    sh = Image.new('RGB', (D.W * cols + pad * (cols + 1), 60 + (D.H + lab) * (2 + rows2) + 40 + pad), (14, 13, 12))
    sd = ImageDraw.Draw(sh)
    f, fb = D.font(22, 'Medium'), D.font(26, 'Semibold')
    sd.text((pad, 44), '一、改字的四页（左 V18 原版，右 V19）', font=fb, fill=(240, 232, 216), anchor='ls')
    y = 60
    for k, n in enumerate(pairs):
        x = pad + (k % 2) * 2 * (D.W + pad)
        yy = y + (k // 2) * (D.H + lab)
        sd.text((x, yy + 28), f'{n}  V18', font=f, fill=(170, 160, 146), anchor='ls')
        sd.text((x + D.W + pad, yy + 28), f'{n}  V19', font=f, fill=D.GOLD, anchor='ls')
        sh.paste(Image.open(SRC / f'{n}.png').convert('RGB'), (x, yy + lab))
        sh.paste(pages[n], (x + D.W + pad, yy + lab))
    y += 2 * (D.H + lab) + 40
    sd.text((pad, y - 8), '二、标签页右下角加徽章（举例；关于页、胶片页本来就有）', font=fb, fill=(240, 232, 216), anchor='ls')
    names = {'C01A': 'AWWW相机 · 面板页 48px', 'C02A': '当前胶卷 48px', 'C04A': '拍摄规则 · 字长，28px 收进角里',
             'D01A': '装卷确认 48px', 'S01A': '质感 · 无面板 44px（同胶片页）', 'S24A': '质感（录像）44px',
             'M01A': '还没拍完提示 44px', 'FAV': '收藏为空（固件叠加）44px'}
    for k, n in enumerate(logos):
        x = pad + (k % cols) * (D.W + pad)
        yy = y + (k // cols) * (D.H + lab)
        sd.text((x, yy + 28), names[n], font=f, fill=(220, 210, 190), anchor='ls')
        sh.paste(fav_empty() if n == 'FAV' else pages[n], (x, yy + lab))
    p = LAB / 'work/v19/V19_页面改动_待确认.png'
    sh.save(p)
    return p


if __name__ == '__main__':
    if '--selftest' in sys.argv:
        sys.exit(0 if selftest() else 1)
    pages = build()
    print(len(list(OUT.glob('*.png'))), '页 →', OUT.relative_to(LAB), '；全部重画顶栏')
    print('叠加', overlays19(), '字节 → src/awww19_overlay.bin')
    print(preview(pages).relative_to(LAB))
