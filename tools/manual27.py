"""V27（manual22.py 复制来，那份不动）：固件换 V27（work/build/v27_已放行，照片真裁切 + 录像机内回放画幅），版本号、校验码跟着换；
03 安装前必读：「装过其他第三方固件的机器，先刷回原厂 1.60 再刷 AWWW」单列、标红放大，并加「最好先执行重设，再刷回原厂」（机主 2026-12-04）；
开发日记加 12.04（V23–V27），天数 / 版本数跟着改。以下是 V22 的说明：
V22（manual21.py 复制来，那份不动）：固件换 V22（work/build/v22_已放行），版本号、校验码跟着换；开发日记 12.01 加上 V22（800T 红晕门槛），版本数 +1。
V21（manual20.py 复制来，那份不动）：固件换 V21（work/build/v21_已放行），版本号、校验码、包大小跟着换；开发日记 12.01 加上 V21（开机 Fn 框），版本数 +1。
以下是 V20 的说明：
V20（manual19.py 复制来，那份不动）：固件换 V20（work/build/v20_已放行），版本号、校验码、包大小跟着换；开发日记 12.01 加上过热和 V20。
以下是 V19 的说明：
V19 说明书 + 开发日记（机主 2026-12-01：整合文件夹、使用说明、注意事项、安装方式、胶片介绍、免责协议，
汇总成 PDF，像专业说明书，爱物为玩 logo 点缀，简约高级、苹果风格；另要开发日记，记录日程，做视频用）。
HTML → PDF 用本机 WebKit（tools/html2pdf.swift，不用下载任何东西），检查用 tools/pdf2png.swift。
输出：
  work/v19/manual/{manual.html, diary.html, assets/}
  deliverables/AWWW V20版/（PDF ×2 + 拷到 SD 卡根目录 + 原厂固件 + 校验码）
用法：.venv/bin/python -I tools/manual19.py
"""
import hashlib
import html
import json
import shutil
import subprocess
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_cam13 as C
import film_text9 as FT
from film_order import ORDER10
from build_awww import LAB

M = LAB / 'work/v27/manual'
A = M / 'assets'
PAGES = LAB / 'work/pages720/v19'
CARD = LAB / 'work/awww_card_v19'
REL = LAB / 'work/build/v27_已放行'
STOCK = LAB / 'firmware/original/v1.60/fwdc243b.bin'
OUT = LAB / 'deliverables/AWWW V27版'
SHA = '25645d452c33f60c6fdb1400e554940eab584b9e50b6f0b6cb421caad3bc3b57'
STOCK_SHA = None
BIN = LAB / 'work/build/tools_bin'


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


# ---------------------------------------------------------------- 素材
def assets():
    A.mkdir(parents=True, exist_ok=True)
    for n in ['C01A', 'C02B', 'C03A', 'C04A', 'R05A', 'R10A', 'S01A', 'S03A', 'S04A', 'G01A', 'G02A', 'G03A',
              'A01A', 'A02A', 'A03A', 'D01A', 'C01B', 'S24A']:
        Image.open(PAGES / f'{n}.png').convert('RGB').save(A / f'{n}.png')
    for n in FT.TEXT:
        p = A / f'can{n:02d}.png'
        if not p.exists():
            C.can_img(n, 360).save(p)
    edge = Image.open(LAB / 'work/v18/给机主看_片边整屏.png').convert('RGB')
    edge.crop((0, 0, 720, 490)).save(A / 'edge.png')
    for n in ('stamp.png', 'wordmark.png'):          # V20：爱物为玩徽章 / 页脚字标（V19 时放进素材目录的那两张，原样拷来）
        shutil.copy2(LAB / 'work/v19/manual/assets' / n, A / n)


