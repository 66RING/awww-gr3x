#!/usr/bin/env python3
"""按 RTTI 类名列出虚表（只读）。用法：.venv/bin/python -I tools/vtables.py <05_RTOS.bin> 类名正则"""
import re, struct, sys
import numpy as np
R = 0x53000000
d = open(sys.argv[1], 'rb').read()
W = np.frombuffer(d[:len(d) // 4 * 4], dtype='<u4')
pat = re.compile(sys.argv[2])
for m in re.finditer(rb'(?<=\0)(\d{1,3})([A-Za-z_][A-Za-z0-9_]*)\0', d):
    ln, s = int(m.group(1)), m.group(2).decode()
    if len(s) != ln or not pat.fullmatch(s):
        continue
    na = R + m.start()
    for i in np.nonzero(W == na)[0]:
        ti = R + i * 4 - 4
        for j in np.nonzero(W == ti)[0]:
            if j == 0 or W[j - 1] not in (0,) and W[j - 1] < 0xFFFF0000:
                continue
            k, fs = j + 1, []
            while R <= W[k] < R + 0x107B540 and W[k] % 4 == 0:
                fs.append(int(W[k])); k += 1
            if len(fs) < 2:
                continue
            base = ''
            print(f'{s}  typeinfo {ti:#x}  vtable {R + (j + 1) * 4:#x}  ({len(fs)} 项)')
            for n, f in enumerate(fs):
                print(f'   +{n * 4:#05x} {f:#x}')
