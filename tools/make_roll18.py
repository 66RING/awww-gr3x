"""V18：tools/make_roll13.py 复制来（V12–V17 那份不动，要能原样重打），加片边左上的状态小图（电池、白平衡、裁切 50 / 71mm、微距），
输出换成 src/roll18_art.bin、src/roll18_rc.h、src/roll18_gl.h。以下是 V12 的说明：
V12 一卷 36 张 · 片边素材（固件里按状态拼）。画法逐项照定稿出图脚本 tools/roll_mock11d.py（不改那份），
每一块单独画在透明层上（3 倍尺寸），预乘透明度缩到屏幕原像素，裁到不透明范围，存成"自带调色板（ARGB）+ 游程"的小图。
固件（src/roll13.c）按状态把这些小图依次叠（straight alpha 的 over）到取景 OSD 上：
  片基 → 卷盒（这一卷自己的桶）→ 片边印字（胶片名 + DX 条码、前一帧 / 当前帧 / 后一帧、/ 36 EXP；拍满换成 36 / 36 和「已拍满 · 请换卷」）
  → 顶部压暗 → 右上状态胶囊（待拍摄 / 待过片 + 右拨过片 / 已拍满）；开机续拍时片边中间短暂换成「继续拍摄 · N / 36」。
桶：这一卷的正立桶图（canister_art_v9.sprite，同定稿图），缩到 92 像素高（定稿图的大小和位置）。
输出：src/roll13_art.bin、work/v13/一卷36张/（逐卷片边预览、对照图）
格式（小端）：'RL12' u32 个数 N；N 个 u32 偏移（相对文件头）；每块：u16 x, y, w, h, 调色板色数 c, 0；c 个 u32 ARGB；
          然后按行游程：每对字节 (长度 1..255, 色号)，一行的长度加起来正好 w。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
import roll_mock11c as M
import roll_mock11d as D
from roll_mock11c import P, S, W, H, CREAM, GOLD, AMBER, RED, GREEN, pf, din, layer, lamp
from build_awww import LAB
import canister_art_v9 as CA9

OUT_BIN = LAB / 'src/roll18_art.bin'
OUT_DIR = LAB / 'work/v18/一卷36张'
FILMS = 52
TOP, BOT = D.TOP, D.BOT
GX = D.L_TXT + (D.R_TXT - D.L_TXT) * D.PHI          # 当前帧 x（黄金分割点）
STEP = 92
CAN_XY, CAN_H = (18, 384), 92

EDGE = {
    1: 'RICOH  POSITIVE', 2: 'RICOH  NEGATIVE', 3: 'KODAK  ULTRAMAX 400', 4: 'FUJICOLOR  SUPERIA 400', 5: 'KODAK  PORTRA 400',
    6: 'KODAK  EKTAR 100', 7: 'KODAK  VISION3 250D', 8: 'KODAK  GOLD 200', 9: 'FUJICOLOR  PRO 400H', 10: 'CINESTILL  800T',
    11: 'KODAK  COLORPLUS 200', 12: 'FUJICHROME  PROVIA 100F', 13: 'FUJICHROME  VELVIA 50', 14: 'FUJI  ETERNA 250D',
    15: 'KODAK  PORTRA 160', 16: 'KODAK  EKTACHROME E100', 17: 'LOMOGRAPHY  800', 18: 'KODAK  TRI-X 400', 19: 'KODACHROME  64',
    20: 'FUJICHROME  ASTIA 100', 21: 'KODAK  PORTRA 800', 22: 'FUJICOLOR  SUPERIA 800', 23: 'FUJICOLOR  VISTA 200',
    24: 'KODAK  2383', 25: 'KODAK  2393', 26: 'KODAK  VISION3 5219', 27: 'FUJI  CLASSIC NEG', 28: 'FUJI  CLASSIC CHROME',
    29: 'RICOH  CINE YELLOW', 30: 'RICOH  CINE GREEN', 31: 'RICOH  HI-CON B&W', 32: 'ILFORD  HP5 PLUS 400',
    33: 'KODAK  T-MAX 400', 34: 'FUJI  ACROS 100 II', 35: 'FUJICOLOR  C200', 36: 'CINESTILL  400D',
    37: "LOMOCHROME  COLOR '92", 38: 'KODAK  PRO IMAGE 100', 39: 'HARMAN  PHOENIX II 200', 40: 'KODAK  VISION3 5203',
    41: 'KODAK  VISION3 5213', 42: 'KODAK  DOUBLE-X 5222', 43: 'KODAK  T-MAX 100', 44: 'ILFORD  DELTA 3200',
    45: 'ILFORD  ORTHO PLUS 80', 46: 'LOMOCHROME  METROPOLIS', 47: 'SANTACOLOR  100', 48: 'LUCKY  C200', 49: 'LUCKY  C400',
    50: 'LUCKY  SHD100', 51: 'SHANGHAI  GP3 100', 52: 'KODAK  TRI-X 400 M',
}

# 小图编号（src/roll13.c 同一份）
ID_BASE, ID_TOPGRAD = 0, 1
ID_CAN = 2                       # + 胶片号 - 1（52 个）
ID_NAME = ID_CAN + FILMS         # + 胶片号 - 1
ID_CUR = ID_NAME + FILMS         # + 帧号 - 1（36 个，x 已按当前帧位置）
ID_SIDE = ID_CUR + 36            # + 帧号 - 1（x 按当前帧位置；固件左右各挪 STEP）
ID_EXP = ID_SIDE + 36
ID_FULL36 = ID_EXP + 1
ID_FULLTXT = ID_FULL36 + 1
ID_PILL = ID_FULLTXT + 1         # + 0 待拍摄 / 1 待过片 / 2 已拍满
ID_TOAST = ID_PILL + 3           # 「继续拍摄 · 」
ID_TDIG = ID_TOAST + 1           # + 数字 0..9
ID_TTAIL = ID_TDIG + 10          # 「 / 36」
ID_TOPSTRIP = ID_TTAIL + 1       # 顶部片边（曝光读数底）
ID_ISOL = ID_TOPSTRIP + 1        # 小号「ISO」
ID_MODE = ID_ISOL + 1            # 拍摄档位标（MODES 顺序）
MODES = ('P', 'Tv', 'Av', 'M')  # 档位码 0..3（固件把原厂主记录 +0x142 StillExposureMode 0 P / 1 Tv / 2 Av / 5 M 映射过来）
ID_AUTO = ID_MODE + len(MODES)   # ISO 自动：橙色细框「AUTO」
ID_HINT = ID_AUTO + 1            # 待过片：顶部片边下方「ADJ 右拨过片」
ID_ISOLA = ID_HINT + 1           # 自动 ISO：两行小字「ISO / AUTO」（原厂自动 ISO 也照常给测光出的数字，只换标签）
ID_GL = ID_ISOLA + 1             # 曝光读数大字（GL_CHARS 顺序）
GL_CHARS = '0123456789/."\':-+FAUTOB'
ID_UHINT = ID_GL + len(GL_CHARS)  # V13：转到 U1–U3（上着卷）→「U 档不能拍 · 请转到 P / Av / Tv / M」（同待过片提示的位置）
ID_MHINT = ID_UHINT + 1          # V13：录像模式（上着卷）→「AWWW 相机开着 · 不能录像」
# V18（机主 2026-11-30：界面加电池、白平衡、裁切 50 / 71mm、微距；同日第二轮定位置）：
#   电池 = 顶部片边上、状态（待拍摄…）右边（BATT_X0）；白平衡 = 顶部片边上、档位标后面（两行小字「WB / 值」，左端 WB_X）；
#   裁切、微距 = 顶部片边下方靠左，开着才画，从 ST_X0 起依次往右排（间隔 ST_GAP）
BATT_N = 5                       # 电池：0..3 格（0 = 空，红）、4 = 外接电
WB_LABELS = ['AWB', '多区AWB', '日光', '阴影', '阴天', '荧光D', '荧光N', '荧光W', '荧光L', '白炽灯', 'CTE', '手动', '色温', 'C1', 'C2', 'C3']
# 原厂主记录 +0x178 白平衡码 → WB_LABELS 序号（tools 22.18：原厂按名设值 0x532DF1BC）；没列的码不画
WB_CODES = {0: 0, 1: 1, 2: 2, 3: 3, 4: 4, 5: 5, 6: 6, 7: 7, 8: 8, 9: 9, 0x11: 10, 0xB: 11, 0xC: 11, 0xD: 11, 0xE: 12, 0xF: 12,
            0x10: 12, 0xFF: 13, 0xFE: 14, 0xFD: 15}
ID_BATT = ID_MHINT + 1
ID_WB = ID_BATT + BATT_N
ID_CROP = ID_WB + len(WB_LABELS)  # + 0：50mm / 1：71mm
ID_MACRO = ID_CROP + 2
# V18 曝光补偿刻度尺（机主 2026-11-30 第六轮：「下面片边的上面，一个刻度尺，-3 到 +3，中间是 0，下面一个橙色小尖头，直接根据原厂的曝光补偿走」）：
#   原厂主记录 +0x20 浮点 EV（CommonXv，设值 0x53242208；拨盘步进 0x53223E78）。固件按 1/3 档取整（-15..+15），超出 ±3 尖头停在端点、外侧再加一个小箭头。
ID_EVS = ID_MACRO + 1            # 刻度尺（-3 / 0 / +3 三个数字 + 整档长刻度 + 1/3 档短刻度）
ID_EVP = ID_EVS + 1              # 橙色小尖头（画在 0 的位置；固件按档数右挪 EV_STEP 像素 / 档）
ID_EVL = ID_EVP + 1              # 超出 -3：左端外侧小箭头
ID_EVR = ID_EVL + 1              # 超出 +3：右端外侧小箭头
COUNT = ID_EVR + 1
ST_X0, ST_CY, ST_GAP = 16, 86, 0     # ST_X0 = MODE_X - 档位框宽 / 2：裁切框和顶上档位框左右对齐（机主 2026-11-30 第四轮）；ST_CY = HINT_CY（和右边「右拨过片」同一中线）
EV_CX = 360                      # 刻度尺中心（0）= 画面正中
EV_STEP = 12                     # 1/3 档 = 12 像素（整档 36，±3 = ±108）
EV_TICK_Y = 400                  # 刻度底线（短 / 长刻度都从这里往上长）
EV_PTR_Y = 402                   # 尖头顶点（尖头 402..409，底部片边 TOP = 410）
EV_LBL_Y = 389                   # -3 / 0 / +3 数字基线
BATT_X0, BATT_W, BATT_H = 677, 24, 12   # 电池框左端：正极头右端 ≈ 704 = HINT_R（和下面提示胶囊右端对齐；左右边距都 16）
WB_X = 65                        # 白平衡两行小字左端（档位框右端 50 + 15）
WB_FONT1, WB_FONT2 = 11, 14

# 曝光读数（V12，计划 22.9；机主 2026-11-29 定）：顶上加一条和底边一样的胶片片边，横跨整个顶部；
# 快门、光圈、ISO 用当前帧号同一字体（DIN 26 暖白），收在左半边三栏（各自居中于 COL_X），ISO 前加小号琥珀「ISO」；
# 状态（待拍摄 / 待过片 + 右拨过片 / 已拍满）去掉胶囊底、直接印在顶部片边右端（机主 2026-11-29 第二轮）。
# 每个字单独一块，画在笔位 GLX 上；固件按 GL_ADV 前进、块往右挪（笔位 - GLX）。
TS_TOP, TS_BOT = 4, 64           # 顶部片边上下沿（和底边一样 60 高）
EXPO_CY = (TS_TOP + 14 + TS_BOT - 14) / 2      # 两排齿孔之间的中线
EXPO_FONT = 26
GLX = 360
EXPO_RGBA = D.CUR + (255,)
MODE_X = 33                      # V18：第一栏里往左挪，后面放白平衡（V12 是 72，栏中心）。五栏等分（机主 2026-11-29 第四轮）：档位 / 快门 / 光圈 / ISO / 状态，栏宽 144
COL_X = (216, 360, 504)          # 快门 / 光圈 / ISO 栏中心
SEP_X = (144, 288, 432, 576)     # 栏间细刻线
STATUS_LAMP = 608                # 状态灯中心（三种状态同一位置，字接在灯右边）
AMBER_CH = ''                    # 快门 / 光圈全部暖白（机主 2026-11-29：橙色单位符号太乱，改回白色）
ISOL_GAP = 5                     # 「ISO」和数字之间
HINT_CY = 86                     # 「ADJ 右拨过片」中线（顶部片边下方）
TOP_Y1 = 106                     # 固件每次重画前整行清 0..TOP_Y1（顶部片边 + 待过片提示胶囊都在里面，build 时查）


def shrink(lay):
    """3 倍图 → 原像素（预乘透明度缩放），返回 RGBA ndarray"""
    small = lay.convert('RGBa').resize((lay.width // S, lay.height // S), Image.LANCZOS).convert('RGBA')
    return np.asarray(small).copy()


def crop(a, min_a=3):
    """裁到透明度 ≥ min_a 的范围，返回 (x, y, 子图)"""
    m = a[..., 3] >= min_a
    if not m.any():
        return 0, 0, a[:1, :1] * 0
    ys, xs = np.where(m)
    y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    sub = a[y0:y1, x0:x1].copy()
    sub[sub[..., 3] < min_a] = 0
    return int(x0), int(y0), sub


def blank():
    return Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0))


def piece_base():
    img = blank()
    D.strip(img)
    return crop(shrink(img))


def piece_topgrad():
    img = blank()
    M.vgrad(img, 0, 70, 120, 0)
    return crop(shrink(img))


def can_cutout(n):
    """这一卷的正立桶图（带片头）：同 V9 胶片页 canister_art_v9.sprite（和定稿图 roll_mock11d 用的同一套渲染），
    裁到不透明范围、缩到 CAN_H 高。（机主 2026-11-29：之前从胶片页抠的斜桶"看着不对"）"""
    a = CA9.sprite(n)
    im = Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), 'RGBA')
    im = im.crop(im.getchannel('A').point(lambda v: 255 if v > 8 else 0).getbbox())
    return im.resize((int(im.width * CAN_H * S / im.height), CAN_H * S), Image.LANCZOS)


def piece_can(n):
    img = blank()
    cl = layer(img)
    cl.alpha_composite(can_cutout(n), P(*CAN_XY))
    M.shadow(img, cl, 5, 3, 0.7)
    return crop(shrink(img))


def printed(fn):
    img = blank()
    D.print_layer(img, fn)
    return crop(shrink(img))


def name_fn(n):
    def f(d):
        f16 = din(16)
        D.put(d, D.L_TXT, EDGE[n], f16, AMBER + (235,))
        x = D.L_TXT + d.textlength(EDGE[n], font=f16) / S + 14
        for k, wbar in enumerate([1, 2, 1, 1, 2, 1, 2, 2, 1, 1, 2, 1]):
            if k % 3 != 2:
                d.rectangle(P(x, D.CY - 6, x + wbar * 0.8, D.CY + 6), fill=AMBER + (150,))
            x += 3.2
    return f


def cur_fn(v):
    def f(d):
        x, CY = GX, D.CY
        D.put(d, x, str(v), din(32), D.CUR + (255,), 'm')
        D.put(d, x + 32, f'{v}A', din(12), AMBER + (170,), 'm')
        d.polygon([P(x - 30, CY - 6), P(x - 30, CY + 6), P(x - 21, CY)], fill=D.CUR + (255,))
        d.line(P(x - 11, CY + 17, x + 11, CY + 17), fill=D.CUR + (220,), width=S)
        if v < 36:
            sx = x + STEP / 2 + 6
            d.line(P(sx, CY - 7, sx, CY + 7), fill=AMBER + (60,), width=S)
    return f


def side_fn(v):
    def f(d):
        x, CY = GX, D.CY
        D.put(d, x, str(v), din(16), AMBER + (185,), 'm')
        D.put(d, x + 26, f'{v}A', din(12), AMBER + (140,), 'm')
        sx = x + STEP / 2 + 6                            # 左边那一帧右侧的分隔线（右边那一帧画了也在画外，固件只在左边用）
        d.line(P(sx, CY - 7, sx, CY + 7), fill=AMBER + (60,), width=S)
    return f


def exp_fn(d):
    D.put(d, D.R_TXT, '/ 36 EXP', din(14), AMBER + (170,), 'r')


def full36_fn(d):
    D.put(d, GX + 4, '36', din(32), D.CUR + (255,), 'r')
    D.put(d, GX + 10, '/ 36', din(16), AMBER + (170,))


def fulltxt_fn(d):
    D.put(d, D.R_TXT, '已拍满 · 请换卷', pf(14, 'Semibold'), AMBER + (255,), 'r')


TOAST_HEAD = '继续拍摄 · '


def toast_head_fn(d):
    D.put(d, GX, TOAST_HEAD, pf(14, 'Semibold'), AMBER + (255,), 'r')


def toast_digit_fn(k):
    def f(d):
        D.put(d, GX, str(k), din(18), D.CUR + (255,))
    return f


def toast_tail_fn(d):
    D.put(d, GX, ' / 36', din(16), AMBER + (200,))


def glyph_fn(ch, size=EXPO_FONT, fill=EXPO_RGBA):
    def f(d):
        font = din(size)
        t = font.getbbox('8', anchor='ls')[1]
        d.text((GLX * S, EXPO_CY * S - t / 2), ch, font=font, fill=fill, anchor='ls')
    return f


ISOL_FONT, ISOL_RGBA = 12, AMBER + (170,)      # 同帧号旁「8A」


def isol_adv():
    return int(round(din(ISOL_FONT).getlength('ISO') / S))


ISOLA_FONT = 11


def isola_fn(d):
    """自动 ISO 标签：「ISO」上、「AUTO」下，左对齐 GLX，两行合起来和大字数字同高（中线 EXPO_CY）"""
    font = din(ISOLA_FONT)
    cap = -font.getbbox('8', anchor='ls')[1] / S
    gap = 2.5
    y1 = EXPO_CY - gap / 2
    d.text((GLX * S, y1 * S), 'ISO', font=font, fill=ISOL_RGBA, anchor='ls')
    d.text((GLX * S, (y1 + gap + cap) * S), 'AUTO', font=font, fill=ISOL_RGBA[:3] + (235,), anchor='ls')


def isola_adv():
    return int(round(din(ISOLA_FONT).getlength('AUTO') / S))


def badge(d, cx, text, size, left=None):
    """橙色细框（圆角）里一段字（DIN 琥珀），中心 cx（或左端 left），中线 EXPO_CY → 返回框宽"""
    font = din(size)
    w = d.textlength(text, font=font) / S
    bw = max(34, w + 14) if size >= 20 else w + 10
    bh = 26 if size >= 20 else 20
    x0 = cx - bw / 2 if left is None else left
    d.rounded_rectangle(P(x0, EXPO_CY - bh / 2, x0 + bw, EXPO_CY + bh / 2), radius=int(4 * S), outline=AMBER + (210,),
                        width=int(1.4 * S))
    t = font.getbbox('8', anchor='ls')[1]
    d.text(((x0 + bw / 2) * S, EXPO_CY * S - t / 2), text, font=font, fill=AMBER + (245,), anchor='ms')
    return bw


def piece_badge(text, cx, size, left=None):
    img = blank()
    D.print_layer(img, lambda d: badge(d, cx, text, size, left))
    return crop(shrink(img))


def piece_mode(m):
    """档位标：琥珀细框里档位字（DIN 22），中心 MODE_X"""
    return piece_badge(m, MODE_X, 22)


def auto_adv():
    d = ImageDraw.Draw(blank())
    return int(round(d.textlength('AUTO', font=din(17)) / S + 10))


HINT_R = W - 16                  # 提示右端（和状态栏右边对齐）


def adj_lever(img, cx, cy):
    """放大版 ADJ 拨杆（照 GR IIIx 机背）：黑底座 + 横向拨杆，杆身上直接印「ADJ」，右侧两个金色箭头（只右拨过片）"""
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    d.rounded_rectangle(P(cx - 30, cy - 12, cx + 30, cy + 12), radius=int(12 * S), fill=(20, 20, 20, 255),
                        outline=(255, 255, 255, 60), width=S)
    d.rounded_rectangle(P(cx - 25, cy - 8, cx + 25, cy + 8), radius=int(8 * S), fill=(62, 62, 62, 255))
    d.rounded_rectangle(P(cx - 25, cy - 8, cx + 25, cy - 3), radius=int(4 * S), fill=(96, 96, 96, 255))
    for k in (-22, -19.5, 19.5, 22):              # 两端防滑纹
        d.line(P(cx + k, cy - 6, cx + k, cy + 6), fill=(24, 24, 24, 255), width=S)
    f = din(14)
    t = f.getbbox('8', anchor='ls')[1]
    d.text((cx * S, cy * S - t / 2), 'ADJ', font=f, fill=CREAM + (255,), anchor='ms')
    for k, al in ((35, 255), (44, 150)):          # 只朝右
        d.polygon([P(cx + k, cy - 7), P(cx + k, cy + 7), P(cx + k + 8, cy)], fill=GOLD + (al,))
    img.alpha_composite(lay)


def piece_hint():
    """待过片：深色半透明胶囊里「[ADJ 拨杆] ▶▶ 右拨过片」，顶部片边下方、右对齐 HINT_R（机主 2026-11-29：放大、ADJ 写在图标上）"""
    img = blank()
    f2 = pf(17)
    tw = ImageDraw.Draw(img).textlength('右拨过片', font=f2) / S
    pad, gap = 10, 12
    x1 = HINT_R
    x0 = x1 - (pad + 60 + 22 + gap + tw + pad + 2)
    pill = layer(img)
    ImageDraw.Draw(pill).rounded_rectangle(P(x0, HINT_CY - 17, x1, HINT_CY + 17), radius=int(17 * S),
                                           fill=(10, 10, 10, 130), outline=(255, 255, 255, 30), width=S)
    img.alpha_composite(pill)
    cx = x0 + pad + 30
    adj_lever(img, cx, HINT_CY)
    D.print_layer(img, lambda dd: dd.text(P(cx + 30 + 22 + gap, HINT_CY), '右拨过片', font=f2, fill=GOLD + (250,),
                                          anchor='lm'))
    return crop(shrink(img))


def piece_note(text):
    """V13：顶部片边下方右对齐的深色半透明胶囊 + 金色字（同 piece_hint 的位置和底）"""
    img = blank()
    f2 = pf(17)
    tw = ImageDraw.Draw(img).textlength(text, font=f2) / S
    pad = 14
    x1 = HINT_R
    x0 = x1 - (pad + tw + pad)
    pill = layer(img)
    ImageDraw.Draw(pill).rounded_rectangle(P(x0, HINT_CY - 17, x1, HINT_CY + 17), radius=int(17 * S),
                                           fill=(10, 10, 10, 150), outline=(255, 255, 255, 30), width=S)
    img.alpha_composite(pill)
    D.print_layer(img, lambda dd: dd.text(P(x0 + pad, HINT_CY), text, font=f2, fill=GOLD + (250,), anchor='lm'))
    return crop(shrink(img))


UHINT_TEXT = 'U 档不能拍 · 请转到 P / Av / Tv / M'
MHINT_TEXT = 'AWWW 相机开着 · 不能录像'


def piece_topstrip():
    """顶部片边：同底边 roll_mock11d.strip 的画法（灰、半透明、上下两排齿孔、上亮下暗两道细线），从最左到最右；
    三栏之间各一道细分隔刻线（同帧与帧之间）"""
    img = blank()
    h = P(TS_BOT)[0] - P(TS_TOP)[0]
    t = np.linspace(0, 1, h)[:, None]
    base = np.zeros((h, img.width, 4), np.float64)
    base[..., 0] = base[..., 1] = base[..., 2] = (70 - 16 * t)
    base[..., 3] = 85
    base[..., :3] += (np.exp(-((t - 0.2) / 0.07) ** 2) * 30)[:, :, None]
    st = Image.fromarray(np.clip(base, 0, 255).astype(np.uint8))
    m = Image.new('L', st.size, 255)
    md = ImageDraw.Draw(m)
    for x in range(8, W + 20, 22):
        for yy in (TS_TOP + 5, TS_BOT - 14):
            md.rounded_rectangle(P(x, yy - TS_TOP, x + 12, yy - TS_TOP + 9), radius=int(2.2 * S), fill=0)
    st.putalpha(Image.fromarray(np.minimum(np.array(st.getchannel('A')), np.array(m))))
    lay = layer(img)
    lay.alpha_composite(st, (0, P(TS_TOP)[0]))
    d = ImageDraw.Draw(lay)
    d.line(P(0, TS_TOP, W, TS_TOP), fill=(255, 255, 255, 60), width=S)
    d.line(P(0, TS_BOT, W, TS_BOT), fill=(0, 0, 0, 90), width=S)
    for sx in SEP_X:
        d.line(P(sx, EXPO_CY - 7, sx, EXPO_CY + 7), fill=AMBER + (60,), width=S)
    img.alpha_composite(lay)
    return crop(shrink(img))


def gl_tables():
    """→ (GL_IDX[96], GL_ADV[96])：字符 32..127 → 字形序号（255 = 只占位不画，如空格）/ 前进像素（0 = 不认识，跳过）"""
    font = din(EXPO_FONT)
    idx, adv = [255] * 96, [0] * 96
    for c in GL_CHARS:
        k = ord(c) - 32
        adv[k] = max(1, int(round(font.getlength(c) / S)))
        idx[k] = GL_CHARS.index(c)
    return idx, adv


def status_strip(img, color, label):
    """状态印在顶部片边第五栏：灯中心 STATUS_LAMP（三种状态同一位置），字接在右边，中线 EXPO_CY"""
    lamp(img, STATUS_LAMP, EXPO_CY, color, 4.2)
    ImageDraw.Draw(img).text(P(STATUS_LAMP + 14, EXPO_CY), label, font=pf(15), fill=CREAM + (245,), anchor='lm')


def piece_pill(state):
    img = blank()
    if state == 0:
        status_strip(img, GREEN, '待拍摄')
    elif state == 1:
        status_strip(img, RED, '待过片')
    else:
        status_strip(img, RED, '已拍满')
    return crop(shrink(img))


def st_done(img, lay):
    """状态小图统一加一圈柔和的暗影（亮背景上也看得清）"""
    M.shadow(img, lay, 1.6, 0.6, 0.75)
    return crop(shrink(img))


def st_batt(k):
    """电池（顶部片边上、状态右边，中线 EXPO_CY）：圆角外框 + 正极头；k = 0..3 格（0 = 空：红框），4 = 外接电（框里一道闪电）"""
    img = blank()
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    x0, w, h = BATT_X0, BATT_W, BATT_H
    cy = EXPO_CY
    y0 = cy - h / 2
    col = (RED if k == 0 else CREAM) + (240,)
    d.rounded_rectangle(P(x0, y0, x0 + w, y0 + h), radius=int(2.3 * S), outline=col, width=int(1.3 * S))
    d.rectangle(P(x0 + w + 0.5, cy - 2.6, x0 + w + 2.6, cy + 2.6), fill=col)
    if k == 4:
        cx = x0 + w / 2
        d.polygon([P(cx + 1.3, y0 + 1.8), P(cx - 3.6, cy + 0.9), P(cx - 0.4, cy + 0.9), P(cx - 1.3, y0 + h - 1.8),
                   P(cx + 3.6, cy - 0.9), P(cx + 0.4, cy - 0.9)], fill=GOLD + (245,))
    else:
        for j in range(k):
            bx = x0 + 2.8 + j * 6.4
            d.rectangle(P(bx, y0 + 2.8, bx + 5, y0 + h - 2.8), fill=CREAM + (240,))
    return st_done(img, lay)


def st_wb(k):
    """白平衡（顶部片边上、档位标后面）：两行左对齐 WB_X，上小号琥珀「WB」、下暖白值，两行合起来居中于 EXPO_CY（同自动 ISO 标签）"""
    img = blank()
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    f1, f2 = din(WB_FONT1), pf(WB_FONT2, 'Semibold')
    cap1 = -f1.getbbox('8', anchor='ls')[1] / S
    b2 = f2.getbbox(WB_LABELS[k], anchor='ls')
    h2 = -b2[1] / S
    gap = 3
    top = EXPO_CY - (cap1 + gap + h2) / 2
    # 两行按墨迹左端对齐到 WB_X（机主 2026-11-30 第五轮「橙色 WB 和下面白字对齐」：中文字自带左边空，日光差 2 像素多）
    d.text(((WB_X * S) - ink_left('WB', f1), (top + cap1) * S), 'WB', font=f1, fill=AMBER + (230,), anchor='ls')
    d.text(((WB_X * S) - ink_left(WB_LABELS[k], f2), (top + cap1 + gap + h2) * S), WB_LABELS[k], font=f2, fill=CREAM + (245,), anchor='ls')
    return st_done(img, lay)


def ink_left(text, font):
    """字在 anchor='ls' 原点右边第一列有墨的位置（放大后像素）"""
    m = Image.new('L', (int(font.getlength(text)) + 400, 400), 0)
    ImageDraw.Draw(m).text((200, 300), text, font=font, fill=255, anchor='ls')
    cols = np.where(np.asarray(m).max(0) > 40)[0]
    return int(cols[0]) - 200 if len(cols) else 0


def ev_scale():
    """曝光补偿刻度尺（底部片边上方、画面正中）：-3..+3，整档长刻度（0 最长），1/3 档短刻度；只在 -3、0、+3 标数字"""
    img = blank()
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    c = CREAM + (250,)
    for t in range(-9, 10):
        x = EV_CX + t * EV_STEP
        h = 8 if t == 0 else (6 if t % 3 == 0 else 3)
        wd = 2.0 if t % 3 == 0 else 1.4
        d.rectangle(P(x - wd / 2, EV_TICK_Y - h, x + wd / 2, EV_TICK_Y), fill=c)
    f = din(13)
    for t, txt in ((-9, '-3'), (0, '0'), (9, '+3')):
        d.text(((EV_CX + t * EV_STEP) * S, EV_LBL_Y * S), txt, font=f, fill=CREAM + (245,), anchor='ms')
    return st_done(img, lay)


def ev_pointer():
    """橙色小尖头：顶点朝上对着刻度，画在 0 的位置"""
    img = blank()
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    d.polygon([P(EV_CX, EV_PTR_Y), P(EV_CX - 4.6, EV_PTR_Y + 7.5), P(EV_CX + 4.6, EV_PTR_Y + 7.5)], fill=AMBER + (255,))
    return st_done(img, lay)


def ev_over(sign):
    """超出 ±3：刻度尺端点外侧一个橙色小箭头，指向外（尖头本身停在端点）"""
    img = blank()
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    x0 = EV_CX + sign * (9 * EV_STEP + 7)
    cy = EV_PTR_Y + 4                                   # 和尖头同一条线，在停住的尖头外侧
    d.polygon([P(x0 + sign * 5.5, cy), P(x0, cy - 4), P(x0, cy + 4)], fill=AMBER + (250,))
    return st_done(img, lay)


def ev_code(ev):
    """主记录 +0x20 浮点 EV → 状态第 4 字节高 7 位里的码（和 src/v18_void.s st_read 同算法）：1/3 档取整、夹到 -15..15、+16（0 = 不画）"""
    import math
    if ev != ev:
        t = 0
    else:
        v = np.float32(ev) * np.float32(3.0)
        t = int(np.rint(v)) if math.isfinite(v) else (15 if v > 0 else -15)
    return max(-15, min(15, t)) + 16


def mode_box():
    """档位框的大小（四个档位里最宽的那个；同 badge() 的算法，DIN 22）→ (宽, 高)"""
    d = ImageDraw.Draw(blank())
    return max(max(34, d.textlength(m, font=din(22)) / S + 14) for m in MODES), 26


def st_crop(k):
    """裁切（机主 2026-11-30 第三轮）：框和顶部档位框一样大（同圆角、线宽、颜色），左端 ST_X0、中线 ST_CY。
    字照镜头刻字：大号「50」/「71」+ 小号「mm」（字号 0.618 倍，同一基线），数字字高居中于框，整组水平居中；放不下就一起缩"""
    img = blank()
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    num = ('50', '71')[k]
    bw, bh = mode_box()
    assert abs(ST_X0 - (MODE_X - bw / 2)) < 0.01, (ST_X0, MODE_X, bw)   # 和档位框对齐
    gap = 1
    size = 22
    while True:
        fn, fu = din(size), din(round(size * 0.618))
        wn, wu = d.textlength(num, font=fn) / S, d.textlength('mm', font=fu) / S
        if wn + gap + wu <= bw - 7.5 or size <= 10:
            break
        size -= 1
    d.rounded_rectangle(P(ST_X0, ST_CY - bh / 2, ST_X0 + bw, ST_CY + bh / 2), radius=int(4 * S), outline=AMBER + (210,),
                        width=int(1.4 * S))
    t = fn.getbbox('8', anchor='ls')[1]
    x = ST_X0 + (bw - (wn + gap + wu)) / 2
    base = ST_CY * S - t / 2
    d.text((x * S, base), num, font=fn, fill=AMBER + (245,), anchor='ls')
    d.text(((x + wn + gap) * S, base), 'mm', font=fu, fill=AMBER + (245,), anchor='ls')
    return st_done(img, lay)


def st_macro():
    """微距：郁金香（花苞三个尖 + 细茎 + 左边一片斜叶），暖白。
    占一个档位框宽的格子、图形（墨迹 cx-8..cx+5.5）居中在格子里：单独开微距时正好在档位框正下方；
    跟在裁切框后面时（ST_GAP = 0）离框约 10 像素"""
    img = blank()
    lay = layer(img)
    d = ImageDraw.Draw(lay)
    cx, c = ST_X0 + mode_box()[0] / 2 + 1.25, CREAM + (245,)
    top = ST_CY - 11
    d.pieslice(P(cx - 5.5, top + 1, cx + 5.5, top + 11), 0, 180, fill=c)
    d.polygon([P(cx - 5.5, top + 6), P(cx - 5.5, top), P(cx - 2.6, top + 3.5), P(cx, top - 0.5), P(cx + 2.6, top + 3.5),
               P(cx + 5.5, top), P(cx + 5.5, top + 6)], fill=c)
    d.line(P(cx, top + 10, cx, ST_CY + 11), fill=c, width=int(1.3 * S))
    d.polygon([P(cx - 0.6, ST_CY + 10), P(cx - 8, ST_CY + 1), P(cx - 6.5, ST_CY + 0.5), P(cx - 0.6, ST_CY + 6)], fill=c)
    return st_done(img, lay)

def pieces():
    out = [None] * COUNT
    out[ID_BASE] = piece_base()
    out[ID_TOPGRAD] = piece_topgrad()
    for n in range(1, FILMS + 1):
        out[ID_CAN + n - 1] = piece_can(n)
        out[ID_NAME + n - 1] = printed(name_fn(n))
    for v in range(1, 37):
        out[ID_CUR + v - 1] = printed(cur_fn(v))
        out[ID_SIDE + v - 1] = printed(side_fn(v))
    out[ID_EXP] = printed(exp_fn)
    out[ID_FULL36] = printed(full36_fn)
    out[ID_FULLTXT] = printed(fulltxt_fn)
    for s in range(3):
        out[ID_PILL + s] = piece_pill(s)
    out[ID_TOAST] = printed(toast_head_fn)
    for k in range(10):
        out[ID_TDIG + k] = printed(toast_digit_fn(k))
    out[ID_TTAIL] = printed(toast_tail_fn)
    out[ID_TOPSTRIP] = piece_topstrip()
    out[ID_ISOL] = printed(glyph_fn('ISO', ISOL_FONT, ISOL_RGBA))
    for k, m in enumerate(MODES):
        out[ID_MODE + k] = piece_mode(m)
    out[ID_AUTO] = piece_badge('AUTO', 0, 17, left=GLX)
    out[ID_HINT] = piece_hint()
    out[ID_ISOLA] = printed(isola_fn)
    for k, c in enumerate(GL_CHARS):
        out[ID_GL + k] = printed(glyph_fn(c, fill=ISOL_RGBA[:3] + (240,) if c in AMBER_CH else EXPO_RGBA))
    out[ID_UHINT] = piece_note(UHINT_TEXT)
    out[ID_MHINT] = piece_note(MHINT_TEXT)
    for k in range(BATT_N):
        out[ID_BATT + k] = st_batt(k)
    for k in range(len(WB_LABELS)):
        out[ID_WB + k] = st_wb(k)
    for k in range(2):
        out[ID_CROP + k] = st_crop(k)
    out[ID_MACRO] = st_macro()
    out[ID_EVS] = ev_scale()
    out[ID_EVP] = ev_pointer()
    out[ID_EVL] = ev_over(-1)
    out[ID_EVR] = ev_over(1)
    return out


def encode(x, y, a):
    """自带调色板（最多 256 色，ARGB）+ 按行游程"""
    h, w = a.shape[:2]
    im = Image.fromarray(a)
    if len(np.unique(a.reshape(-1, 4), axis=0)) <= 256:
        cols, idx = np.unique(a.reshape(-1, 4), axis=0, return_inverse=True)
        idx = idx.reshape(h, w)
    else:
        q = im.quantize(256, method=Image.Quantize.FASTOCTREE)
        pal = np.array(q.getpalette(rawmode='RGBA')[:256 * 4], np.uint8).reshape(-1, 4)
        idx = np.asarray(q)
        used = np.unique(idx)
        remap = np.zeros(256, int)
        remap[used] = np.arange(len(used))
        cols, idx = pal[used], remap[idx]
        cols[cols[:, 3] == 0] = 0
    # V13：取景 OSD 画布每像素 u32 = R | G<<8 | B<<16 | A<<24（和卡上页面、原厂 ICONBIN 一样）；V12 写成 A R G B，真机橙色变蓝（机主 2026-11-30）
    argb = [(int(c[3]) << 24) | (int(c[2]) << 16) | (int(c[1]) << 8) | int(c[0]) for c in cols]
    body = bytearray(struct.pack('<6H', x, y, w, h, len(argb), 0))
    body += struct.pack(f'<{len(argb)}I', *argb)
    for r in range(h):
        row = idx[r]
        c = 0
        while c < w:
            k = c
            while k < w and k - c < 255 and row[k] == row[c]:
                k += 1
            body += bytes([k - c, int(row[c])])
            c = k
    return bytes(body)


def decode(blob, i):
    """Python 参考解码（给仿真对照）：→ (x, y, ARGB uint32 h×w)"""
    off = struct.unpack_from('<I', blob, 8 + 4 * i)[0]
    x, y, w, h, nc, _ = struct.unpack_from('<6H', blob, off)
    pal = np.array(struct.unpack_from(f'<{nc}I', blob, off + 12), np.uint32)
    p = off + 12 + 4 * nc
    out = np.zeros((h, w), np.uint32)
    for r in range(h):
        c = 0
        while c < w:
            n, k = blob[p], blob[p + 1]
            out[r, c:c + n] = pal[k]
            c += n
            p += 2
    return x, y, out


def build(write=True):
    write_rc()
    write_gl()
    ps = pieces()
    bodies = [encode(*p) for p in ps]
    head = 8 + 4 * len(bodies)
    offs, o = [], head
    for b in bodies:
        offs.append(o)
        o += (len(b) + 3) & ~3
    blob = bytearray(b'RL12' + struct.pack('<I', len(bodies)) + struct.pack(f'<{len(offs)}I', *offs))
    for b in bodies:
        blob += b + bytes(((len(b) + 3) & ~3) - len(b))
    for i in range(len(bodies)):                  # 固件只清 0..TOP_Y1 和 BOT_Y0..H 两段：每块都得落在其中一段里
        x, y, a = decode(bytes(blob), i)
        assert y + a.shape[0] <= TOP_Y1 or y >= 376, (i, y, a.shape)
    if write:
        OUT_BIN.write_bytes(bytes(blob))
    return bytes(blob)




# 倒数表：RC[a] = ceil(2^32 / (a*255))，a = 1..255（src/roll13_rc.h，C 版 over 用 umull 取高 32 位）
RC = [0] + [-(-(1 << 32) // (a * 255)) for a in range(1, 256)]
RC_H = LAB / 'src/roll18_rc.h'


def write_rc():
    body = ',\n'.join(', '.join(f'0x{v:08X}u' for v in RC[i:i + 8]) for i in range(0, 256, 8))
    text = f'/* tools/make_roll18.py 生成，别手改：RC[a] = ceil(2^32 / (a*255)) */\nstatic const u32 RC[256] = {{\n{body}\n}};\n'
    if not RC_H.exists() or RC_H.read_text() != text:
        RC_H.write_text(text)


GL_H = LAB / 'src/roll18_gl.h'


def write_gl():
    idx, adv = gl_tables()
    wb_map = ', '.join(str(WB_CODES.get(c, 255)) for c in range(256))
    row = lambda v: ',\n'.join(', '.join(str(x) for x in v[i:i + 16]) for i in range(0, 96, 16))
    text = (f'/* tools/make_roll18.py 生成，别手改：片边素材块数、曝光读数字形表（字符 32..127） */\n'
            f'#define RL_COUNT {COUNT}\n#define ID_TOPSTRIP {ID_TOPSTRIP}\n#define ID_ISOL {ID_ISOL}\n#define ID_GL {ID_GL}\n'
            f'#define GLX {GLX}\n#define ISOL_ADV {isol_adv() + ISOL_GAP}\n#define AUTO_ADV {auto_adv()}\n#define ID_ISOLA {ID_ISOLA}\n#define ISOLA_ADV {isola_adv() + ISOL_GAP}\n'
            f'#define ID_MODE {ID_MODE}\n#define N_MODES {len(MODES)}\n#define ID_AUTO {ID_AUTO}\n#define ID_HINT {ID_HINT}\n#define ID_UHINT {ID_UHINT}\n#define ID_MHINT {ID_MHINT}\n#define TOP_Y1 {TOP_Y1}\n'
            f'#define ID_BATT {ID_BATT}\n#define ID_WB {ID_WB}\n#define N_WB {len(WB_LABELS)}\n#define ID_CROP {ID_CROP}\n#define ID_MACRO {ID_MACRO}\n'
            f'#define ST_X0 {ST_X0}\n#define ST_GAP {ST_GAP}\n#define ID_EVS {ID_EVS}\n#define ID_EVP {ID_EVP}\n#define ID_EVL {ID_EVL}\n#define ID_EVR {ID_EVR}\n#define EV_STEP {EV_STEP}\n'
            'static const u8 WB_MAP[256] = {' + wb_map + '};\n'
            f'static const int COL_X[3] = {{{COL_X[0]}, {COL_X[1]}, {COL_X[2]}}};\n'
            f'static const u8 GL_IDX[96] = {{\n{row(idx)}\n}};\nstatic const u8 GL_ADV[96] = {{\n{row(adv)}\n}};\n')
    if not GL_H.exists() or GL_H.read_text() != text:
        GL_H.write_text(text)


EXPO_LEN = 26                    # 曝光读数块：快门 / 光圈 / ISO 各 8 字节（0 结尾）+ 档位码（0..3，别的 = 不画）+ 自动 ISO（1 = 是）


def expo_block(mode, tv, av, iso):
    """预览 / 仿真用：拼成和固件视图 RV_EXP 一样的 26 字节块；iso 前加 * = 自动 ISO"""
    aiso = iso.startswith('*')
    b = bytearray(EXPO_LEN)
    for k, t in enumerate((tv, av, iso.lstrip('*'))):
        e = t.encode('ascii')[:7]
        b[8 * k:8 * k + len(e)] = e
    b[24] = MODES.index(mode) if mode in MODES else 0xFF
    b[25] = int(aiso)
    return bytes(b)


def expo_ref(dst, blob, f):
    """曝光读数（和 src/roll13.c expo_draw 同算法）：f = 26 字节块（或 (档位, 快门, 光圈, ISO) 四元组，先转成块）。
    顶部片边总是画；档位码 < N_MODES 画档位标；三栏各一组居中于 COL_X，空串那栏不画；
    ISO 栏前加标签（自动 ISO =「ISO / AUTO」两行，否则「ISO」）；ISO 串正好是 AUTO（原厂没给数）= 画橙色 AUTO 框"""
    if isinstance(f, tuple):
        f = expo_block(*f)
    idx, adv = gl_tables()

    def put(i, dx):
        x, y, a = decode(blob, i)
        over(dst, x + dx, y, a)
    put(ID_TOPSTRIP, 0)
    if f[24] < len(MODES):
        put(ID_MODE + f[24], 0)
    aiso = f[25] != 0
    for col in range(3):
        sb = f[8 * col:8 * col + 8]
        n = 0
        while n < 7 and sb[n]:
            n += 1
        ks = [c - 32 for c in sb[:n] if 0 <= c - 32 < 96 and adv[c - 32]]
        if not ks:
            continue
        auto = col == 2 and bytes(sb[:5]) == b'AUTO\0'
        lab = ((isola_adv() if aiso else isol_adv()) + ISOL_GAP) if col == 2 else 0
        w = (auto_adv() if auto else sum(adv[k] for k in ks)) + lab
        pen = COL_X[col] - w // 2
        if col == 2:
            put(ID_ISOLA if aiso else ID_ISOL, pen - GLX)
            pen += lab
        if auto:
            put(ID_AUTO, pen - GLX)
            continue
        for k in ks:
            put(ID_GL + idx[k], pen - GLX)
            pen += adv[k]


# ---------------------------------------------------------------------------- 参考合成（和 src/roll13.c 同一算法，给仿真对照 / 出预览）
ST_READY, ST_WIND, ST_FULL = 0, 1, 2


def over(dst, x, y, src, xa=0, xb=None):
    """straight alpha 的 over（整数，和 C 版逐位一致）：dst h×w uint32 ARGB"""
    h, w = src.shape
    H_, W_ = dst.shape
    xb = W_ if xb is None else xb
    x0, y0, x1, y1 = max(x, 0, xa), max(y, 0), min(x + w, W_, xb), min(y + h, H_)
    if x0 >= x1 or y0 >= y1:
        return
    s = src[y0 - y:y1 - y, x0 - x:x1 - x].astype(np.int64)
    d = dst[y0:y1, x0:x1].astype(np.int64)
    sa, da = s >> 24, d >> 24
    oa = sa + (da * (255 - sa) + 127) // 255
    rc = np.array(RC, np.uint64)[oa]
    out = np.zeros_like(s)
    for sh in (16, 8, 0):
        sc, dc = (s >> sh) & 255, (d >> sh) & 255
        num = sc * sa * 255 + dc * da * (255 - sa) + (oa * 255) // 2
        c = ((num.astype(np.uint64) * rc) >> np.uint64(32)).astype(np.int64)      # 除以 oa*255：查倒数表相乘（固件没有除法指令）
        out |= np.clip(c, 0, 255) << sh
    out |= oa << 24
    dst[y0:y1, x0:x1] = np.where(sa > 0, out, d).astype(np.uint32)


def status_ref(dst, blob, st):
    """V18 状态小图（和 src/roll18.c st_draw 同算法）：st = 4 字节（电池 0..4 / 别的不画、白平衡原厂码、裁切 0 无 / 1 50mm / 2 71mm、微距 0 / 1）"""
    for i in ([ID_BATT + st[0]] if st[0] < BATT_N else []) + ([ID_WB + WB_CODES[st[1]]] if WB_CODES.get(st[1], 255) != 255 else []):
        x, y, a = decode(blob, i)                        # 电池、白平衡：顶部片边上，固定位置
        over(dst, x, y, a)
    ids = []
    if st[2] in (1, 2):
        ids.append(ID_CROP + st[2] - 1)
    if st[3] & 1:
        ids.append(ID_MACRO)
    pen = ST_X0
    for i in ids:
        x, y, a = decode(blob, i)
        over(dst, x + pen - ST_X0, y, a)
        pen += (x - ST_X0) + a.shape[1] + ST_GAP
    code = st[3] >> 1
    if code:                                             # 曝光补偿刻度尺：尖头按 1/3 档右挪，超出 ±3 停在端点 + 外侧箭头
        t = code - 16
        for i, dx in ((ID_EVS, 0), (ID_EVP, max(-9, min(9, t)) * EV_STEP)) + (((ID_EVL, 0),) if t < -9 else ()) + (((ID_EVR, 0),) if t > 9 else ()):
            x, y, a = decode(blob, i)
            over(dst, x + dx, y, a)


def compose_ref(blob, film, count, state, toast=False, slide=0, expo=('', '', '', ''), note=0, st=None):
    """slide：过片动画，帧号层多往右挪 slide 像素，并裁在胶片名右边到 / 36 EXP 左边之间（src/roll13.c 同）"""
    dst = np.zeros((H, W), np.uint32)

    def put(i, dx=0, xa=0, xb=None):
        x, y, a = decode(blob, i)
        over(dst, x + dx, y, a, xa, xb)

    put(ID_TOPGRAD)
    put(ID_BASE)
    put(ID_CAN + film - 1)
    put(ID_NAME + film - 1)
    if state == ST_FULL:
        put(ID_FULL36)
        put(ID_FULLTXT)
    elif toast:
        cur = count + 1 if state == ST_READY else count
        put(ID_TOAST)
        x = 0
        for ch in str(cur):
            put(ID_TDIG + int(ch), x)
            x += decode(blob, ID_TDIG + int(ch))[2].shape[1] + 1 + (decode(blob, ID_TDIG + int(ch))[0] - int(GX))
        put(ID_TTAIL, x)
        put(ID_EXP)
    else:
        cur = count + 1 if state == ST_READY else count
        xa, xb = 0, None
        if slide:
            nx, _, na = decode(blob, ID_NAME + film - 1)
            xa, xb = nx + na.shape[1], decode(blob, ID_EXP)[0]
        if cur > 1:
            put(ID_SIDE + cur - 2, slide - STEP, xa, xb)
        put(ID_CUR + cur - 1, slide, xa, xb)
        if cur < 36:
            put(ID_SIDE + cur, slide + STEP, xa, xb)
        put(ID_EXP)
    if expo is not None:
        expo_ref(dst, blob, expo)
    put(ID_PILL + state)
    if state == ST_WIND:
        put(ID_HINT)
    elif note & 2:
        put(ID_UHINT)
    elif note & 4:
        put(ID_MHINT)
    if st is not None:
        status_ref(dst, blob, st)
    return dst


def preview(blob, path, film=5):
    lab_h, pad = 44, 18
    from retext import FONT, FACES
    from PIL import ImageFont
    sheet = Image.new('RGB', (W, (H + lab_h) * 4 + pad * 3), (10, 10, 10))
    lf = ImageFont.truetype(FONT, 19, index=FACES['Medium'])
    sts = ((3, 0, 0, ev_code(0.0) << 1), (2, 2, 1, ev_code(-0.7) << 1), (0, 9, 2, 1 | ev_code(1.7) << 1), (4, 0xFF, 0, 1 | ev_code(4.0) << 1))   # 补偿 0 / -0.7 / +1.7 / +4（超出）
    for i, (st, cnt, toast, name, ex) in enumerate(((ST_READY, 7, False, '待拍摄 · Av', ('Av', '1/250', 'F2.8', '400')),
                                                  (ST_WIND, 8, False, '待过片 · P', ('P', '1/60', 'F5.6', '*1600')),
                                                  (ST_FULL, 36, False, '拍满 · M', ('M', '1/4000', 'F2.8', '100')),
                                                  (ST_READY, 12, True, '开机续拍提示 · Tv', ('Tv', '30"', 'F11', '3200')))):
        bg = M.live('grain').resize((W, H), Image.LANCZOS)
        lay = compose_ref(blob, film, cnt, st, toast, expo=ex, st=sts[i])
        a = np.dstack([lay & 255, (lay >> 8) & 255, (lay >> 16) & 255, lay >> 24]).astype(np.uint8)
        bg.alpha_composite(Image.fromarray(a))
        t = Image.new('RGB', (W, H + lab_h), (18, 18, 18))
        t.paste(bg.convert('RGB'), (0, lab_h))
        ImageDraw.Draw(t).text((W // 2, lab_h // 2), '固件拼法 · ' + name, font=lf, fill=GOLD, anchor='mm')
        sheet.paste(t, (0, i * (H + lab_h + pad)))
    sheet.save(path)


if __name__ == '__main__' and '--preview' in sys.argv:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    blob = OUT_BIN.read_bytes()
    for f in (5, 18, 36):
        preview(blob, OUT_DIR / f'片边预览_{f:02d}.png', f)
    print(OUT_DIR)


if __name__ == '__main__' and '--preview' not in sys.argv:
    b = build()
    print(f'{COUNT} 块，{len(b)} 字节 → {OUT_BIN}')