# ---------------------------------------------------------------- 样式
CSS = r"""
*{-webkit-print-color-adjust:exact;print-color-adjust:exact;box-sizing:border-box}
@page{size:210mm 297mm;margin:0}
html,body{margin:0;padding:0;background:#fff}
body{font-family:"PingFang SC","Helvetica Neue",sans-serif;color:#1d1d1f;-webkit-font-smoothing:antialiased}
.page{width:210mm;height:296mm;padding:22mm 20mm 24mm;position:relative;overflow:hidden;break-after:page}
.page:last-child{break-after:auto}
.foot{position:absolute;left:20mm;right:20mm;bottom:11mm;display:flex;justify-content:space-between;align-items:center;
  font-size:7.5pt;color:#86868b;letter-spacing:.3pt}
.foot img{height:4.2mm;opacity:.85}
.eyebrow{font-size:8.5pt;font-weight:600;color:#a8823f;letter-spacing:1.6pt;margin:0 0 3mm}
h1{font-size:30pt;font-weight:600;letter-spacing:-.6pt;line-height:1.15;margin:0 0 5mm}
h2{font-size:15pt;font-weight:600;letter-spacing:-.2pt;margin:9mm 0 3mm}
h3{font-size:11pt;font-weight:600;margin:6mm 0 1.5mm}
p,li{font-size:9.6pt;line-height:1.75;color:#1d1d1f;margin:0 0 2.4mm}
.lead{font-size:12.5pt;line-height:1.65;color:#424245;font-weight:400;margin-bottom:8mm}
.muted{color:#6e6e73}
.small{font-size:8.2pt;line-height:1.6;color:#6e6e73}
.gold{color:#a8823f}
.redbig{font-size:13pt;line-height:1.5;font-weight:700;color:#d70015;margin:3.2mm 0 1.4mm}
.redbig2{font-size:11pt;line-height:1.5;font-weight:600;color:#d70015;margin:0 0 1mm}
ul{padding-left:4.5mm;margin:0 0 3mm}
li{margin-bottom:1.6mm}
li::marker{color:#a8823f}
.rule{height:0;border-top:.5pt solid #d2d2d7;margin:7mm 0}
.shot{display:block;width:100%;border-radius:2.2mm;box-shadow:0 1.2mm 4mm rgba(0,0,0,.18)}
.cap{font-size:8pt;color:#6e6e73;margin:2.2mm 0 0;line-height:1.5}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:7mm 8mm}
.grid3{display:grid;grid-template-columns:1fr 1fr 1fr;gap:6mm 6mm}
.steps{counter-reset:s;list-style:none;padding:0}
.steps>li{counter-increment:s;position:relative;padding-left:11mm;margin-bottom:5mm}
.steps>li::before{content:counter(s);position:absolute;left:0;top:.3mm;width:6.4mm;height:6.4mm;border-radius:50%;
  border:.6pt solid #a8823f;color:#a8823f;font-size:8.5pt;font-weight:600;display:flex;align-items:center;justify-content:center}
.steps>li>b:first-child{display:block;font-size:10.5pt;margin-bottom:.8mm}
.note{background:#f5f5f7;border-radius:2.5mm;padding:4.5mm 5.5mm;margin:5mm 0}
.note p,.note li{font-size:9pt}
.warn{background:#fbf6ee;border-left:1mm solid #a8823f}
.kv{display:grid;grid-template-columns:30mm 1fr;gap:2mm 4mm;font-size:9.4pt;line-height:1.6}
.kv div:nth-child(odd){color:#6e6e73}
.tree{font-family:"SF Mono",Menlo,monospace;font-size:8.6pt;line-height:1.75;background:#f5f5f7;border-radius:2.5mm;padding:4.5mm 6mm;color:#1d1d1f;white-space:pre}
.mono{font-family:"SF Mono",Menlo,monospace;font-size:8pt;word-break:break-all;color:#424245}
table{border-collapse:collapse;width:100%;font-size:9pt}
td,th{border-bottom:.5pt solid #e5e5ea;padding:2.4mm 1mm;text-align:left;vertical-align:top;line-height:1.55}
th{font-weight:600;color:#6e6e73;font-size:8pt;letter-spacing:.6pt}
.film{display:grid;grid-template-columns:18mm 1fr;gap:3.5mm;align-items:start;padding:2.3mm 0;border-bottom:.5pt solid #e5e5ea}
.film img{width:18mm;height:18mm;object-fit:contain}
.film .no{font-size:7.5pt;color:#a8823f;font-weight:600;letter-spacing:.8pt}
.film .nm{font-size:10.5pt;font-weight:600;margin:.4mm 0 .2mm}
.film .ty{font-size:7.8pt;color:#86868b;margin-bottom:1mm}
.film .ds{font-size:8.4pt;line-height:1.55;color:#424245;margin:0}
.film .fit{font-size:8pt;color:#6e6e73;margin:.8mm 0 0}
.films{display:grid;grid-template-columns:1fr 1fr;column-gap:9mm}
.cover{padding:0;background:#fff}
.toc{list-style:none;padding:0;margin:0}
.toc li{display:flex;justify-content:space-between;font-size:11pt;padding:3.2mm 0;border-bottom:.5pt solid #e5e5ea;margin:0}
.toc li span:first-child b{color:#a8823f;font-weight:600;margin-right:4mm;font-size:9pt}
.day{display:grid;grid-template-columns:30mm 1fr;gap:6mm;padding:5.5mm 0;border-bottom:.5pt solid #e5e5ea}
.day .d{font-size:20pt;font-weight:600;letter-spacing:-.4pt;line-height:1}
.day .w{font-size:8pt;color:#a8823f;font-weight:600;letter-spacing:1pt;margin-top:2mm}
.day h3{margin:0 0 1.5mm;font-size:11.5pt}
.tag{display:inline-block;font-size:7.5pt;border:.5pt solid #a8823f;color:#a8823f;border-radius:3mm;padding:.3mm 2.2mm;margin:0 1.5mm 1.5mm 0}
.stat{font-size:28pt;font-weight:600;letter-spacing:-.6pt;line-height:1}
.statl{font-size:8.5pt;color:#6e6e73;margin-top:1.5mm}
"""


def esc(s):
    return html.escape(s)


def foot(label):
    return f'<div class="foot"><img src="assets/wordmark.png"><span>{esc(label)}</span><span class="pn"></span></div>'


class Doc:
    def __init__(self, title, footer):
        self.pages, self.title, self.footer = [], title, footer

    def page(self, body, cls='', footer=True):
        self.pages.append((cls, body, footer))

    def html(self):
        out = []
        for i, (cls, body, ft) in enumerate(self.pages):
            f = foot(self.footer).replace('<span class="pn"></span>', f'<span>{i + 1:02d}</span>') if ft else ''
            out.append(f'<section class="page {cls}">{body}{f}</section>')
        return (f'<!doctype html><html lang="zh-CN"><head><meta charset="utf-8"><title>{esc(self.title)}</title>'
                f'<style>{CSS}</style></head><body>{"".join(out)}</body></html>')


def img(n, cap=None, style=''):
    c = f'<p class="cap">{cap}</p>' if cap else ''
    return f'<div style="{style}"><img class="shot" src="assets/{n}.png">{c}</div>'


