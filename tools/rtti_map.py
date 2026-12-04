#!/usr/bin/env python3
"""从 RTOS 的 C++ RTTI 建立"函数地址 -> 类名"表（只读）。
用法：.venv/bin/python -I tools/rtti_map.py <05_RTOS.bin> <out.json>"""
import re, struct, sys, json, bisect
import numpy as np
R = 0x53000000
d = open(sys.argv[1], "rb").read()
n = len(d) // 4 * 4
W = np.frombuffer(d[:n], dtype="<u4")
# 1) RTTI 名字：形如 "22UserFwUpdateController"
names = {}
for m in re.finditer(rb"(?<=\0)(\d{1,3})([A-Za-z_][A-Za-z0-9_]*)\0", d):
    ln = int(m.group(1)); s = m.group(2)
    if len(s) == ln or (s.startswith(b"N") and len(s) > ln):
        names[R + m.start()] = s.decode()
# 2) typeinfo 对象：{vptr, name_ptr}
ti = {}
pos = {}
for a, nm in names.items():
    for i in np.nonzero(W == a)[0]:
        ti[R + i * 4 - 4] = nm
# 3) vtable：[offset_to_top][typeinfo][func...]
cls = {}
code_lo, code_hi = R, R + 0x107B540
for t, nm in ti.items():
    for i in np.nonzero(W == t)[0]:
        if i == 0 or W[i - 1] not in (0, 0xFFFFFFFF) and W[i - 1] < 0xFFFF0000: continue
        k = i + 1
        while k < len(W) and code_lo <= W[k] < code_hi and W[k] % 4 == 0:
            cls.setdefault(int(W[k]), set()).add(nm); k += 1
out = {hex(f): sorted(v) for f, v in cls.items()}
json.dump(dict(rtti_names=len(names), typeinfos=len(ti), funcs=len(out), map=out), open(sys.argv[2], "w"))
print("RTTI 名字", len(names), "typeinfo", len(ti), "虚函数", len(out))
