#!/usr/bin/env python3
"""函数摘要：前若干条指令、movw/movt 与文字池引用到的字符串、调用目标（只读）。
用法：.venv/bin/python -I tools/fsum.py <05_RTOS.bin> <addr> [条数]"""
import sys, re, struct
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM
R = 0x53000000; LMA, VMA = 0x5407B540, 0x55000000
d = open(sys.argv[1], "rb").read()
md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
def u32(a):
    o = a - VMA + LMA - R if a >= VMA else a - R
    return struct.unpack_from("<I", d, o)[0] if 0 <= o <= len(d) - 4 else None
def cstr(a):
    o = a - VMA + LMA - R if a >= VMA else a - R
    if not 0 <= o < len(d): return None
    e = d.find(b"\0", o, o + 120)
    s = d[o:e] if e > o else b""
    return s.decode() if re.fullmatch(rb"[ -~]{3,}", s) else None
def summary(addr, n=60, show=True):
    regs = {}; strs = []; calls = []
    for k, i in enumerate(md.disasm(d[addr - R:addr - R + n * 4], addr)):
        txt = f"{i.address:#x}: {i.mnemonic} {i.op_str}"
        m = re.match(r"(r\d+|ip|lr), #(0x[0-9a-f]+|\d+)$", i.op_str)
        if i.mnemonic == "movw" and m: regs[m.group(1)] = int(m.group(2), 0)
        elif i.mnemonic == "movt" and m and m.group(1) in regs:
            v = regs[m.group(1)] | (int(m.group(2), 0) << 16); s = cstr(v)
            if s: strs.append(s); txt += f'   ; "{s}"'
            else: txt += f"   ; {v:#x}"
        if i.mnemonic.startswith("ldr") and "[pc, #" in i.op_str:
            mm = re.search(r"\[pc, #(-?0x[0-9a-f]+|-?\d+)\]", i.op_str)
            v = u32(i.address + 8 + int(mm.group(1), 0)); s = cstr(v) if v else None
            if s: strs.append(s); txt += f'   ; "{s}"'
        if i.mnemonic in ("bl", "blx", "b") and i.op_str.startswith("#"): calls.append(i.op_str[1:])
        if show: print(txt)
    return strs, calls
if __name__ == "__main__":
    summary(int(sys.argv[2], 16), int(sys.argv[3]) if len(sys.argv) > 3 else 60)
