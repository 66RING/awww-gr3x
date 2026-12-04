# V25：包换 V25（复制自 cold_v24.py）
# V23：包换 V23（复制自 cold_v22.py）
# V22：包换 V22（复制自 cold_v21.py）
# V20：包换 V20（复制自 cold_v19.py）
# V19：包换 V19（复制自 cold_v18.py）
import sys, time
sys.path.insert(0, sys.argv[1] + '/tools')
from emu_coldboot import run, UPDATE_BOOT
lab = sys.argv[1]
stock = lab + '/firmware/original/v1.60/fwdc243b.bin'
v2 = lab + '/work/build/v26_未放行_勿刷/fwdc243b.bin'
out = open(lab + '/work/build/emu_coldboot_v26.txt', 'w')
def P(*a):
    print(*a, file=out, flush=True)
scen = [('不插卡', dict(sd=False), 60_000_000, False),
        ('插卡普通开机（两边卡上都放原厂包）', dict(sd=True, card_pkg=stock), 60_000_000, False),
        ('插卡升级开机（卡上放各自的包）', dict(sd=True, **UPDATE_BOOT), 40_000_000, True)]
for name, kw, steps, own in scen:
    rs = []
    for p in (stock, v2):
        t = time.time()
        r = run(p, steps, **kw)
        rs.append(r)
        P(f'{name} | {p.split("/")[-2]} | 摘要 {r["digest"]} | 不同块 {r["unique_blocks"]} | 停因 {r["why"]} | 追加区 {r["append_touched"]} | {time.time()-t:.0f}s')
    a, b = rs
    P(f'{name}：逐块相同 {a["digest"] == b["digest"]}；串口相同 {a["uart"] == b["uart"]}；固件日志相同 {a["firmware_log"] == b["firmware_log"]}；追加区 {[r["append_touched"] for r in rs]}')
    if a['uart'] != b['uart']:
        import difflib
        P('  串口差异：' + ' / '.join(l for l in difflib.unified_diff(a['uart'].splitlines(), b['uart'].splitlines(), lineterm='', n=0) if l[:1] in '+-' and l[:3] not in ('+++', '---'))[:1500])
    P('  V18 日志末 8 行：', b['firmware_log'][-8:])
P('完成')