# ---------------------------------------------------------------- 说明书
def manual():
    d = Doc('AWWW 相机 使用说明书', 'AWWW 相机 · 使用说明书')
    d.page(f"""
<div style="position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center">
  <img src="assets/stamp.png" style="width:46mm;margin-bottom:22mm;opacity:.92">
  <div style="font-size:8.5pt;font-weight:600;color:#a8823f;letter-spacing:3pt;margin-bottom:5mm">FOR RICOH GR IIIx</div>
  <div style="font-size:44pt;font-weight:600;letter-spacing:-1.2pt">AWWW 相机</div>
  <div style="font-size:14pt;color:#6e6e73;margin-top:4mm;font-weight:300">把 GR 变成一台胶片机</div>
</div>
<div style="position:absolute;left:20mm;right:20mm;bottom:20mm;display:flex;justify-content:space-between;align-items:flex-end;font-size:8.5pt;color:#86868b">
  <div>使用说明书<br>固件 V1.0 · 构建 V27 · 基于理光原厂 1.60</div>
  <div style="text-align:right">爱物为玩<br>2026 年 12 月</div>
</div>""", 'cover', footer=False)

    toc = [('01', '写在前面', 3), ('02', '认识 AWWW', 4), ('03', '安装前必读', 5), ('04', '安装步骤', 6),
           ('05', '胶片与收藏', 7), ('06', '质感', 8), ('07', '相机：一卷 36 张', 9), ('08', '关机画面', 11),
           ('09', '胶片介绍 · 52 卷', 12), ('10', '刷回原厂与常见问题', 16), ('11', '免责协议', 17), ('12', '版本与校验', 18)]
    d.page('<p class="eyebrow">CONTENTS</p><h1>目录</h1><div style="height:6mm"></div><ul class="toc">' +
           ''.join(f'<li><span><b>{a}</b>{esc(b)}</span><span class="muted">{c:02d}</span></li>' for a, b, c in toc) + '</ul>')

    d.page("""
<p class="eyebrow">01 · 写在前面</p><h1>它还是那台熟悉的 GR，<br>只是多了一点可玩的空间。</h1>
<p class="lead">爱物为玩开发的这个相机内程序，是因为特别喜欢理光相机，所以想让这台理光 GR IIIx 更好用。</p>
<p>我把选胶片和调质感放在了取景时伸手就能找到的位置，让你在按快门前就能决定想要的风格。取景时按 <b>OK</b>，就能换一卷胶片、调一下颗粒，再回到拍摄，整个过程不用进原厂菜单。</p>
<p>如果愿意，还可以把它当成一台真正的胶片机：装上一卷 36 张，拍一张过一张，拍满之前不能回看。没有删除，也没有回看——按下快门之前，多想一秒。</p>
<p>不装卷、不打开 AWWW 的时候，它就是原厂的 GR IIIx：本固件不影响原相机的任何功能。</p>
<div class="rule"></div>
<p class="muted">我只是想让你们手里的 GR IIIx 更完美一些，因为 — <span class="gold">爱物为玩。</span></p>
<div style="position:absolute;right:20mm;bottom:30mm"><img src="assets/stamp.png" style="width:22mm;opacity:.85"></div>
""")

    d.page(f"""
<p class="eyebrow">02 · 认识 AWWW</p><h1>六个标签，伸手就到。</h1>
<p class="lead">取景画面按 OK 打开 AWWW 菜单，默认停在「胶片」。左右拨 ADJ 切换标签，DISP 返回拍摄。</p>
<div class="grid3">
  {img('C01A', '<b>相机</b>　一卷 36 张的胶片机模式：开关、当前胶卷、怎么拍、拍摄规则。')}
  {img('R10A', '<b>收藏 · 胶片</b>　52 卷胶片色彩，←→ 换卷，↑ 收藏，OK 装上。')}
  {img('S01A', '<b>质感</b>　颗粒、HDF 柔光、时间戳、画幅、暗角，对所有胶片生效。')}
  {img('G02A', '<b>关机</b>　把关机那一下的画面换成你自己的照片。')}
  {img('A01A', '<b>关于</b>　本机信息、免责协议、开发目的。')}
  {img('C02B', '<b>当前胶卷</b>　装着哪一卷、拍到第几张。')}
</div>
<div class="note" style="margin-top:7mm"><p style="margin:0">菜单底部一行写着当前页能用的按键：<b>↑↓</b> 选条目　<b>←→</b> 换档 / 换卷　<b>OK</b> 确定　<b>ADJ</b> 切页　<b>DISP</b> 返回。看底栏就知道怎么操作。</p></div>
""")

    d.page("""
<p class="eyebrow">03 · 安装前必读</p><h1>先看完这一页，<br>再动手。</h1>
<p class="lead">刷固件有风险。下面每一条都很重要，任何一条不满足，请先不要刷。</p>
<div class="note warn"><ul style="margin:0">
<li><b>只支持理光 GR IIIx，且机身必须是原厂固件 1.60。</b>GR III、GR IIIx HDF、初代 GR 等其他型号都不能用。</li>
<li><b>别把相机升级到 1.70 / 1.71。</b>这两个版本装上后不能回退，以后就刷不了 AWWW。官网现在只提供 1.71，请保管好原厂 1.60 包（本文件夹里已附一份）。</li>
<li><b>电池充满。</b>刷机中途断电是最危险的情况。</li>
<li><b>刷机过程中不要关机、不要拔卡、不要按任何键。</b></li>
<li><b>先备份。</b>卡里的照片先拷到电脑。</li>
</ul>
<p class="redbig">装过其他第三方固件的机器，先刷回原厂 1.60，再刷 AWWW。</p>
<p class="redbig2">刷回原厂之前，最好先在相机菜单里执行一次「重设」，再刷原厂。</p>
</div>
<h2>只认官方指纹</h2>
<p>每个正式版都会公布 SHA-256 校验码（见第 12 节）。从任何地方拿到的包，刷之前先核对，对不上就说明被改过或下载损坏，千万别刷。</p>
<p class="small">Mac：终端里输入 <span class="mono">shasum -a 256 </span>，把文件拖进去回车。<br>Windows：在文件所在文件夹打开 PowerShell，输入 <span class="mono">certutil -hashfile fwdc243b.bin SHA256</span>。</p>
<h2>你需要准备</h2>
<ul><li>理光 GR IIIx 一台（原厂 1.60）、充满电的电池</li><li>SD 卡一张（FAT32 或 exFAT 均可）和读卡器</li><li>电脑一台（Mac 或 Windows）</li></ul>
""")

    d.page("""
<p class="eyebrow">04 · 安装步骤</p><h1>五步完成。</h1>
<ol class="steps">
<li><b>核对指纹</b>打开「1 拷到SD卡根目录」，核对 fwdc243b.bin 的 SHA-256 与第 12 节一致。</li>
<li><b>拷到卡上</b>把「1 拷到SD卡根目录」里的全部内容，拷到 SD 卡最外层（根目录）：</li>
</ol>
<div class="tree" style="margin:-1mm 0 6mm 11mm">SD 卡
├── fwdc243b.bin        AWWW 固件包
├── AWWW/               菜单页面、胶片卷盒（共 182 个文件）
├── AWWW_SHUTDOWN/      关机画面图（可放你自己的照片）
└── DCIM/               你的照片，不用动</div>
<ol class="steps" start="3" style="counter-reset:s 2">
<li><b>按住 MENU 开机</b>插卡，<b>按住 MENU 键再按电源键</b>，出现固件更新界面后按提示确认。升级过程中别关机、别拔卡、别按键。</li>
<li><b>正常开机</b>升级完成后相机重启，进入取景就是 AWWW 固件了。卡根目录的 fwdc243b.bin 可以删掉，防止以后误刷。</li>
<li><b>第一次打开菜单</b>取景时按 OK。第一次会把卡上的页面拷进相机，约 10 秒，期间别关机、别拔卡。之后换卡、格式化 SD 卡都不影响菜单。</li>
</ol>
<div class="note"><p style="margin:0"><b>AWWW 文件夹请一直留在卡上。</b>相机里的页面丢了（比如格式化了机身内存），打开菜单时会自动从卡上补回来。卡上找不到页面时，胶片色照常可用，只是菜单打不开。</p></div>
""")

    d.page(f"""
<p class="eyebrow">05 · 胶片与收藏</p><h1>拍之前，先选一卷。</h1>
<p class="lead">52 卷胶片色彩，理光、富士、柯达，再到 CineStill、伊尔福、乐凯、上海牌，按品牌排列。选好的胶片关机后也记得。</p>
{img('R05A', None, 'width:128mm;margin:0 auto 6mm')}
<div class="grid2">
<div><h3>换卷</h3><p>在「胶片」页 ←→ 翻看每一卷：左边是卷盒，右边是厂牌、类型、色彩特点和适合拍什么。</p>
<h3>装上</h3><p>按 OK，选「装」，这卷的颜色就用在之后拍的每一张上，取景画面左下角会显示它的小图标。</p></div>
<div><h3>收藏</h3><p>喜欢的胶片按 ↑ 加星，它会出现在「收藏」页，再按 ↑ 取消。常用的几卷放在这里，切换更快。</p>
<h3>录像也有胶片色</h3><p>切到录像时同样套用当前胶片。回放时，照片上也会显示拍它用的胶片。</p></div>
</div>""")

    d.page(f"""
<p class="eyebrow">06 · 质感</p><h1>颗粒、光晕和日期，<br>一起叠上去。</h1>
<p class="lead">质感页的五项作用于任何胶片。↑↓ 选项目，←→ 换档，右边的样片会跟着变。</p>
<div class="grid2" style="margin-bottom:6mm">{img('S01A')}{img('S03A')}</div>
<table><tr><th style="width:22mm">项目</th><th style="width:50mm">档位</th><th>效果</th></tr>
<tr><td><b>胶片颗粒</b></td><td>关 · 弱 · 中 · 强</td><td>在暗部和中间调里加入胶片颗粒。</td></tr>
<tr><td><b>HDF 柔光</b></td><td>关 · 弱 · 中 · 强</td><td>高光向外柔和地晕开，像加了柔焦滤镜。</td></tr>
<tr><td><b>时间戳</b></td><td>关 · 日期 · 日期时间</td><td>像老胶片机一样，把日期印在照片右下角，带一点橙色光晕。</td></tr>
<tr><td><b>画幅</b></td><td>3:2 · 4:3 · 1:1 · 2.35:1 · 16:9 · 4:5 · 6:7 · 65:24</td><td>按画幅裁切成片，取景时会显示遮幅。仅在原相机 3:2 比例下生效。</td></tr>
<tr><td><b>暗角</b></td><td>关 · 弱 · 中 · 强</td><td>四角压暗，按裁切后的画面计算。</td></tr></table>
<p class="small" style="margin-top:4mm">质感效果只作用于 JPEG。RAW 或 RAW+JPEG 模式下质感页会提示「仅在 JPEG 模式下可用」；录像时只有画幅可调。</p>
""")

    d.page(f"""
<p class="eyebrow">07 · 相机</p><h1>一卷 36 张。</h1>
<p class="lead">在「相机」页把开关切到「开」，再去胶片页装一卷，GR 就变成一台胶片机：拍一张，右拨 ADJ 过一张，拍满 36 张才能回看。</p>
{img('edge', '取景画面上方是片边读数：拍摄模式、白平衡、快门、光圈、ISO、状态灯和电池；下方是胶卷、曝光补偿刻度和张数。', 'width:150mm;margin:0 auto 6mm')}
<div class="grid2">
<div><h3>怎么拍</h3><ol class="steps" style="margin-top:3mm">
<li><b>打开开关</b>相机页第一项，←→ 切到「开」。</li>
<li><b>上卷</b>在胶片页或收藏页选一卷，按 OK 选「装」，从第 1 张开始。</li>
<li><b>拍一张，过一张</b>按下快门后，右拨 ADJ 过片。</li>
<li><b>拍满 36 张</b>这一卷完成，可以回放看片，再上下一卷。</li></ol></div>
<div>{img('C03A')}</div></div>""")

    d.page(f"""
<p class="eyebrow">07 · 相机</p><h1>规则，让每一张都算数。</h1>
<div class="grid2" style="margin-bottom:5mm">{img('C04A')}{img('C01B')}</div>
<h3>拍满之前</h3><ul>
<li>不能回放，也进不了原厂菜单；AWWW 菜单照常可用。</li>
<li>不能换卷；中途关掉开关，这一卷就作废（会先问你）。</li>
<li>待过片时只能右拨 ADJ 过片，或按 OK 打开菜单。</li></ul>
<h3>另外</h3><ul>
<li>一次一张：连拍、自拍定时会关掉；不能录像。U1–U3 档不能拍，请用 P / Av / Tv / M。</li>
<li>关机进度会保留，开机后提示「继续拍摄 · N / 36」。</li>
<li><b>作废</b>：确认作废后，这一卷拍的照片会从卡上删掉，删除时请别关机、别拔卡。如果换了一张卡，为了不删错，照片都会留着。</li>
<li>不开启 AWWW 相机时，胶片与质感也可以配合原相机正常使用。</li></ul>
""")

    d.page(f"""
<p class="eyebrow">08 · 关机画面</p><h1>关机那一下，<br>留给你自己的照片。</h1>
<div class="grid2" style="margin:2mm 0 6mm">{img('G02A')}{img('G03A')}</div>
<ol class="steps">
<li><b>放进文件夹</b>在 SD 卡根目录的 <b>AWWW_SHUTDOWN</b> 文件夹里放 JPG。文件名最多 8 个字母或数字，如 AWWW0001.jpg。</li>
<li><b>打开 AWWW 菜单</b>会自动扫描：新图导入机内，卡上删掉的机内也删。</li>
<li><b>选一张，按 OK</b>在「关机 → 选择画面」里 ←→ 挑，OK 设为关机画面。</li></ol>
<ul class="small" style="margin-top:2mm">
<li>建议 3:2 横图、720 × 480、单张 400 KB 以内；机内最多存 20 张，按文件名排序。</li>
<li>图存在机内：格式化卡、拔卡，关机画面照常。卡上没有这个文件夹时，机内的图不动。</li>
<li>配置的图被删掉或读不出来，关机照原厂显示。只换关机那一下的画面，不影响拍照和其他功能。</li></ul>
""")

    items = [(k + 1, n, FT.TEXT[n]) for k, n in enumerate(ORDER10)]     # 和相机里一样按品牌排，序号 = 胶片页页码
    cuts = [0, 12, 26, 40, 52]
    for k, k1 in zip(cuts, cuts[1:]):
        chunk = items[k:k1]
        cards = ''.join(f'''<div class="film"><img src="assets/can{n:02d}.png"><div>
<div class="no">{pos:02d} · {esc(b)}</div><div class="nm">{esc(t)}</div><div class="ty">{esc(ty)}</div>
<p class="ds">{esc(ds)}</p><p class="fit">适合　{esc(fit)}</p></div></div>''' for pos, n, (b, t, ty, ds, fit) in chunk)
        head = ('<p class="eyebrow">09 · 胶片介绍</p><h1 style="font-size:24pt;margin-bottom:4mm">52 卷胶片。</h1>'
                if k == 0 else f'<p class="eyebrow">09 · 胶片介绍　{chunk[0][0]:02d}–{chunk[-1][0]:02d}</p>')
        d.page(head + f'<div class="films">{cards}</div>' +
               ('<p class="small" style="margin-top:4mm">胶片名称是各厂商的商标。本固件只是模拟这些胶片的色彩风格，与各厂商无关。</p>' if k1 == len(items) else ''))

    d.page("""
<p class="eyebrow">10 · 刷回原厂与常见问题</p><h1>随时可以回去。</h1>
<h2 style="margin-top:2mm">刷回原厂 1.60</h2>
<ol class="steps"><li><b>拷原厂包</b>把「2 原厂固件 1.60（刷回用）」里的 fwdc243b.bin 拷到 SD 卡根目录（覆盖 AWWW 的那个），先核对指纹。</li>
<li><b>按住 MENU 开机</b>和安装一样，出现更新界面后确认。完成后就是原厂 1.60。</li></ol>
<p class="small">机身内存里的 AWWW 页面不会被删，留着不影响原厂使用；想清掉的话，格式化一次机身内存即可。</p>
<h2>常见问题</h2>
<h3>不装卷、不打开 AWWW，会影响原相机吗？</h3><p>不会。不装卷时，就是原厂的使用方式。</p>
<h3>格式化 SD 卡会怎样？</h3><p>菜单页面存在相机里，格式化 SD 卡不影响。照片照常会被清掉。</p>
<h3>格式化机身内存会怎样？</h3><p>相机里的页面和导入的关机图会被清掉。下次打开菜单会从卡上的 AWWW 文件夹自动补回页面，关机图会从 AWWW_SHUTDOWN 重新导入，需要重新选一次。正在拍的那一卷进度会丢失，建议不要在一卷拍到一半时格式化。选的胶片、收藏和质感设置不受影响。</p>
<h3>关机图放进去了却看不到？</h3><p>检查文件名：最多 8 个字母或数字加 .jpg，例如 AWWW0001.jpg。中文或过长的文件名读不到。</p>
<h3>打开菜单显示「没有找到 AWWW 页面」？</h3><p>把 AWWW 文件夹拷回 SD 卡根目录，再按 OK 打开。</p>
""")

    d.page("""
<p class="eyebrow">11 · 免责协议</p><h1>非官方第三方固件</h1>
<p class="lead">使用本固件即表示你已阅读并同意以下内容。</p>
<ul>
<li>本固件由爱物为玩个人开发，免费提供，与理光（RICOH）公司无关，未经理光授权或认可。</li>
<li>本固件不影响原相机的所有功能，不装卷时，就是原厂的使用方式。</li>
<li>刷入本固件可能使相机无法启动、功能异常或数据丢失，也可能影响官方保修。刷机前请备份，并自行承担全部风险。</li>
<li>本固件免费开源，<b class="gold">禁止商用和倒卖</b>，禁止去掉署名或改名后再发布。</li>
<li>理光、RICOH、GR 是理光公司的商标；文中胶片名称是各厂商的商标。本固件只模拟胶片的色彩风格，与各厂商无关。</li>
<li>只认官方发布渠道和官方公布的 SHA-256 校验码。来路不明或被修改过的包，造成的任何问题与本固件无关。</li>
</ul>
<div class="rule"></div>
<h2 style="margin-top:0">写给爱折腾的你</h2>
<p class="muted">如果你正在拆这个固件，那就太棒了，看来你也是一个爱折腾的玩家。无论你是从哪里得到的这份固件，都可以来 B 站找「爱物为玩」私信我，一起讨论技术和优化的方向。我只是怕你把相机不小心折腾成砖。爱折腾的，我们应该可以成为朋友。</p>
""")

    d.page(f"""
<p class="eyebrow">12 · 版本与校验</p><h1>版本信息</h1>
<div class="kv" style="margin:4mm 0 8mm">
<div>固件</div><div>AWWW 相机 V1.0（构建 V27）</div>
<div>适用机型</div><div>理光 GR IIIx</div><div>基础固件</div><div>理光原厂 1.60</div>
<div>发布日期</div><div>2026 年 12 月 1 日</div><div>开发者</div><div>爱物为玩</div></div>
<h2>SHA-256 校验码</h2>
<table><tr><th>文件</th><th>SHA-256</th></tr>
<tr><td style="width:46mm">AWWW 固件包<br><span class="small">1 拷到SD卡根目录 / fwdc243b.bin<br>{(REL / "fwdc243b.bin").stat().st_size:,} 字节</span></td><td class="mono">{SHA}</td></tr>
<tr><td>原厂固件 1.60<br><span class="small">2 原厂固件 1.60（刷回用）/ fwdc243b.bin<br>30,391,788 字节</span></td><td class="mono">{STOCK_SHA}</td></tr></table>
<p class="small" style="margin-top:4mm">卡上每个文件的校验码见文件夹里的「校验码 SHA-256.txt」。</p>
<div style="position:absolute;left:20mm;right:20mm;bottom:34mm;text-align:center">
<img src="assets/stamp.png" style="width:24mm;opacity:.9"><p class="small" style="margin-top:4mm">B 站搜索「爱物为玩」　·　免费开源，禁止商用和倒卖</p></div>
""")
    return d


