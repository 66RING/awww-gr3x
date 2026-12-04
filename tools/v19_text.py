"""V19 文字精简对比（机主 2026-12-01："只优化文字描述吧，每个版面的文字，优化简约一些，我看看对比"）。
版式完全照 V18（同一套画图函数），只换文字：运行时把旧字串换成新字串，共享源文件一个不改。
左 = V18 卡上的页（work/pages720/v18），右 = V19 精简后。N（作废张数）两边都画一个示例 12。
输出 work/v19/文字对比_*.png
用法：.venv/bin/python -I tools/v19_text.py [--selftest]
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import design_v11 as D11
import design_v12 as D12
import design_cam13 as C
import make_menu18 as MN
import pages13 as P13
import pages18 as P18
from build_awww import LAB

V18 = LAB / 'work/pages720/v18'
OUT = LAB / 'work/v19'
T, G, S = D.TEXT2, D.GOLD, D.SUB
SD = C.SD_DIR

# ---------------------------------------------------------------- 单独画的整句：旧 → 新（'' = 不画）
TEXT = {
    # 当前胶卷
    '相机是空的，等你装一卷': '',
    '可以回放看片了；再选一卷按 OK 上卷': '可以回看了，再上下一卷',
    # 怎么拍
    '本页第一项，←→ 切到「开」': '←→ 切到「开」',
    '在胶片页或收藏页选一卷，按 OK 选「装」，从第 1 张开始': '胶片页选一卷，按 OK 装上',
    '按下快门后，右拨 ADJ 过片': '拍完右拨 ADJ 过片',
    '这一卷完成：回放看片，再上下一卷': '回放看片，再上下一卷',
    # 作废四页
    '作废后，这一卷拍的照片会从卡上删掉': '照片会从卡上删掉',
    '请稍候，别关机、别拔卡': '别关机、别拔卡',
    '胶片已见光，这一卷作废了': '这一卷作废了',
    '现在的卡不是装这一卷时用的卡': '卡换过了，这一卷已作废',
    '为了不删错，照片都留着；这一卷已作废': '为了不删错，照片都留着',
    # 装卷确认
    '是否装入这一卷？': '装这一卷？',
    '一卷 36 张，从第 1 张开始': '36 张，从第 1 张开始',
    '装上以后要拍满 36 张才能回看、换卷；': '拍满 36 张才能回看、换卷。',
    '中途关掉 AWWW 相机，这一卷作废。': '中途关掉，这一卷作废。',
    # 关机画面 · 怎么导入
    '放进文件夹（不用改名）': '放图',
    ' 文件夹，JPG 放进去': '，JPG 放进去',
    '自动扫描：新图导入机内，卡上删掉的机内也删': '自动导入；卡上删了，机内也删',
    '「选择画面」里 ←→ 挑，OK 设为关机画面': '「选择画面」里 ←→ 挑',
    '图存在机内：格式化卡、拔卡，关机画面照常。': '文件名最多 8 个字母或数字，如 R0001234.JPG',
    # 质感
    '注意：质感页面所有效果作用于任何胶片。': '质感对所有胶片都生效。',
    '画幅功能仅在原相机3:2比例下生效。': '画幅只在机内 3:2 时生效。',
    '录像时只有画幅可调，其余几项只在拍照时生效。': '录像时只能调画幅。',
    '3:2、16:9 = 原机 16:9 不裁；其他比例从 16:9 中间裁。': '3:2、16:9 不裁，其他比例从中间裁。',
    '在相机菜单里改回 3:2 后可调整': '机内改回 3:2 才能调',
    '这五项只在拍照时生效': '只在拍照时生效',
    '切回拍照模式后，再打开这一页就能调整。': '切回拍照就能调。',
    '仅在 JPEG 模式下可用': '只在 JPEG 下可用',
    'RAW / RAW+JPEG 时这五项不生效': 'RAW / RAW+JPEG 不生效',
    '在相机菜单里把文件格式改成 JPEG 后，就能调整。': '文件格式改成 JPEG 就能调。',
}

# ---------------------------------------------------------------- 整段（按第一句认）：旧 → 新
PARAS = {
    '选一卷胶片装进相机，一卷 36 张。每拍一张都要过片，拍满一整卷才能回看照片。': [
        '一卷 36 张，拍一张，过一张。',
        '拍满才能回看。按快门之前，多想一秒。',
    ],
}
BULLETS = {
    '不能回放': [
        [('不能回放', G), ('，进不了原厂菜单', T)],
        [('不能换卷', G), ('；中途关开关 = 作废', T)],
        '待过片只能右拨 ADJ，或按 OK',
    ],
    '一次一张': [
        [('一次一张', G), ('：不连拍、不定时、不录像', T)],
        'U1–U3 不能拍，用 P / Av / Tv / M',
        '关机不丢进度',
        [('不开 AWWW 相机，', T), ('胶片和质感照样能用', G)],
    ],
    '建议 ': [
        [('建议 ', T), ('3:2、720 × 480、400 KB 以内', G)],
        [('文件名', T), ('最多 8 个字母或数字', G), (' + .JPG', T)],
        '这台 GR IIIx 拍的照片直接放',
        '机内最多 20 张，按文件名排',
        '图存在机内，格式化卡、拔卡都照常',
        '图读不出来，关机照原厂',
    ],
}
# 作废三页带 N 的那一行（make_menu18.LINES 同格式；V19 固件要按这个重算 N 的位置）
LINES = {**MN.LINES, 'C01D': ('正在删除', '张照片', D.GOLD), 'C01E': ('已删除', '张照片', D.GOLD)}

# ---------------------------------------------------------------- 运行时换字（只在画 V19 时打开）
ON = False
_text, _paras, _bullets = ImageDraw.ImageDraw.text, D.paragraphs, C.bullets
_lines = dict(MN.LINES)


def _key(x):
    return x if isinstance(x, str) else x[0][0]


def text(self, xy, s, *a, **k):
    if ON and isinstance(s, str) and s in TEXT:
        s = TEXT[s]
    return _text(self, xy, s, *a, **k)


def paragraphs(d, y, paras, *a, **k):
    if ON and paras and _key(paras[0]) in PARAS:
        paras = PARAS[_key(paras[0])]
    return _paras(d, y, paras, *a, **k)


def bullets(d, y, lines, *a, **k):
    if ON and lines and _key(lines[0]) in BULLETS:
        lines = BULLETS[_key(lines[0])]
    return _bullets(d, y, lines, *a, **k)


ImageDraw.ImageDraw.text = text
D.paragraphs = paragraphs
C.bullets = bullets


def segs_at(d, x, y, segs, f, center=False):
    if center:
        x = x - sum(f.getlength(t) for t, _ in segs) / 2
    for t, c in segs:
        d.text((x, y), t, font=f, fill=c, anchor='ls')
        x += f.getlength(t)


def roll_none(im, d):
    """C02A：几段拼的那两行盖掉重写"""
    foot = C.p_roll(im, d, 'none')
    d = ImageDraw.Draw(im)
    x = C.PX0 + 148
    d.rectangle((x, 158, C.PX1 - 4, 210), fill=D.PANEL)
    f = D.font(16, 'Medium')
    segs_at(d, x, 176, [('去', T), ('胶片', G), ('页选一卷，', T)], f)
    segs_at(d, x, 202, [('按 ', T), ('OK', G), (' 上卷', T)], f)
    return foot


def off_roll(im, d):
    foot = P13.off_roll(im, d)
    d.rectangle((C.PX0, 254, C.PX1, 282), fill=D.PANEL)
    segs_at(d, (C.PX0 + C.PX1) / 2, 272, [('先在「相机开关」切到「', S), ('开', G), ('」', S)], D.font(16, 'Medium'), True)
    return foot


def draw_n(im, page, lines):
    """作废页 N 的示例（固件画的数）"""
    if page not in lines:
        return im
    im = im.copy()
    MN.LINES.clear()
    MN.LINES.update(lines)
    _, cx, _ = MN.slot(page)
    ImageDraw.Draw(im).text((cx, MN.V_BASE), '12', font=MN.v_font(), fill=lines[page][2], anchor='ms')
    return im


def render():
    """V19 精简版各页（只有带说明文字的页）"""
    global ON
    ON = True
    MN.LINES.clear()
    MN.LINES.update(LINES)
    try:
        cam = P13.cam_pages()
        cam['C02A'] = P13.cam_page(1, True, roll_none)
        cam['C02D'] = P13.cam_page(1, False, off_roll)
        pages = {**cam, **P18.void_pages(), **P13.dialog_pages(), **P13.sd_pages()}
        pages['S01A'] = D11.tex_page(0, 0)
        pages[f'S0{D11.ASPECT + 1}A'] = D11.tex_page(D11.ASPECT, 0)
        pages[f'S1{D11.ASPECT + 1}A'] = D11.tex_page(D11.ASPECT, 0, cam32=False)
        pages['S24A'] = P13.movie_tex_page5(0)
        pages['S0VA'] = D11.movie_page()
        pages['S0RA'] = D11.raw_page()
    finally:
        ON = False
        MN.LINES.clear()
        MN.LINES.update(_lines)
    return pages


def selftest():
    """开关关着时照 V18 重画，应和卡上的页逐像素一样（证明右边只换了字）"""
    import numpy as np
    pages = {**P13.cam_pages(), **P18.void_pages(), **P13.dialog_pages(), **P13.sd_pages(),
             'S01A': D11.tex_page(0, 0), 'S0RA': D11.raw_page(), 'S24A': P13.movie_tex_page5(0)}
    bad = []
    for n, im in pages.items():
        a = np.asarray(im.convert('RGB'), int)
        b = np.asarray(Image.open(V18 / f'{n}.png').convert('RGB'), int)
        if a.shape != b.shape or np.abs(a - b).max() > 0:
            bad.append((n, int((np.abs(a - b).sum(-1) > 0).sum()) if a.shape == b.shape else 'size'))
    print('重画 = V18：', len(pages) - len(bad), '/', len(pages), '不同：', bad)


GROUPS = [
    ('1_AWWW相机', [('C01A', '相机开关'), ('C02A', '当前胶卷 · 没上卷'), ('C02C', '当前胶卷 · 拍满'),
                   ('C02D', '当前胶卷 · 开关没开'), ('C03A', '怎么拍'), ('C04A', '拍摄规则')]),
    ('2_作废与装卷', [('C01C', '作废确认'), ('C01D', '删除中'), ('C01E', '删完'), ('C01F', '换过卡'),
                    ('D01A', '装卷确认')]),
    ('3_关机画面', [('G02A', '怎么导入（加文件名规则）'), ('G03A', '注意事项')]),
    ('4_质感', [('S01A', '质感页脚注'), (f'S0{D11.ASPECT + 1}A', '画幅页脚注'), (f'S1{D11.ASPECT + 1}A', '机内不是 3:2'),
              ('S24A', '录像画幅'), ('S0VA', '录像时'), ('S0RA', 'RAW 时')]),
]


def sheets(after):
    OUT.mkdir(parents=True, exist_ok=True)
    W, H, gap, lab = D.W, D.H, 16, 40
    outs = []
    for gname, items in GROUPS:
        sh = Image.new('RGB', (W * 2 + gap * 3, 44 + (H + lab + gap) * len(items)), (14, 13, 12))
        sd = ImageDraw.Draw(sh)
        hf = D.font(22, 'Semibold')
        sd.text((gap + W / 2, 32), 'V18 现在', font=hf, fill=(170, 160, 146), anchor='ms')
        sd.text((gap * 2 + W * 1.5, 32), 'V19 精简', font=hf, fill=D.GOLD, anchor='ms')
        y = 44
        for page, label in items:
            sd.text((gap, y + 28), f'{page}  {label}', font=D.font(19, 'Medium'), fill=(220, 210, 190), anchor='ls')
            before = draw_n(Image.open(V18 / f'{page}.png').convert('RGB'), page, _lines)
            sh.paste(before, (gap, y + lab))
            sh.paste(draw_n(after[page], page, LINES), (gap * 2 + W, y + lab))
            y += H + lab + gap
        p = OUT / f'文字对比_{gname}.png'
        sh.save(p)
        outs.append(p)
    return outs


if __name__ == '__main__':
    if '--selftest' in sys.argv:
        selftest()
    else:
        for p in sheets(render()):
            print(p.relative_to(LAB))
