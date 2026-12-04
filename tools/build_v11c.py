"""打 V11c（未放行，勿刷；V11b + 菜单开着不画遮幅、遮幅填充快速路径。原注：V11 + 真机反馈两处：录制中判断、遮幅半透明压黑。build_v11.py 仍打已放行的 V11）：V10 的底子 + V11 的改动（reports/v11-plan.md 第 19 节）。
  · 界面 src/v11c_film.s、出图 src/tex_fx11.c + tools/tex_model11.py（V10 的文件都不动，V10 能原样重打）；
  · 挂点和 V10 一样（V11 没有新挂点）；页面暂时还是 V10 的那套（质感页重排、PAGES.V11 还没做）。
产物：work/build/v11c_未放行_勿刷/fwdc243b.bin + manifest.json。
用法：.venv/bin/python -I tools/build_v11.py
"""
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
from awww_patches import patches as ui_patches, bl
from film_tables import build_patch
from film_order import FITTED8, ORDER10
from emu import RTOS
from make_film_icons import OUT8 as ICON_DIR
from pack_fw import pack, MAX_PKG
import build_tex

NAME = 'v11c_已放行'
AW_RAM, AW_RAM_LEN = 0x5503A080, 0x80          # 和 src/v11c_film.s 一致
RTOS_BASE = 0x53000000

# (地址, 原指令, 符号, 'b' / 'bl')
HOOKS = [
    (0x533AD3C0, 0xE5D0209E, 'vis_hook', 'b'),
    (0x5316F3B8, 0xE300313B, 'route_hook', 'b'),
    (0x535048E4, 0xE28110F8, 'jpeg_hook', 'bl'),
    (0x5316D0F0, 0xE1A0C00D, 'refresh_hook', 'b'),       # V10：界面控制器刷新入口（mov ip, sp）→ 取景时挂遮幅视图
]


def parts():
    """→ (界面 base, 界面代码, 界面符号, 出图补丁 dict, 出图信息)"""
    build_tex.generate(version=11)                      # 先把 tex_fx11.c 编成 tex_fx11.inc、重生成 tex_tables11.bin
    base, code, syms = build(LAB / 'src/v11c_film.s')
    assert 'tex_tune_wrap' not in syms and 'tex_need_df' not in syms   # V7 的质感出图挂点不要了
    assert 'tex_run' in syms and 'jpeg_tex' in syms and 'tex_tables' in syms and 'jpeg_diag' not in syms
    assert 'heal' in syms and 'route_check' not in syms and 'diag_offs' not in syms
    assert (syms['tex_tables'] & 15) == 0
    assert 'is_recording' in syms and 'mask_place' in syms and 'rec_state' in syms and 'rec_mark' in syms                  # V11 的改动在
    at0 = lambda sym, n: code[syms[sym] - base:syms[sym] - base + n]
    assert at0('tex_offs', 5) == bytes([0x55, 0x56, 0x61, 0x62, 0x57]) and at0('tex_levels', 5) == bytes([4, 4, 3, 8, 4])
    at = lambda sym, n: code[syms[sym] - base:syms[sym] - base + n]
    assert list(at('film_order', len(ORDER10))) == ORDER10, '界面里的胶片顺序和 film_order.ORDER10 不一致'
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
                  note='V11c：V11b + 菜单开着不画遮幅、填充快速路径；V11 + 录制中判断改用原厂录像状态、遮幅里半透明原厂像素压成不透明黑。未放行，勿刷。')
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
