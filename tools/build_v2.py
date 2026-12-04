"""打第二版上机包 V2：一卷胶片（Kodak Portra 400，胶片号 5）。src/v2_film.s（界面 + 选用 + 钩子）+ src/film_tone.s（出图，ONLY_FILM=5）。

追加区：0x540B5600 起是 V2 界面代码和两张卡；紧接着（对齐 0x40）是这一卷的出图代码和数据（tools/film_tables.py，不改取景图标）。
原厂改动：入口 0x53222838、三组写色调 0x5327B3A4/B3C4/B3E4、恢复设置 0x5327A0FC（tools/awww_patches.py，原指令逐条核对）；
出图 0x536DC280(+2 nop)、0x536DD45C、0x536E87C4、三张按色调表的 movw/movt（共 6 处）。ICONBIN 和其余 12 段不动。
产物：work/build/v2_已放行/fwdc243b.bin + manifest.json。2026-11-26 机主放行。
用法：.venv/bin/python -I tools/build_v2.py
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
from awww_patches import patches as ui_patches
from film_tables import build_patch
from emu import RTOS
from pack_fw import pack

NAME = 'v2_已放行'
FILM = 5


def parts():
    """→ (界面 base, 界面代码, 界面符号, 出图补丁 dict, 出图信息)"""
    base, code, syms = build(LAB / 'src/v2_film.s')
    fbase = (base + len(code) + 0x3F) & ~0x3F
    fp, finfo = build_patch(films=[FILM], base=fbase, icons=False)
    return base, code, syms, fp, finfo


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
    m, img = pack(NAME, pt, (base, blob), note='V2：一卷胶片 Portra 400；Fn 胶片卡（SD 卡有 AWWW\\TEST.ON 才接管），OK 选用 / 取消，DISP 返回')
    print(json.dumps({k: m[k] for k in ('sha256', 'bytes', 'checks', 'decoded_matches_plan', 'frames', 'sections_byte_identical_to_stock',
                                        'rtos_prefix_identical_except_patches', 'header_identical_to_stock')}, ensure_ascii=False, indent=1))
    print('追加', m['rtos']['appended'], '字节；改动', len(pt), '处：', ', '.join(sorted(m['rtos']['patches'])))
    ok = all(m['checks'].values()) and m['decoded_matches_plan'] and m['rtos_prefix_identical_except_patches']
    ok &= len(m['sections_byte_identical_to_stock']) == 12 and m['header_identical_to_stock']
    print('打包检查全部通过' if ok else '打包检查有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
