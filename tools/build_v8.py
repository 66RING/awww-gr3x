"""打 V8（未放行，勿刷）：V7 的底子 + 按 V7 真机结果的改动（reports/v8-plan.md）。

和 V7 的区别：
  · 界面代码 src/v8_film.s：OK 装卷 / 卸卷不关菜单、卷图右上角装卷标签、质感四项（去漏光）、新版式页面（tools/design_v8.py）；
  · 去掉 V7 的质感出图 4 处（0x536DC124/C894/D29C、0x535131C0；真机证实不生效）——v8_film.s 里没有 tex_tune_wrap，awww_patches 自动跳过；
  · 新挂点 3 处（每处先核对原指令）：
      0x533AD3C0  ldrb r2,[r0,#0x9e]（SetVisible 第一条）      → b  vis_hook    诊断：谁把菜单藏起来的
      0x5316F3B8  movw r3,#0x13b（消息路由第一条）              → b  route_hook  半按 / 全按快门、MENU、PLAY 先关菜单
      0x535048E4  add r1,r1,#0xf8（JPEG 编码请求前）            → bl jpeg_hook   质感出图（下面）+ 诊断
  · 质感出图：JPEG 编码前直接改主图和同比例预览图——画幅黑边、HDF 柔光、时间戳、颗粒（src/tex_fx.c，tools/build_tex.py 编进
    v8_film.s；参考模型 tools/tex_model.py，tools/emu_v8.py 逐字节对照）；回放里重新编码的图和录像不动；
  · 出图：录像也用胶片色（film_tone.s 的 FILM_IN_MOVIE）；
  · 52 卷：加 GR1 V49 新增 17 卷（36–52，tools/film_order.py 的 V49 / ORDER8），色调表、图标目录、胶片号上限按 49 卷拟合胶片加长；
    收藏从 5 个字节扩到 7 个（+0x3E/+0x3F）；
  · 取景小图标换大字版（tools/make_film_icons.py --v8 → work/film_icons_v8，49 个）。
卡上：C:\\AWWW\\ 换成 work/awww_card_v8/AWWW 的 74 张（胶片 52 + 质感 19 + 关于 3；质感页重新编号，旧的要整个删掉再拷）。
产物：work/build/v8_已放行/fwdc243b.bin + manifest.json。
用法：.venv/bin/python -I tools/build_v8.py
"""
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
from awww_patches import patches as ui_patches, bl
from film_tables import build_patch
from film_order import FITTED8, ORDER8
from emu import RTOS
from make_film_icons import OUT8 as ICON_DIR
from pack_fw import pack, MAX_PKG
import build_tex

NAME = 'v8_已放行'
RTOS_BASE = 0x53000000

# (地址, 原指令, 符号, 'b' / 'bl')
HOOKS = [
    (0x533AD3C0, 0xE5D0209E, 'vis_hook', 'b'),
    (0x5316F3B8, 0xE300313B, 'route_hook', 'b'),
    (0x535048E4, 0xE28110F8, 'jpeg_hook', 'bl'),
]


def parts():
    """→ (界面 base, 界面代码, 界面符号, 出图补丁 dict, 出图信息)"""
    build_tex.generate()                                # 先把 tex_fx.c 编成 tex_fx.inc、重生成 tex_tables.bin
    base, code, syms = build(LAB / 'src/v8_film.s')
    assert 'tex_tune_wrap' not in syms and 'tex_need_df' not in syms   # V7 的质感出图挂点不要了
    assert 'tex_run' in syms and 'jpeg_tex' in syms and 'tex_tables' in syms and 'jpeg_diag' not in syms
    assert (syms['tex_tables'] & 15) == 0
    at = lambda sym, n: code[syms[sym] - base:syms[sym] - base + n]
    assert list(at('film_order', len(ORDER8))) == ORDER8, '界面里的胶片顺序和 film_order.ORDER8 不一致'
    assert at('fav_offs', 7) == bytes([0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x3E, 0x3F])
    fbase = (base + len(code) + 0x3F) & ~0x3F
    fp, finfo = build_patch(base=fbase, icons=True, movie=True, all_films=FITTED8, icon_dir=ICON_DIR)
    return base, code, syms, fp, finfo


def icon_patch():
    meta = json.loads((ICON_DIR / 'icons.json').read_text())
    data = (ICON_DIR / 'icons.bin').read_bytes()
    assert len(data) == 1600 * 4 * len(meta['films'])
    return {('ICONBIN', meta['spare_pixel_offset'] * 4): data}


def hook_patches(rtos, syms):
    out = {}
    for site, orig, sym, kind in HOOKS:
        ins, = struct.unpack_from('<I', rtos, site - RTOS_BASE)
        assert ins == orig, f'{site:#x} 原指令 {ins:#010x}，预期 {orig:#010x}'
        w = bl(site, syms[sym])
        out[site] = struct.pack('<I', w if kind == 'bl' else (w & 0x00FFFFFF) | 0xEA000000)
    return out


def blob_and_patches():
    base, code, syms, fp, finfo = parts()
    fbase = finfo['base']
    blob = code + bytes(fbase - base - len(code)) + fp.pop(fbase)
    rtos = RTOS.read_bytes()
    pt = ui_patches(rtos, syms)
    hp = hook_patches(rtos, syms)
    assert not set(pt) & set(fp) and not set(hp) & (set(pt) | set(fp))
    pt.update(fp)
    pt.update(hp)
    return base, blob, pt, syms, finfo


def main():
    base, blob, pt, syms, finfo = blob_and_patches()
    m, img = pack(NAME, pt, (base, blob), sec_patches=icon_patch(),
                  note='V8：52 卷、装卷开关、新版式、质感四项出图（颗粒、HDF、时间戳、画幅）、半按快门关菜单、录像胶片色、大字图标；诊断：SetVisible / 质感出图。已放行（2026-11-27 机主）。')
    print(json.dumps({k: m[k] for k in ('sha256', 'bytes', 'checks', 'decoded_matches_plan', 'frames', 'sections_byte_identical_to_stock',
                                        'rtos_prefix_identical_except_patches', 'header_identical_to_stock')}, ensure_ascii=False, indent=1))
    print('追加', m['rtos']['appended'], '字节；改动', len(pt), '处：', ', '.join(sorted(m['rtos']['patches'])))
    print(f'包 {m["bytes"]} 字节，升级上限 {MAX_PKG}，余量 {MAX_PKG - m["bytes"]}')
    ok = all(m['checks'].values()) and m['decoded_matches_plan'] and m['rtos_prefix_identical_except_patches']
    ok &= set(m['sections_byte_identical_to_stock']) == {'BOOTPARA', 'DRAMPARA', 'PARTPARA', 'M0', 'BOOT', 'LINUX', 'INITFS', 'SRIC',
                                                          'CPU', 'SHELLCMD', 'FDRVPARA'} and m['header_identical_to_stock']
    ok &= m['bytes'] <= MAX_PKG
    print('打包检查全部通过' if ok else '打包检查有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
