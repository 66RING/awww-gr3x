"""把 src/*.s 汇编成一段纯代码（.text 原样字节），并给出符号地址。

用 Xcode 自带的 clang（-target armv7a-none-eabi）汇编，不链接；源码里只用 PC 相对寻址和文字池，
不允许有重定位（有就报错），所以 .text 字节可以原样放到 BASE。
用法：.venv/bin/python -I tools/build_awww.py [src/awww_view.s]
"""
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

LAB = Path(__file__).resolve().parents[1]


def read_elf(path):
    b = Path(path).read_bytes()
    assert b[:4] == b'\x7fELF' and b[4] == 1, '需要 32 位 ELF'
    shoff, = struct.unpack_from('<I', b, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    secs = []
    for i in range(shnum):
        secs.append(struct.unpack_from('<10I', b, shoff + i * shentsize))
    names = secs[shstrndx]

    def nm(off, tab):
        s = tab[4]
        e = b.index(b'\0', s + off)
        return b[s + off:e].decode()
    out = {nm(s[0], names): s for s in secs}
    return b, out, nm


def build(src=LAB / 'src/awww_view.s', base=None, defs=None):
    """base：换装载地址（改写源码里的 .equ BASE）；defs：{名字: 值}，在 .arm 之后插 .equ（源码里用 .ifdef 判断）。"""
    src = Path(src)
    text = src.read_text()
    pat = r'(\.equ\s+BASE,\s*)(0x[0-9A-Fa-f]+)'
    if base is not None:
        text = re.sub(pat, lambda m: m.group(1) + hex(base), text, count=1)
    base = int(re.search(pat, text).group(2), 16)
    if defs:
        text = text.replace('    .arm\n', '    .arm\n' + ''.join(f'    .equ {k}, {v}\n' for k, v in defs.items()), 1)
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / 'a.o'
        s2 = Path(td) / src.name
        s2.write_text(text)
        subprocess.run(['xcrun', 'clang', '-target', 'armv7a-none-eabi', '-Wa,-I' + str(src.parent), '-c', str(s2), '-o', str(obj)],
                       check=True)
        b, secs, nm = read_elf(obj)
    rel = [k for k in secs if k.startswith('.rel') and k != '.rel.text']
    assert not rel, f'有重定位 {rel}：源码里只能用 PC 相对寻址'
    t = secs['.text']
    code = bytearray(b[t[4]:t[4] + t[5]])
    sym, strtab = secs['.symtab'], secs['.strtab']
    text_idx = list(secs).index('.text')
    # 只允许一种重定位：段内 bl（R_ARM_CALL=28 / R_ARM_JUMP24=29）到 .text 里的符号，这里直接算好偏移
    if '.rel.text' in secs:
        r = secs['.rel.text']
        for k in range(r[5] // 8):
            off, info = struct.unpack_from('<II', b, r[4] + k * 8)
            typ, si = info & 0xFF, info >> 8
            _, value, _, _, _, shndx = struct.unpack_from('<IIIBBH', b, sym[4] + si * 16)
            assert typ in (28, 29) and shndx == text_idx, f'不支持的重定位 类型 {typ} 偏移 {off:#x}'
            ins, = struct.unpack_from('<I', code, off)
            delta = (value - off - 8) >> 2
            assert -(1 << 23) <= delta < (1 << 23)
            struct.pack_into('<I', code, off, (ins & 0xFF000000) | (delta & 0xFFFFFF))
    code = bytes(code)
    syms = {}
    for i in range(sym[5] // 16):
        name_off, value, size, info, other, shndx = struct.unpack_from('<IIIBBH', b, sym[4] + i * 16)
        if shndx == text_idx and name_off:
            n = nm(name_off, strtab)
            if not n.startswith('$'):
                syms[n] = base + value
    return base, code, syms


if __name__ == '__main__':
    base, code, syms = build(*sys.argv[1:])
    print(f'BASE {base:#x}  长度 {len(code)} 字节')
    for k, v in sorted(syms.items(), key=lambda x: x[1]):
        print(f'  {v:#x} {k}')
