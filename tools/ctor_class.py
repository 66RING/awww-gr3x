"""猜构造函数属于哪个类：找函数里 movw/movt 出的虚表地址，用虚表里的函数查 rtti_funcs.json。"""
import json, struct, sys
import capstone
B = 0x53000000
d = open(sys.argv[1], 'rb').read()
mp = json.load(open(sys.argv[2]))['map']
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
for a in [int(x, 16) for x in sys.argv[3:]]:
    regs, cands = {}, []
    for i in md.disasm(d[a - B:a - B + 0x200], a):
        if i.mnemonic == 'movw':
            r, v = i.op_str.split(', #'); regs[r] = int(v, 0)
        elif i.mnemonic == 'movt':
            r, v = i.op_str.split(', #'); regs[r] = (regs.get(r, 0) & 0xFFFF) | (int(v, 0) << 16)
            cands.append(regs[r])
        if i.mnemonic in ('pop', 'ldm') and 'pc' in i.op_str:
            break
    best = None
    for v in cands:
        if not (B <= v < B + len(d) - 64):
            continue
        sets = [set(mp.get(hex(struct.unpack_from('<I', d, v - B + 4 * k)[0]), [])) for k in range(8)]
        sets = [s for s in sets if s]
        if len(sets) >= 3:
            inter = set.intersection(*sets)
            if inter and (best is None or len(inter) < len(best[1])):
                best = (hex(v), sorted(inter))
    print(hex(a), best)