# ---------------------------------------------------------------- 开发日记
DAYS = [
    ('10.11', 'GR1 · 开始', '初代 GR：先改菜单', ['V1–V8'],
     '故事从 2013 年的初代理光 GR 开始。10 月 11 日下载原厂 5.01 固件拆开研究，定下「只改外观，原厂功能一项不动」；14 日做出第一个包 V1，到 16 日做到 V8：九宫格菜单，水波纹、灰色渐变背景、大图标。',
     '每个包都附一份原厂 5.01，随时可以刷回去。'),
    ('10.22', 'GR1', '胶片色和画幅', ['V9–V12'],
     'V9 起加入 LUT 负片色彩和宽幅画幅（RAW 照样保留 3:2）。V12 在真机上跑通，成为之后所有 GR1 版本的底版。',
     ''),
    ('11.20', 'GR1 · 两天', '胶片工作台', ['V13–V22'],
     '隔了一个月重新开工：按 OK 从卡上读文件、打开胶片选择页；V17 做成独立的胶片工作台，左边胶卷图形、右边已装的胶片；V20 胶片库更清晰、EFFECT 键直达；V22 两页界面。',
     ''),
    ('11.22', 'GR1 · 两天', 'AWWW 这个名字', ['V23–V43'],
     '改名 AWWW，两天二十一版：卡上胶片库、格式化后的恢复办法、机内负片和三档画幅、30 卷胶片桶和取景图标。V43 是在 GR1 上正常工作的最后一版。',
     ''),
    ('11.24', 'GR1', '变砖', ['V44–V47'],
     'V47 刷完显示「更新完成」，随后黑屏，连升级界面也打不开，相机送修。复盘：V47 改到的那段程序里正好有原厂的升级确认画面，SD 卡这条路跟着一起断了；更根本的是，没在实体相机上验证过的东西被当成了能刷的包。',
     '于是给 GR IIIx 定下铁律：没有完整验证的包一律叫「未放行_勿刷」；改动不碰开机和升级流程；每个包都要在电脑里把整台相机从开机跑一遍，和原厂逐项对比，通过了才交给机主决定放不放行。'),
    ('11.26', 'GR1', 'V48、V49', ['V48', 'V49'],
     '回到真机跑通过的 V12 重新做：V48、V49 加上 46 卷导入列表和质感（颗粒、柔光、画幅、时间戳），等 GR1 修好再上机。',
     ''),
    ('11.24', 'GR IIIx · 第 1 天', '先读懂这台相机', ['可行性', '离线研究'],
     '只读不写：核对原厂 1.60 固件包；发现 GR IIIx 1.60 的系统和 GR III 2.10 是同一份代码；读出菜单图片的格式；找到出片调色的位置；搭起第一版仿真，在电脑里单独调用相机的函数。',
     '同一天定下目标：在 IIIx 上重做 AWWW 的菜单——胶片、质感、关于；GR1 的 55 页界面按 720×480 重新出图。'),
    ('11.25', 'IIIx · 第 2 天', '在电脑里把相机开起来', ['冷启动仿真', '备份研究'],
     '最硬的一天。多核、中断、I2C、eMMC 存储、副 CPU 握手、SD 卡槽，一个个外设建模型，直到电脑里能把相机从开机跑到系统启动、走到升级程序。原厂和改装版 6000 万步逐块对比。',
     '同时研究备份与恢复：真正怕丢的是每台相机自己的校准数据。胶片补到 35 卷，黑白三卷换成开源 HaldCLUT，定下收藏方案。'),
    ('11.26', 'IIIx · 第 3 天', '第一次上机', ['V1', 'V2', 'V3', 'V4D', 'V5D'],
     'V1 测试卡放行，第一次真正刷进相机。V2 只做一卷 Portra 400，真机出片颜色对上；V3 把入口键改成 OK；V4D、V5D 两个诊断版，专门追查 DISP 键漏给原厂、开机按 OK 闪一下的问题。',
     '质感四项（颗粒、柔光、时间戳、画幅）在原厂固件里找到挂接点。'),
    ('11.27', 'IIIx · 第 4 天', '完整菜单上线', ['V7', 'V8'],
     'V7 一次做完完整胶片菜单：卡上读整页图、←→ 换卷、ADJ 切页、收藏、取景小图标、质感页、关于页。V8 根据真机反馈打磨，质感四项全部做完。',
     ''),
    ('11.28', 'IIIx · 第 5 天', '界面是核心', ['V9', 'V10'],
     'V9 打磨界面，800T 和 400D 做出灯周围的红色光晕。V10 让页面自动拷进相机——换卡、格式化卡都不怕；胶片按品牌排序，颗粒改得更像胶片。',
     '晚上开始讨论「一卷 36 张」：片边方案、过片动画，一轮轮出示意图。'),
    ('11.29', 'IIIx · 第 6 天', '把 GR 变成胶片机', ['V11', 'V11b', 'V11c', 'V12'],
     'V11 上线一卷 36 张和片边读数，时间戳按参考图复刻；V11b、V11c 按真机反馈连修。V12 是大版本：录像也有胶片色和画幅、自己的关机画面、回放显示胶片图标、片边曝光读数，菜单改成六个标签。',
     ''),
    ('11.30', 'IIIx · 第 7 天', '一天五版', ['V13', 'V14', 'V15', 'V16', 'V17', 'V18'],
     'V12 放行拷卡后，机主边拍边提，V13 到 V17 一天连出五版：按键拦截换挂点、回放图标修正……每一版照样完整验证才放行。',
     'V18：作废整卷真的删除照片、Fn 指引、片边加电池 / 白平衡 / 裁切 / 微距、曝光补偿刻度尺，并查清 exFAT 卡上关机图读不到的原因。'),
    ('12.01', 'IIIx · 第 8 天', '定稿 V19，再出 V20、V21、V22', ['V18 放行', 'V19 放行', 'V20 放行', 'V21 放行', 'V22 放行'],
     'V19 只做外观：新时间戳、去掉测试用的诊断数字、页面按 V18 只改几处字、第一个标签改叫「相机」、各页加上爱物为玩徽章，还在固件里留了一段话给拆包的人。全套验证通过后放行拷卡。',
     '下午真机连拍 12 张提示过热，关掉时间戳就拍满 36 张：新时间戳每张多算约 4 亿条指令。V20 只省计算量，照片逐字节、屏幕逐像素和 V19 一样，常用设置每张从 6 亿条降到 2.7 亿条。从此每版放行前都要量计算量。傍晚机主录视频：上着卷开机还会闪出原厂 Fn 说明框——原来 V18 拦错了视图，V21 改拦它的显示开关。晚上机主补报：800T 灯过曝也看不到红晕。查出 800T 的胶片曲线把纯白压到亮度 232，红晕门槛从 233 起，从 V9 起就没触发过；换 400D 实拍有红晕，印证了原因。V22 只给 800T 换一张跟着白点走的门槛表，其他胶片出图和 V21 逐字节相同。'),
    ('12.04', 'IIIx · 第 11 天', '画幅真裁切，录像回放也对上', ['V23', 'V24 放行', 'V25', 'V26', 'V27 放行'],
     '机主发现照片开了画幅只是涂黑边、成片还是 6000×4000，录像在相机里回放也不按画幅。V23 改成真裁切，真机却还是黑边：原厂编码是异步的，裁切框改回得太早；V24 去掉改回，65:24 真机出 6000×2208、四边无黑边。',
     '录像这边先做了 8 个诊断样片让机主逐个在相机里放，查出相机回放只按视频轨记的宽高配画面：宽不是 1920 就横条花屏，2.35 只剩上面 816 行。V25 让相机把我们的裁后尺寸当整幅读，录像不再花；V26、V27 找对了回放真正走的读取入口，回放盖上居中黑边，和电脑上的成片一致。'),
]


