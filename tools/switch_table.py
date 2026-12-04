"""解出 SwitchModel 构造时登记的按键表：每次调用 0x5323C5E0(this, AppEvent编号, 硬件码, ?, [sp]=?, [sp+4]=名字)。"""
import struct, sys, json
import capstone
B = 0x53000000
d = open(sys.argv[1], 'rb').read()
REG = 0x5323C5E0
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
def cstr(a):
    if not (B <= a < B + len(d)): return None
    o = a - B; e = d.index(b'\0', o); return d[o:e].decode('latin1')
regs, stack, rows = {}, {}, []
start = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x5323C6A0
for i in md.disasm(d[start - B:start - B + 0x1400], start):
    m, o = i.mnemonic, i.op_str
    if m == 'movw':
        r, v = o.split(', #'); regs[r] = int(v, 0)
    elif m == 'movt':
        r, v = o.split(', #'); regs[r] = (regs.get(r, 0) & 0xFFFF) | (int(v, 0) << 16)
    elif m == 'mov' and ', #' in o:
        r, v = o.split(', #'); regs[r] = int(v, 0)
    elif m == 'str' and '[sp' in o:
        r = o.split(',')[0]; off = o.split('#')[1].rstrip(']') if '#' in o else '0'
        stack[int(off, 0)] = regs.get(r)
    elif m == 'bl' and int(o.lstrip('#'), 16) == REG:
        rows.append(dict(app=regs.get('r1'), hw=hex(regs.get('r2', 0)), name=cstr(stack.get(4) or 0)))
    elif m in ('pop', 'ldm') and 'pc' in o:
        break
json.dump(rows, sys.stdout, ensure_ascii=False, indent=0)
