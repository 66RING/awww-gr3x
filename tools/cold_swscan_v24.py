"""V23：包换 V23（复制自 cold_swscan_v22.py）。以下是 V22 那份的说明：V22：包换 V22（复制自 cold_swscan_v21.py）。以下是 V20 的说明：V20：包换 V20（复制自 cold_swscan_v19.py）。以下是 V19 的说明：V19：包换 V19（复制自 cold_swscan_v18.py）以下是 V18 的说明：V16：另数 S1/S2 GetMessage（原厂 0x536A7604，V18 经 s2_msg 调到）和开关变了发消息 0x536A4C28 在三种开机里被调了几次（升级开机里不按键应为 0）。以下是 V15 的说明：V15：另数快门底层判断 0x536A7074（入口 = b s12_chk）在三种开机里被调了几次（升级开机里不按快门应为 0）。以下是 V14 的说明：V14（按键过滤挂在 OnOperationSwitchMessage 入口 0x5323B688）：入口在三种开机里被调了几次。以下是 V13 的说明：V13：开关扫描循环（0x5323B8E4..0x5323B920，V13 在 0x5323B918 的 bl 换成 sw_hook）在三种开机里跑没跑、跑了几次。
升级开机里它要是根本不跑，按住哪个键开机都走不到追加区。用法：.venv/bin/python -I tools/cold_swscan_v13.py <实验室目录>
输出 work/build/emu_coldboot_v24_swscan.txt"""
import sys
import time
sys.path.insert(0, sys.argv[1] + '/tools')
from unicorn import UC_HOOK_CODE
import emu_coldboot as CB

lab = sys.argv[1]
pkg = lab + '/work/build/v24_未放行_勿刷/fwdc243b.bin'
stock = lab + '/firmware/original/v1.60/fwdc243b.bin'
LOOP0, LOOP1, SITE, ENTRY = 0x5323B8E4, 0x5323B920, 0x5323B918, 0x5323B688
S12 = 0x536A7604
CHG = 0x536A4C28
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

        def he(uc, addr, sz, cid):
            hits['entry'] = hits.get('entry', 0) + 1
        for c in self.cores:
            c.uc.hook_add(UC_HOOK_CODE, he, 0, begin=ENTRY, end=ENTRY)

        def hs(uc, addr, sz, cid):
            hits['s12'] = hits.get('s12', 0) + 1
        for c in self.cores:
            c.uc.hook_add(UC_HOOK_CODE, hs, 0, begin=S12, end=S12)

        def hc(uc, addr, sz, cid):
            hits['chg'] = hits.get('chg', 0) + 1
        for c in self.cores:
            c.uc.hook_add(UC_HOOK_CODE, hc, 0, begin=CHG, end=CHG)


CB.Machine = M
out = open(lab + '/work/build/emu_coldboot_v24_swscan.txt', 'w')
for name, p, kw, steps in (('插卡升级开机（卡上放 V18 包）', pkg, dict(sd=True, **CB.UPDATE_BOOT), 40_000_000),
                           ('插卡普通开机（卡上放原厂包）', pkg, dict(sd=True, card_pkg=stock), 60_000_000),
                           ('不插卡', pkg, dict(sd=False), 60_000_000)):
    hits.clear()
    t = time.time()
    r = CB.run(p, steps, **kw)
    print(f'{name} | 扫描循环指令 {hits.get("loop", 0)} 次，0x5323B918 {hits.get("site", 0)} 次，入口 0x5323B688（b sw_hook）{hits.get("entry", 0)} 次，开关变了发消息 0x536A4C28 {hits.get("chg", 0)} 次、其中 S1/S2 GetMessage 0x536A7604（经 s2_msg）{hits.get("s12", 0)} 次 | 追加区 {len(r["append_touched"])} 次 | 停因 {r["why"]} | {time.time() - t:.0f}s',
          file=out, flush=True)
print('完成', file=out, flush=True)
