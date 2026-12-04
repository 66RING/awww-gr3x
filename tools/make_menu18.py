"""V18：菜单动态素材 = V12 那套（tools/make_menu12.py 原样，块号、位置都不变；src/menu12_art.bin 不动，V12–V17 要能原样重打）
+ 作废三页（C01C 确认 / C01D 删除中 / C01E 删完）里的张数数字：红字一套（确认页）、金字一套（另两页），都预先合成在提示框底色 BOX_BG 上。
三页上「…这 N 张…」那一行都在 V_BASE 基线，左右两段字由 tools/pages18.py 照 VSLOT 排（数字槽中心 x），固件 menu_void 把 N 居中画在槽里。
输出 src/menu18_art.bin、src/menu18_gl.h。用法：.venv/bin/python -I tools/make_menu18.py
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design_v8 as D
import make_menu12 as M
from build_awww import LAB

OUT_BIN = LAB / 'src/menu18_art.bin'
OUT_GL = LAB / 'src/menu18_gl.h'
BOX_BG = (30, 22, 18)                   # 提示框底色（同 V12 关开关确认页的框）
RED_TXT = (236, 120, 96)
V_BASE = 214                            # 「…这 N 张…」那一行的基线
V_SIZE = 24
SLOT_W = 46                             # 数字槽宽（两位数 + 两边空）
PCX = (D.PX0 + D.PX1) / 2
# 每页那一行：左段、右段、颜色（N 画在中间的槽里）
LINES = {'C01C': ('那拍的这', '张就作废啦！！！', RED_TXT),
         'C01D': ('正在删除这一卷的', '张照片', D.GOLD),
         'C01E': ('已删除这一卷的', '张照片', D.GOLD)}


def v_font():
    return D.font(V_SIZE, 'Semibold')


def slot(page):
    """→ (左段左端 x, 槽中心 x, 右段左端 x)：整行（左段 + 槽 + 右段）在面板里居中"""
    f = v_font()
    left, right, _ = LINES[page]
    lw, rw = f.getlength(left), f.getlength(right)
    x0 = PCX - (lw + SLOT_W + rw) / 2
    return x0, int(round(x0 + lw + SLOT_W / 2)), x0 + lw + SLOT_W


def extra_pieces():
    f = v_font()
    out = []
    for pre, fill in (('VR', RED_TXT), ('VG', D.GOLD)):
        for v in range(10):
            a, y0 = M.text_block(str(v), f, fill, BOX_BG, V_BASE)
            out.append((f'{pre}{v}', 0, y0, a))
    return out


def build(write=True):
    orig = (M.pieces, M.OUT_BIN, M.OUT_GL)
    M.pieces = lambda: orig[0]() + extra_pieces()
    M.OUT_BIN, M.OUT_GL = OUT_BIN, OUT_GL
    try:
        blob, ids, P = M.build(write)
    finally:
        M.pieces, M.OUT_BIN, M.OUT_GL = orig
    if write:
        gl = OUT_GL.read_text().replace('/* tools/make_menu12.py 生成，别手改 */', '/* tools/make_menu18.py 生成（make_menu12 那套 + 作废三页张数），别手改 */')
        gl += f'#define MN_VR0 {ids["VR0"]}\n#define MN_VG0 {ids["VG0"]}\n'
        gl += ''.join(f'#define M_V{k}_X {slot(p)[1]}\n' for k, p in enumerate(('C01C', 'C01D', 'C01E')))
        OUT_GL.write_text(gl)
    return blob, ids, P


if __name__ == '__main__':
    blob, ids, P = build()
    print(len(P), '块', len(blob), '字节 →', OUT_BIN.relative_to(LAB), {p: slot(p)[1] for p in LINES})
