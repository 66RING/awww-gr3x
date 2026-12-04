"""打 V7：完整 AWWW 菜单（src/v7_film.s）+ 35 卷出图（src/film_tone.s 全部胶片）+ 取景小图标（ICONBIN 里 GR III 认证页的像素区）。

追加区：0x540B5600 起是界面代码、提示页、叠加图；紧接着（对齐 0x40）是 35 卷的出图代码、表和图标目录（tools/film_tables.py）。
原厂改动：
  · 界面 5 处（tools/awww_patches.py）：入口 0x53222838、三组写色调 0x5327B3A4/B3C4/B3E4、恢复设置 0x5327A0FC；
  · 出图（tools/film_tables.py）：0x536DC280(+2 nop)、0x536DD45C、0x536E87C4、三张按色调表的 movw/movt；
  · 取景图标：0x531710C4（bl lv_tone_icon）、图标目录的 3 组 movw/movt、3 处图标上限；
  · ICONBIN：GR III 认证页（图标 0x1E）像素区开头写 32 个 40x40 图标（段长度不变）。
卡上：C:\\AWWW\\ 里 60 张整页（tools/make_pages.py → work/awww_card/AWWW/）。
产物：work/build/v7_未放行_勿刷/fwdc243b.bin + manifest.json。
用法：.venv/bin/python -I tools/build_v7.py
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
from awww_patches import patches as ui_patches
from film_tables import build_patch
from emu import RTOS
from make_film_icons import OUT as ICON_DIR
from pack_fw import pack, MAX_PKG

NAME = 'v7_已放行'


def parts():
    """→ (界面 base, 界面代码, 界面符号, 出图补丁 dict, 出图信息)"""
    base, code, syms = build(LAB / 'src/v7_film.s')
    fbase = (base + len(code) + 0x3F) & ~0x3F
    fp, finfo = build_patch(base=fbase, icons=True)
    return base, code, syms, fp, finfo


def icon_patch():
    meta = json.loads((ICON_DIR / 'icons.json').read_text())
    data = (ICON_DIR / 'icons.bin').read_bytes()
    assert len(data) == 1600 * 4 * len(meta['films'])
    return {('ICONBIN', meta['spare_pixel_offset'] * 4): data}


def blob_and_patches():
    base, code, syms, fp, finfo = parts()
    fbase = finfo['base']
    blob = code + bytes(fbase - base - len(code)) + fp.pop(fbase)
    pt = ui_patches(RTOS.read_bytes(), syms)
    assert not set(pt) & set(fp)
    pt.update(fp)
    return base, blob, pt, syms, finfo


def main():
    base, blob, pt, syms, finfo = blob_and_patches()
    m, img = pack(NAME, pt, (base, blob), sec_patches=icon_patch(),
                  note='V7：完整菜单（收藏/胶片/质感/关于）+ 35 卷出图 + 取景图标；整页图在卡上 C:\\AWWW\\。已放行（2026-11-27 机主）。')
    print(json.dumps({k: m[k] for k in ('sha256', 'bytes', 'checks', 'decoded_matches_plan', 'frames', 'sections_byte_identical_to_stock',
                                        'rtos_prefix_identical_except_patches', 'header_identical_to_stock')}, ensure_ascii=False, indent=1))
    print('追加', m['rtos']['appended'], '字节；改动', len(pt), '处：', ', '.join(sorted(m['rtos']['patches'])))
    print(f'包 {m["bytes"]} 字节，升级上限 {MAX_PKG}，余量 {MAX_PKG - m["bytes"]}')
    ok = all(m['checks'].values()) and m['decoded_matches_plan'] and m['rtos_prefix_identical_except_patches']
    ok &= set(m['sections_byte_identical_to_stock']) == {'BOOTPARA', 'DRAMPARA', 'PARTPARA', 'M0', 'BOOT', 'LINUX', 'INITFS', 'SRIC',
                                                          'CPU', 'SHELLCMD', 'FDRVPARA'} and m['header_identical_to_stock']
    print('打包检查全部通过' if ok else '打包检查有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
