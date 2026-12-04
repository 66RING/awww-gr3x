"""打 V9（2026-11-28 机主放行）：V8 的底子 + 按 V8 真机结果的改动（reports/v9-plan.md）。

和 V8 的区别：
  · 界面代码 src/v9_film.s：半按 / 全按快门关菜单并把动作交给原厂；菜单打开后自我保护（不让别人藏、找不到就挂回、
    被藏就重显、不在最上层就挪上去）；诊断搬到 AW_RAM（0x5503A080，.data 和 BSS 之间的对齐空隙，构建时扫一遍原厂没引用）；
  · 质感出图：src/tex_fx9.c + tools/tex_model9.py（V8 的 tex_fx.c / tex_model.py 不动，V8 能原样重打）；
  · 挂点和 V8 相同 3 处（每处先核对原指令）：
      0x533AD3C0  ldrb r2,[r0,#0x9e]（SetVisible 第一条）      → b  vis_hook    打开后 HEAL_MS 内不让别人藏菜单
      0x5316F3B8  movw r3,#0x13b（消息路由第一条）              → b  route_hook  每条消息检查一下菜单还在不在
      0x535048E4  add r1,r1,#0xf8（JPEG 编码请求前）            → bl jpeg_hook   质感出图
产物：work/build/v9_已放行/fwdc243b.bin + manifest.json。
用法：.venv/bin/python -I tools/build_v9.py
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

NAME = 'v9_已放行'
AW_RAM, AW_RAM_LEN = 0x5503A080, 0x80          # 和 src/v9_film.s 一致
RTOS_BASE = 0x53000000

# (地址, 原指令, 符号, 'b' / 'bl')
HOOKS = [
    (0x533AD3C0, 0xE5D0209E, 'vis_hook', 'b'),
    (0x5316F3B8, 0xE300313B, 'route_hook', 'b'),
    (0x535048E4, 0xE28110F8, 'jpeg_hook', 'bl'),
]


def parts():
    """→ (界面 base, 界面代码, 界面符号, 出图补丁 dict, 出图信息)"""
    build_tex.generate(version=9)                       # 先把 tex_fx9.c 编成 tex_fx9.inc、重生成 tex_tables9.bin
    base, code, syms = build(LAB / 'src/v9_film.s')
    assert 'tex_tune_wrap' not in syms and 'tex_need_df' not in syms   # V7 的质感出图挂点不要了
    assert 'tex_run' in syms and 'jpeg_tex' in syms and 'tex_tables' in syms and 'jpeg_diag' not in syms
    assert 'heal' in syms and 'route_check' not in syms and 'diag_offs' not in syms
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


def aw_ram_unreferenced(rtos):
    """AW_RAM（.data 末尾 0x5503A080 到 BSS 开头 0x5503A100 的空隙）原厂没有引用：字面量、movw/movt 拼出来的地址都不落在
    [AW_RAM, AW_RAM+0xC0) 里（往后多看 0x40）。.data 最后的 0x5503A074/78/7C 是三个各自单独引用的字（没有更长的结构跨进来）。
    BSS 起点 0x5503A100 那个字面量（启动代码清零的起点）不算。返回发现的引用（应为空）。"""
    lo, hi = AW_RAM, AW_RAM + AW_RAM_LEN + 0x40
    n = len(rtos) // 4
    W = struct.unpack_from(f'<{n}I', rtos)
    out = []
    for i, w in enumerate(W):
        if AW_RAM <= w < AW_RAM + AW_RAM_LEN:
            out.append(('字面量', RTOS_BASE + 4 * i, w))
        if (w & 0x0FF00000) == 0x03000000 and (w >> 28) == 0xE:                 # movw rd, #lo
            rd, low = (w >> 12) & 15, ((w >> 4) & 0xF000) | (w & 0xFFF)
            for j in range(i + 1, min(n, i + 12)):
                v = W[j]
                if (v & 0x0FF00000) == 0x03400000 and ((v >> 12) & 15) == rd:  # movt rd, #hi
                    val = ((((v >> 4) & 0xF000) | (v & 0xFFF)) << 16) | low
                    if lo <= val < hi and val != 0x5503A100:
                        out.append(('movw/movt', RTOS_BASE + 4 * i, val))
                    break
    return out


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
    refs = aw_ram_unreferenced(rtos)
    assert not refs, f'AW_RAM 有原厂引用：{[(k, hex(a), hex(v)) for k, a, v in refs]}'
    pt = ui_patches(rtos, syms)
    hp = hook_patches(rtos, syms)
    assert not set(pt) & set(fp) and not set(hp) & (set(pt) | set(fp))
    pt.update(fp)
    pt.update(hp)
    return base, blob, pt, syms, finfo


def main():
    base, blob, pt, syms, finfo = blob_and_patches()
    m, img = pack(NAME, pt, (base, blob), sec_patches=icon_patch(),
                  note='V9：半按快门关菜单、菜单自我保护、诊断搬到 AW_RAM、质感加强 / 竖拍时间戳 / 不重复处理 / 800T 红晕。2026-11-28 机主放行。')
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
