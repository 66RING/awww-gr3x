"""找 movw/movt 方式引用某个地址的指令。用法：xref.py RTOS.bin 0xADDR [...]"""
import struct, sys
B = 0x53000000
d = open(sys.argv[1], 'rb').read()
words = struct.unpack_from(f'<{len(d)//4}I', d)
def movw(w): return (w & 0x0FF00000) == 0x03000000 and (w >> 28) != 0xF
def imm(w): return ((w >> 4) & 0xF000) | (w & 0xFFF)
for t in [int(a, 16) for a in sys.argv[2:]]:
    lo, hi = t & 0xFFFF, t >> 16
    hits = []
    for i, w in enumerate(words):
        if movw(w) and imm(w) == lo:
            rd = (w >> 12) & 0xF
            for j in range(i + 1, min(i + 12, len(words))):
                v = words[j]
                if (v & 0x0FF00000) == 0x03400000 and ((v >> 12) & 0xF) == rd and imm(v) == hi:
                    hits.append(hex(B + 4 * i)); break
    print(hex(t), hits)
