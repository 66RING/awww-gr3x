"""仿真测试：取景画面的胶片图标（tools/make_film_icons.py + film_tables.py 的图标目录加长 + src/film_tone.s lv_tone_icon）。

真实代码：原厂 DrawIcon 0x5320A7A8、图标宽高 0x53209FB8 / 0x53209FEC、LiveViewController 更新色彩模式图标 0x53171064
（调 0x532A9B28 的那一处改成 bl lv_tone_icon）、SetIcon 0x5339A9A0；补丁全部来自 film_tables.build_patch()。
ICONBIN 用原厂文件，只把 32 个图标写进 GR III 认证页 0x1E 的像素区（上机时固件打包也这样写）。

检查：
  1. 原厂图标逐像素不变：0x000、0x015、0x166、0x224、0x0E8、0x1D、0x29E（目录最后一项）宽高和画出来的像素都和原厂相同；
  2. 新编号 0x29F..0x2BE：宽高 40x40，画出来 = work/film_icons/Lnn.png（透明像素不画，和原厂一样）；0x2BF（超出）宽高 0、不画；
  3. 取景图标更新：标准 + 选了第 n 卷 → 图标号 0x29F + 序号（3..30 → 0..27，32..35 → 28..31）；标准没选胶片 → 0x166（Std）；正片 17 → 原厂正片图标；
     胶片记在别的组 → 0x166；
  4. 换一卷胶片时图标号跟着变（SetIcon 只在编号变化时标脏，所以每卷一个编号才会重画）。
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu, LAB
from emu_drawicon import ICON_BASE, W, H, canvas, setup, DRAW_ICON
from film_tables import build_patch, FILMS
from make_film_icons import OUT as ICON_DIR

USER_REC = 0x55063F34
LV_ICON_UPDATE = 0x53171064
GROUPVIEW_CTOR = 0x53393CB4
GET_W, GET_H = 0x53209FB8, 0x53209FEC


def draw(e, src, surf, icon, x, y):
    """原厂 DrawIcon；宽高用原厂取宽高函数问（emu_drawicon.draw 直接读原来的目录，新编号读不到）"""
    w, h = e.call(GET_W, 0, icon), e.call(GET_H, 0, icon)
    p = e.alloc(0x30)
    e.w32(p, surf)
    e.uc.mem_write(p + 4, struct.pack('<4i', x, y, w, h))
    e.uc.mem_write(p + 0x14, struct.pack('<4i', x, y, w, h))
    e.uc.mem_write(p + 0x24, struct.pack('<H', icon))
    e.uc.mem_write(p + 0x28, struct.pack('<i', 0))
    e.call(DRAW_ICON, src, p)


def stock_draw(icons):
    e = Emu(verbose=False)
    src, surf, pixels = setup(e)
    out = {}
    for icon in icons:
        e.uc.mem_write(pixels, b'\0' * (W * H * 4))
        draw(e, src, surf, icon, 10, 10)
        out[icon] = (e.call(GET_W, 0, icon), e.call(GET_H, 0, icon), canvas(e, pixels).copy())
    return out


def main():
    patches, info = build_patch()
    meta_off = info['icon_desc']
    e = Emu(verbose=False)
    for a, b in patches.items():
        try:
            e.uc.mem_write(a, b)
        except Exception:
            e.map(a, len(b))
            e.uc.mem_write(a, b)
    src, surf, pixels = setup(e)
    icons_bin = (ICON_DIR / 'icons.bin').read_bytes()
    first_off = e.u32(meta_off[FILMS[0]] + 4)
    e.uc.mem_write(ICON_BASE + first_off * 4, icons_bin)
    ok = True

    # 1. 原厂图标
    stock_ids = [0x000, 0x015, 0x166, 0x224, 0x0E8, 0x1D, 0x29E]
    ref = stock_draw(stock_ids)
    bad = []
    for icon in stock_ids:
        e.uc.mem_write(pixels, b'\0' * (W * H * 4))
        w, h = e.call(GET_W, 0, icon), e.call(GET_H, 0, icon)
        if w:
            draw(e, src, surf, icon, 10, 10)
        got = canvas(e, pixels)
        if (w, h) != ref[icon][:2] or not np.array_equal(got, ref[icon][2]):
            bad.append(hex(icon))
    print(f'1. 原厂图标 {[hex(i) for i in stock_ids]} 宽高和像素不变{"（不同：" + str(bad) + "）" if bad else ""}')
    ok &= not bad

    # 2. 新编号
    bad = []
    for k, n in enumerate(FILMS):
        icon = 0x29F + k
        w, h = e.call(GET_W, 0, icon), e.call(GET_H, 0, icon)
        e.uc.mem_write(pixels, b'\0' * (W * H * 4))
        draw(e, src, surf, icon, 100, 100)
        got = canvas(e, pixels)[100:140, 100:140]
        want = np.asarray(Image.open(ICON_DIR / f'L{n:02d}.png').convert('RGBA'))
        drawn = want[..., 3] != 0                     # 透明度 0 的像素原厂不画（色键 0）
        if (w, h) != (40, 40) or not np.array_equal(got[drawn], want[drawn]) or got[~drawn].any():
            bad.append(n)
    over = (e.call(GET_W, 0, 0x2BF), e.call(GET_H, 0, 0x2BF))
    print(f'2. 新编号 0x29F..0x2BE（{len(FILMS)} 卷）：40x40、画出来和图标文件逐像素相同{"（不对：" + str(bad) + "）" if bad else ""}；0x2BF 宽高 {over}')
    ok &= not bad and over == (0, 0)

    # 3/4. 取景图标更新
    ctrl = e.alloc(0x800)
    st = e.alloc(0xC00)
    e.w32(ctrl + 0x4E8, st)
    view = e.alloc(0x100)
    e.call(GROUPVIEW_CTOR, view, 0, 0, 40, stack_args=(40,))
    e.w32(ctrl + 0x15C, view)
    e.stub(0x5320AD88, lambda em: 0)
    e.stub(0x5320B67C, lambda em: 0)
    rec = e.alloc(0xB28)

    def set_film(n, cur=0, tones=(11, 11, 11), where=0):
        f = [0, 0, 0]
        f[where] = n
        e.uc.mem_write(rec, bytes(0xB28))
        e.uc.mem_write(rec + 5, bytes(f))
        e.uc.mem_write(rec + 0xD, bytes([0xA7, f[0] ^ f[1] ^ f[2] ^ 0x3C]))
        e.uc.mem_write(rec + 0x1C0, bytes([cur]))
        for k, t in enumerate(tones):
            e.uc.mem_write(rec + 0x1C2 + 2 * k, bytes([t]))
        e.w32(USER_REC, rec)

    def lv_icon(tone):
        e.uc.mem_write(st + 0xA00, bytes([tone]))
        e.call(LV_ICON_UPDATE, ctrl, 0, 1)
        return struct.unpack('<H', bytes(e.uc.mem_read(view + 0xEA, 2)))[0]

    bad = []
    seq = []
    for k, n in enumerate(FILMS):
        set_film(n)
        got = lv_icon(11)
        seq.append(got)
        if got != 0x29F + k:
            bad.append((n, hex(got)))
    cases = []
    set_film(0)
    cases.append(('标准、没选胶片', lv_icon(11), 0x166))
    set_film(5, tones=(17, 11, 11))
    cases.append(('正片', lv_icon(17), 0x0E8))
    set_film(5, where=1)
    cases.append(('胶片记在 No1、当前 No0', lv_icon(11), 0x166))
    set_film(5, cur=1, where=1)
    cases.append(('胶片记在 No1、当前 No1', lv_icon(11), 0x29F + 2))
    wrong = [(c, hex(g), hex(w)) for c, g, w in cases if g != w]
    print(f'3. 取景图标：32 卷依次 {[hex(x) for x in seq[:4]]}…{hex(seq[-1])}{"（不对：" + str(bad) + "）" if bad else "，都对"}；'
          f'{[(c, hex(g)) for c, g, _ in cases]}{"（不对：" + str(wrong) + "）" if wrong else ""}')
    print(f'4. 换卷时图标号都不同={len(set(seq)) == len(FILMS)}；断言={e.asserts}')
    ok &= not bad and not wrong and len(set(seq)) == len(FILMS) and not e.asserts
    print('全部通过' if ok else '有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
