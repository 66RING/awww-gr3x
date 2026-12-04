#!/usr/bin/env python3
"""给 RTOS 地址找上下文：所在函数里引用的源文件名或类名字符串（只读）。"""
import re, struct
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM
R = 0x53000000
md = Cs(CS_ARCH_ARM, CS_MODE_ARM)

class Rtos:
    def __init__(self, path):
        self.d = open(path, "rb").read()
    def u32(self, a):
        o = a - R
        return struct.unpack_from("<I", self.d, o)[0] if 0 <= o <= len(self.d) - 4 else None
    def cstr(self, a, mx=96):
        o = a - R
        if not (0 <= o < len(self.d)): return None
        e = self.d.find(b"\0", o, o + mx)
        if e <= o: return None
        s = self.d[o:e]
        return s.decode() if re.fullmatch(rb"[ -~]{4,}", s) else None
    def func_start(self, a, back=0x2000):
        for x in range(a, a - back, -4):
            w = self.u32(x)
            if w is not None and (w & 0xFFFF4000) == 0xE92D4000:  # push {...,lr}
                return x
        return None
    def strings_in(self, start, span=0x800):
        out = []
        for i in md.disasm(self.d[start - R:start - R + span], start):
            if i.mnemonic.startswith("ldr") and "[pc, #" in i.op_str:
                m = re.search(r"\[pc, #(-?0x[0-9a-f]+|-?\d+)\]", i.op_str)
                if m:
                    lit = self.u32(i.address + 8 + int(m.group(1), 0))
                    s = self.cstr(lit) if lit else None
                    if s: out.append(s)
            if i.mnemonic.startswith("pop") and "pc" in i.op_str and i.address > start + 0x40:
                break
        return out
    def context(self, a):
        f = self.func_start(a)
        if f is None: return None, []
        ss = self.strings_in(f)
        src = [s for s in ss if re.search(r"\.(cpp|c|h)$", s)]
        return f, (src or ss)[:4]
