"""给多核仿真挂上固件自己的调试输出：printf（0x536B8150）和带文件 / 行号的检查函数（0x536B93D0）。
只在仿真里读参数、拼字符串，不改固件。用法：from emu_log import attach_log; log = attach_log(machine)"""
import re
import struct

from unicorn import UC_HOOK_CODE
from unicorn import arm_const as A

PRINTF = 0x536B8150
CHECK = 0x536B93D0


def cstr(uc, a, n=200):
    try:
        b = bytes(uc.mem_read(a, n))
    except Exception:
        return f'<{a:#x}>'
    return b.split(b'\0')[0].decode('latin-1')


def fmt(uc, f, args):
    it = iter(args)
    out = []

    def sub(mt):
        spec = mt.group(0)
        if spec == '%%':
            return '%'
        conv = spec[-1]
        if conv in 'diuxXcp':
            v = next(it, 0)
        if conv == 's':
            return cstr(uc, next(it, 0))
        if conv in 'di':
            v = struct.unpack('<i', struct.pack('<I', v))[0]
            return str(v)
        if conv == 'u':
            return str(v)
        if conv in 'xXp':
            return format(v, 'x' if conv != 'X' else 'X')
        if conv == 'c':
            return chr(v & 0xFF)
        if conv in 'feg':
            next(it, 0)
            next(it, 0)
            return '<f>'
        return spec
    return re.sub(r'%[-+ #0]*\d*(?:\.\d+)?(?:hh|h|ll|l|z)?[diuxXcspfeg%]', sub, f)


def attach_log(m, limit=4000):
    log = []

    def on_printf(uc, addr, sz, cid):
        if len(log) >= limit:
            return
        sp = uc.reg_read(A.UC_ARM_REG_SP)
        args = [uc.reg_read(r) for r in (A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3)]
        args += list(struct.unpack('<12I', bytes(uc.mem_read(sp, 48))))
        log.append((m.n, cid, fmt(uc, cstr(uc, uc.reg_read(A.UC_ARM_REG_R0)), args).rstrip()))

    def on_check(uc, addr, sz, cid):
        if len(log) >= limit:
            return
        sp = uc.reg_read(A.UC_ARM_REG_SP)
        ok = uc.reg_read(A.UC_ARM_REG_R0)
        if ok:
            return
        what = cstr(uc, uc.reg_read(A.UC_ARM_REG_R1))
        file = cstr(uc, uc.reg_read(A.UC_ARM_REG_R2))
        line = uc.reg_read(A.UC_ARM_REG_R3)
        func = cstr(uc, struct.unpack('<I', bytes(uc.mem_read(sp, 4)))[0])
        log.append((m.n, cid, f'[检查失败] {file}:{line} {func}: {what}'))
    for c in m.cores:
        c.uc.hook_add(UC_HOOK_CODE, on_printf, c.id, begin=PRINTF, end=PRINTF)
        c.uc.hook_add(UC_HOOK_CODE, on_check, c.id, begin=CHECK, end=CHECK)
    return log
