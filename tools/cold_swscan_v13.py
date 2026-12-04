"""V13：开关扫描循环（0x5323B8E4..0x5323B920，V13 在 0x5323B918 的 bl 换成 sw_hook）在三种开机里跑没跑、跑了几次。
升级开机里它要是根本不跑，按住哪个键开机都走不到追加区。用法：.venv/bin/python -I tools/cold_swscan_v13.py <实验室目录>
输出 work/build/emu_coldboot_v13_swscan.txt"""
import sys
import time
sys.path.insert(0, sys.argv[1] + '/tools')
from unicorn import UC_HOOK_CODE
import emu_coldboot as CB

lab = sys.argv[1]
pkg = lab + '/work/build/v13_已放行/fwdc243b.bin'
stock = lab + '/firmware/original/v1.60/fwdc243b.bin'
LOOP0, LOOP1, SITE = 0x5323B8E4, 0x5323B920, 0x5323B918
hits = {}
Base = CB.Machine


class M(Base):
    def __init__(self, *a, **k):
        super().__init__(*a, **k)

        def h(uc, addr, sz, cid):
            key = 'site' if addr == SITE else 'loop'
            hits[key] = hits.get(key, 0) + 1
        for c in self.cores:
            c.uc.hook_add(UC_HOOK_CODE, h, c.cid if hasattr(c, 'cid') else 0, begin=LOOP0, end=LOOP1)


CB.Machine = M
out = open(lab + '/work/build/emu_coldboot_v13_swscan.txt', 'w')
for name, p, kw, steps in (('插卡升级开机（卡上放 V13 包）', pkg, dict(sd=True, **CB.UPDATE_BOOT), 40_000_000),
                           ('插卡普通开机（卡上放原厂包）', pkg, dict(sd=True, card_pkg=stock), 60_000_000),
                           ('不插卡', pkg, dict(sd=False), 60_000_000)):
    hits.clear()
    t = time.time()
    r = CB.run(p, steps, **kw)
    print(f'{name} | 扫描循环指令 {hits.get("loop", 0)} 次，0x5323B918（bl sw_hook）{hits.get("site", 0)} 次 | 追加区 {len(r["append_touched"])} 次 | 停因 {r["why"]} | {time.time() - t:.0f}s',
          file=out, flush=True)
print('完成', file=out, flush=True)
