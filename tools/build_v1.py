"""打第一版上机包 V1：Fn 显示测试卡（src/v1_test.s），开关文件 C:\\AWWW\\TEST.ON。

原厂改动：0x53222838 一条指令（bl 0x5320C844 → bl awww_on_action，先核对原指令）；RTOS 末尾追加 V1 代码。
产物：work/build/v1_已放行/fwdc243b.bin + manifest.json。2026-11-26 机主放行（依据见 reports/刷机执行流程-GR3X.md）。
用法：.venv/bin/python -I tools/build_v1.py
"""
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
from emu_entry import bl, CALL_SITE
from pack_fw import pack, RTOS_LOAD

NAME = 'v1_已放行'


def main():
    base, code, syms = build(LAB / 'src/v1_test.s')
    rtos = (LAB / 'work/v1.60/sections/05_RTOS.bin').read_bytes()
    stock_ins = rtos[CALL_SITE - RTOS_LOAD:CALL_SITE - RTOS_LOAD + 4]
    assert stock_ins == bl(CALL_SITE, 0x5320C844), f'原指令不对：{stock_ins.hex()}'
    patches = {CALL_SITE: bl(CALL_SITE, syms['awww_on_action'])}
    m, img = pack(NAME, patches, (base, code), note='V1：Fn 显示固件里的测试卡，DISP 返回；SD 卡有 AWWW\\TEST.ON 才生效')
    print(json.dumps(m, ensure_ascii=False, indent=1))
    ok = all(m['checks'].values()) and m['decoded_matches_plan'] and m['rtos_prefix_identical_except_patches']
    ok &= len(m['sections_byte_identical_to_stock']) == 12 and m['header_identical_to_stock']
    print('打包检查全部通过' if ok else '打包检查有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