def diary():
    d = Doc('AWWW 开发日记', 'AWWW 相机 · 开发日记')
    d.page(f"""
<div style="position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center">
  <img src="assets/stamp.png" style="width:40mm;margin-bottom:20mm;opacity:.92">
  <div style="font-size:8.5pt;font-weight:600;color:#a8823f;letter-spacing:3pt;margin-bottom:5mm">DEVELOPMENT JOURNAL</div>
  <div style="font-size:40pt;font-weight:600;letter-spacing:-1pt">开发日记</div>
  <div style="font-size:13pt;color:#6e6e73;margin-top:4mm;font-weight:300">五十五天，两台 GR，七十七个版本</div>
</div>
<div style="position:absolute;left:20mm;right:20mm;bottom:20mm;display:flex;justify-content:space-between;font-size:8.5pt;color:#86868b">
  <div>AWWW 相机 for RICOH GR IIIx</div><div>2026.10.11 — 2026.12.04</div></div>""", 'cover', footer=False)
    stats = [('55', '天，10.11 到 12.04'), ('49', '个初代 GR 版本，V1 到 V49'), ('28', '个 GR IIIx 放行版本'), ('52', '卷胶片色彩'),
             ('6000 万', '步 IIIx 整机仿真对比'), ('0', '处 IIIx 改动碰开机和升级')]
    d.page('<p class="eyebrow">AT A GLANCE</p><h1>这五十五天。</h1><p class="lead">一个人提想法、拍板和上机，AI 写代码、做仿真和验证。前一段在初代 GR 上一路做到变砖，后一段在 GR IIIx 上，每一版都先在电脑里把整台相机跑一遍，再由机主决定放不放行。</p>'
           '<div class="grid3" style="gap:10mm 6mm;margin-top:10mm">' +
           ''.join(f'<div><div class="stat">{a}</div><div class="statl">{esc(b)}</div></div>' for a, b in stats) + '</div>'
           '<div class="rule" style="margin-top:14mm"></div><h2 style="margin-top:0">工作方式</h2><ul>'
           '<li>机主：提需求、看对照图拍板、真机测试、说「放行」。</li>'
           '<li>AI：读原厂固件、写补丁、做页面、搭仿真、跑验证、写记录。</li>'
           '<li>规则：没验证完的包永远叫「未放行_勿刷」；写 SD 卡要机主说「放行，拷卡」；排版先出图确认。</li></ul>')
    for i in range(0, len(DAYS), 3):
        body = '<p class="eyebrow">TIMELINE</p><h1 style="font-size:24pt">日程</h1>' if i == 0 else '<p class="eyebrow">TIMELINE</p>'
        for date, wk, title, tags, a, b in DAYS[i:i + 3]:
            body += (f'<div class="day"><div><div class="d">{date}</div><div class="w">{wk}</div></div><div>'
                     f'<h3>{esc(title)}</h3><div>{"".join(f"<span class=tag>{esc(t)}</span>" for t in tags)}</div>'
                     f'<p>{esc(a)}</p>' + (f'<p class="muted">{esc(b)}</p>' if b else '') + '</div></div>')
        d.page(body)
    d.page("""<p class="eyebrow">FOR THE VIDEO</p><h1>可以讲的故事</h1>
<ul>
<li><b>从初代 GR 开始</b>：10 月中旬在 2013 年的 GR 上改菜单，一个月后改名 AWWW，四十七个版本之后变砖。</li>
<li><b>变砖之后的规矩</b>：GR1 黑屏的那一刻，和之后定下的「未放行_勿刷」。</li>
<li><b>在电脑里开机</b>：为了不再变砖，第二天一整天都在电脑里一块块拼出一台虚拟的 GR IIIx。</li>
<li><b>第一张 Portra 400</b>：11 月 26 日 V2，第一次在真机上看到自己的胶片色。</li>
<li><b>一卷 36 张</b>：拍一张过一张，拍满才能回看——把数码相机变慢，是这次最有意思的设计。</li>
<li><b>一天五版</b>：11 月 30 日边拍边改，V13 到 V17，每一版都完整验证。</li>
<li><b>过热的那一下</b>：外观全验证过了，真机却连拍发热——这才学会每版都要量计算量，V20 画面一点不变、算得少一半。</li>
<li><b>留给拆包的人一段话</b>：固件里藏着一封邀请，欢迎一起折腾。</li>
</ul>
<div class="note" style="margin-top:8mm"><p style="margin:0">所有版本的打包记录、验证结果和机主反馈，都按日期留在开发目录的 reports 文件夹里，做视频时可以直接对照。</p></div>
<div style="position:absolute;left:20mm;right:20mm;bottom:34mm;text-align:center"><img src="assets/stamp.png" style="width:22mm;opacity:.9">
<p class="small" style="margin-top:4mm">爱物为玩 · 2026</p></div>""")
    return d


