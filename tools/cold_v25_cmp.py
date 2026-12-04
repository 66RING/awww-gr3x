"""V23：包换 V23（复制自 cold_v22_cmp.py）。以下是 V22 那份的说明：V22：包换 V22（复制自 cold_v21_cmp.py）。以下是 V20 的说明：V20：包换 V20（复制自 cold_v19_cmp.py）。以下是 V19 的说明：V19：包换 V19（复制自 cold_v18_cmp.py）以下是 V18 的说明：V18 冷启动细比（第二版）：去掉时间戳后，比较原厂与 V18 的串口 / 固件日志
1) 行的多重集合是否相同；2) 每个模块（[DomainCo] 等标签）自己的行序是否相同（多任务交错顺序随指令数变化，不算差异）。"""
import re, sys, time
from collections import Counter, defaultdict
sys.path.insert(0, sys.argv[1] + '/tools')
from emu_coldboot import run
lab = sys.argv[1]
stock = lab + '/firmware/original/v1.60/fwdc243b.bin'
v9 = lab + '/work/build/v25_未放行_勿刷/fwdc243b.bin'
out = open(lab + '/work/build/emu_coldboot_v25_cmp.txt', 'w')
def P(*a):
    print(*a, file=out, flush=True); print(*a, flush=True)
strip = lambda s: re.sub(r'\[[A-Z]{2}\] [0-9A-Fa-f]{8} ', '', re.sub(r'\x1b\[[0-9;]*m', '', s)).strip()
tag = lambda l: (re.match(r'\[([^\]]+)\]', l) or re.match(r'(\S+)', l) or [None, ''])[1]
def per_tag(ls):
    d = defaultdict(list)
    for l in ls:
        d[tag(l)].append(l)
    return d
def cmp(a, b, what):
    ca, cb = Counter(a), Counter(b)
    ta, tb = per_tag(a), per_tag(b)
    bad = []
    for k in sorted(set(ta) | set(tb)):
        x, y = ta.get(k, []), tb.get(k, [])
        n = min(len(x), len(y))
        if x[:n] != y[:n]:
            i = next(i for i in range(n) if x[i] != y[i])
            bad.append(f'{k} 第 {i} 行：原厂 {x[i]!r} / V18 {y[i]!r}')
        elif len(x) != len(y):
            bad.append(f'{k} 行数 原厂 {len(x)} / V18 {len(y)}（较短的是较长的前缀）')
    return (f'{what}：行数 原厂 {len(a)} / V18 {len(b)}；多重集合相同 {ca == cb}；原厂多出 {sorted((ca - cb).elements())[:4]}；V18 多出 {sorted((cb - ca).elements())[:4]}；'
            f'各模块行序：{"全部一致" if not bad else "不一致 " + " | ".join(bad[:6])}')
for name, kw in (('不插卡', dict(sd=False)), ('插卡普通开机（两边卡上都放原厂包）', dict(sd=True, card_pkg=stock))):
    t = time.time()
    a = run(stock, 60_000_000, **kw); b = run(v9, 60_000_000, **kw)
    ua = [strip(l) for l in a['uart'].splitlines() if l.strip()]; ub = [strip(l) for l in b['uart'].splitlines() if l.strip()]
    P(f'{name} | 60M 步 | 追加区：原厂 {a["append_touched"] != []}，V18 {len(b["append_touched"])} 次 | {time.time()-t:.0f}s')
    P('  ' + cmp(ua, ub, '串口'))
    P('  ' + cmp(list(a['firmware_log']), list(b['firmware_log']), '固件日志'))
P('完成')
