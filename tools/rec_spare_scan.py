"""找用户设置主记录（0xB28 字节，前 0xB26 字节开关机原样存取）里原厂从不读写的字节（编译器补的对齐空位）。

做法：原厂读档字段修正 0x53246DF8(对象, 记录, 0)（连同它尾调的 0x532419CC / 0x5324075C，真跑不打桩）、
原厂恢复设置 0x5326CC40，在记录全 0、全 0xFF、随机三种内容下各跑一遍，挂内存读写钩子记下碰过记录的每个字节。
一次都没碰过、而且落在"字段值后面的对齐位"上的字节 = 候选空位。
用法：.venv/bin/python -I tools/rec_spare_scan.py
"""
import sys
from pathlib import Path

import numpy as np
from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu

USERDATA = 0x55063F30
GUARD = 0x55063ED0
FIXUP = 0x53246DF8
RESET_SHOOT = 0x5326CC40
REC = 0xB28
SAVE_LEN = 0xB26


def run(fill, which):
    e = Emu(verbose=False)
    e.w32(GUARD, e.u32(GUARD) | 1)
    recs = []
    for k in range(9):
        r = e.alloc(REC)
        e.uc.mem_write(r, fill)
        e.w32(USERDATA + 4 + 4 * k, r)
        recs.append(r)
    touched = np.zeros(REC, bool)
    lo = min(recs)
    hi = max(recs) + REC

    def hook(uc, access, addr, size, value, _):
        if lo <= addr < hi:
            for r in recs:
                if r <= addr < r + REC:
                    touched[addr - r: min(addr - r + size, REC)] = True

    e.uc.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, hook)
    try:
        if which == 'fixup':
            for k in range(8):
                e.call(FIXUP, USERDATA, recs[k], k, limit=3_000_000)
        else:
            e.call(RESET_SHOOT, USERDATA, limit=8_000_000)
        how = '真跑完'
    except RuntimeError as ex:
        how = f'中途停（{str(ex)[:50]}）'
    return touched, how


def main():
    rng = np.random.default_rng(1)
    fills = {'全0': bytes(REC), '全FF': b'\xff' * REC, '随机': rng.integers(0, 256, REC, dtype=np.uint8).tobytes()}
    total = np.zeros(REC, bool)
    for which in ('fixup', 'reset'):
        for name, f in fills.items():
            t, how = run(f, which)
            print(f'{which} {name}: 碰过 {int(t.sum())} 字节，{how}')
            total |= t
    free = [i for i in range(SAVE_LEN) if not total[i]]
    # 按连续段列出
    runs, s = [], None
    for i in free + [None]:
        if s is None:
            s = p = i
        elif i == p + 1:
            p = i
        else:
            runs.append((s, p))
            s = p = i
    print(f'从没碰过的字节 {len(free)} 个（存档范围 0..{SAVE_LEN - 1:#x}）：')
    print(' '.join(f'{a:#x}' + (f'-{b:#x}' if b != a else '') for a, b in runs[:80]))
    return free


if __name__ == '__main__':
    main()