# ---------------------------------------------------------------- 输出
def tool(name):
    BIN.mkdir(parents=True, exist_ok=True)
    exe = BIN / name
    src = LAB / f'tools/{name}.swift'
    if not exe.exists() or exe.stat().st_mtime < src.stat().st_mtime:
        subprocess.run(['swiftc', '-O', str(src), '-o', str(exe)], check=True)
    return exe


def render(doc, name):
    h = M / f'{name}.html'
    h.write_text(doc.html())
    pdf = M / f'{name}.pdf'
    subprocess.run([str(tool('html2pdf')), str(h), str(pdf)], check=True, timeout=300)
    return pdf


def package(pdfs):
    if OUT.exists():
        shutil.rmtree(OUT)
    sd, st = OUT / '1 拷到SD卡根目录', OUT / '2 原厂固件 1.60（刷回用）'
    sd.mkdir(parents=True)
    st.mkdir()
    shutil.copy2(REL / 'fwdc243b.bin', sd / 'fwdc243b.bin')
    shutil.copytree(CARD / 'AWWW', sd / 'AWWW')
    shutil.copytree(CARD / 'AWWW_SHUTDOWN', sd / 'AWWW_SHUTDOWN')
    shutil.copy2(STOCK, st / 'fwdc243b.bin')
    for src, dst in pdfs:
        shutil.copy2(src, OUT / dst)
    lines = ['AWWW 相机 V1.0（构建 V27）· 理光 GR IIIx · SHA-256 校验码', '']
    lines.append(f'{sha(sd / "fwdc243b.bin")}  1 拷到SD卡根目录/fwdc243b.bin')
    lines.append(f'{sha(st / "fwdc243b.bin")}  2 原厂固件 1.60（刷回用）/fwdc243b.bin')
    lines.append('')
    for p in sorted(sd.rglob('*')):
        if p.is_file() and p.name != 'fwdc243b.bin':
            lines.append(f'{sha(p)}  1 拷到SD卡根目录/{p.relative_to(sd).as_posix()}')
    (OUT / '校验码 SHA-256.txt').write_text('\n'.join(lines) + '\n')
    (OUT / '先读我.txt').write_text(
        'AWWW 相机 V1.0（构建 V27）for RICOH GR IIIx — 爱物为玩\n\n'
        '1. 先看《AWWW 相机 使用说明书.pdf》第 03 节「安装前必读」。\n'
        '2. 只支持理光 GR IIIx、原厂固件 1.60。\n'
        '3. 「1 拷到SD卡根目录」里的全部内容拷到 SD 卡最外层，按住 MENU 开机刷入。\n'
        '4. 「2 原厂固件 1.60（刷回用）」是刷回原厂用的，平时不要和 AWWW 包一起放到卡上。\n'
        f'5. AWWW 固件包 SHA-256：{SHA}\n\n'
        '免费开源，禁止商用和倒卖。B 站搜索「爱物为玩」。\n')
    # 核对：卡上部分和放行清单逐个一致
    man = json.loads((REL / 'card_manifest.json').read_text())
    bad = [k for k, h in man.items() if sha(sd / k.replace('\\', '/')) != h]
    assert not bad, bad
    assert sha(st / 'fwdc243b.bin').startswith('708e79f3')
    return len(man)


def main():
    global STOCK_SHA
    STOCK_SHA = sha(STOCK)
    assert sha(REL / 'fwdc243b.bin') == SHA
    assets()
    p1 = render(manual(), 'manual')
    p2 = render(diary(), 'diary')
    n = package([(p1, 'AWWW 相机 使用说明书.pdf'), (p2, 'AWWW 开发日记.pdf')])
    print('PDF', p1.relative_to(LAB), p2.relative_to(LAB), '；整合文件夹', OUT.relative_to(LAB), '；清单', n, '项核对一致')


if __name__ == '__main__':
    main()
