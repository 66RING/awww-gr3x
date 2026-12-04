"""卡上脚本（C:\\script\\startup.ttl）仿真探针。只在内存里跑：不碰相机、不碰真 SD 卡。
用法：.venv/bin/python -I tools/emu_ttl_probe.py <固件包> <步数> "<脚本文件路径，或脚本内容（\\r\\n 换行）>" <触发 tick> [<读回文件存放 .pkl>]
例：  .venv/bin/python -I tools/emu_ttl_probe.py firmware/original/v1.60/fwdc243b.bin 140000000 "sendln 'med_dump E'\\r\\n" 1799 /tmp/x.pkl

做法：冷启动仿真（emu_coldboot，插卡），卡上多放一个 script\\startup.ttl。
  真机上找脚本要过一道门（0x53821690）：卡在位 且 机身持久开关 EnableScript == 0x5AA5A55A，才发 0xA2C08103，
  由 SystemControl::HandleLocalSystem（0x538379FC）分支 2 去找 dbgparam.ttl / startup.ttl 并交给 shell 执行。
  出厂默认设置下这道门不开（仿真正常开机从没发过 0xA2C08103）。探针在 HandleLocalSystem 第一次走到出口（0x53837A98、
  tick >= 触发 tick）时，把它改走分支 2 的代码（0x53837A74），也就是假设 EnableScript 已打开，其他全是原厂代码。
脚本解释器：Tera Term 宏语言的移植（关键字表 0x54073B98 起；sendln = 0x4E → 0x538C06AC，把字符串交给 shell 命令行）。
shell 命令名见 SHELLCMD 段：med_dump <盘符>（0x53029C88）把整盘按扇区写成 C:\\dump_<盘符>.bin。
跑完从模拟卡上的 FAT32 读回文件，并和仿真 eMMC 上该盘的扇区比对。
"""
import sys, re, struct, json
sys.path.insert(0, 'tools')
import emu_coldboot as E
from unicorn import UC_HOOK_CODE, arm_const as A

from pathlib import Path
ttl = (Path(sys.argv[3]).read_bytes() if Path(sys.argv[3]).is_file() else sys.argv[3].encode().decode('unicode_escape').encode('latin-1')) if len(sys.argv) > 3 else b"sendln 'med_dump E'\r\n"
T = int(sys.argv[4]) if len(sys.argv) > 4 else 5400
orig = E.build_card
E.build_card = lambda files: orig(dict(files, **{'script\\startup.ttl': ttl}))
P = {0x538379fc: 'HandleLocalSystem', 0x538331ec: 'check dbgparam', 0x538330bc: 'check startup', 0x53833120: 'run startup',
     0x536bbe98: 'shell exec file', 0x536bbeec: 'exec gate passed', 0x538bc6ac: 'interp run', 0x538c06ac: 'sendln',
     0x538bcf4c: 'execcmnd', 0x53029c88: 'med_dump', 0x5362eb24: 'file create/write', 0x5362dd78: 'file append',
     0x53029e00: 'med_dump NG path', 0x53029fb4: 'med_dump OK path', 0x53029f90: 'med_dump early fail'}
hits = []; done = [False]; sdlog = []
import emu_sdslot
_oc = emu_sdslot.SdCard.command
def setup(m):
    def cmd(self, idx, arg):
        res = _oc(self, idx, arg)
        if m.ticks > 13700 and len(sdlog) < 3000: sdlog.append((m.ticks, ('A' if self.app else '') + str(idx), hex(arg), self.state, None if res[0] is None else 'ok', res[2]))
        return res
    emu_sdslot.SdCard.command = cmd
    for c in m.cores:
        def rng(uc, a, s, k):
            hits.append(('RANGE ' + k, m.ticks, uc.reg_read(A.UC_ARM_REG_R0)))
        c.uc.hook_add(UC_HOOK_CODE, rng, 'start', begin=0x53029d64, end=0x53029d64)
        c.uc.hook_add(UC_HOOK_CODE, rng, 'count', begin=0x53029d78, end=0x53029d78)
    for c in m.cores:
        for p, n in P.items():
            def h(uc, a, s, k, c=c):
                if len(hits) < 400:
                    hits.append((k, c.id, m.ticks, hex(uc.reg_read(A.UC_ARM_REG_R0)), hex(uc.reg_read(A.UC_ARM_REG_R1)), hex(uc.reg_read(A.UC_ARM_REG_LR)), hex(m.u32(uc.reg_read(A.UC_ARM_REG_R1))) if k=='HandleLocalSystem' else ''))
            c.uc.hook_add(UC_HOOK_CODE, h, n, begin=p, end=p)
        def redirect(uc, a, s, c):
            if not done[0] and m.ticks >= T:
                done[0] = True
                r5 = uc.reg_read(A.UC_ARM_REG_R5)
                uc.reg_write(A.UC_ARM_REG_R0, m.u32(r5 + 0x34))
                uc.reg_write(A.UC_ARM_REG_PC, 0x53837a74)
                hits.append(('REDIRECT', c.id, m.ticks, hex(r5)))
                uc.emu_stop()
        c.uc.hook_add(UC_HOOK_CODE, redirect, c, begin=0x53837a98, end=0x53837a98)
r = E.run(sys.argv[1], int(sys.argv[2]), setup=setup)
for h in hits: print(h)
t = re.sub(r'\x1b\[[0-9;]*m', '', r['uart'])
for l in t.splitlines():
    if re.search(r'script|Script|dump|med_|restore|running|error', l): print('UART', l[:200])
for l in r['firmware_log']:
    if re.search(r'script|Script|dump|med_|running|error', l): print('LOG', l[:200])
print('SDLOG', len(sdlog))
for x in [y for y in sdlog if y[1] in ('A22','24','25','0')][:30]: print('SD', x)
print('why', r['why'], 'ticks?', r['_m'].ticks)
# 读回卡上 FAT32 根目录
card = r['_sd']; P0 = 8192
bs = card.read(P0)
bps, spc, rsv, nf = struct.unpack_from('<HBHB', bs, 11); fsz = struct.unpack_from('<I', bs, 36)[0]; root = struct.unpack_from('<I', bs, 44)[0]
data0 = P0 + rsv + nf * fsz
def fat(cl): return struct.unpack_from('<I', card.read(P0 + rsv + cl * 4 // 512), cl * 4 % 512)[0] & 0x0FFFFFFF
def chain(cl):
    out = []
    while 2 <= cl < 0x0FFFFFF8 and len(out) < 1 << 20: out.append(cl); cl = fat(cl)
    return out
def readdir(cl):
    d = b''.join(card.read(data0 + (c - 2) * spc, spc) for c in chain(cl))
    for i in range(0, len(d), 32):
        e = d[i:i + 32]
        if e[0] == 0: break
        if e[0] == 0xE5 or e[11] == 0x0F: continue
        yield e[:11].decode('latin-1'), e[11], (struct.unpack_from('<H', e, 20)[0] << 16) | struct.unpack_from('<H', e, 26)[0], struct.unpack_from('<I', e, 28)[0]
files = {}
for name, attr, cl, size in readdir(root):
    print('CARD', name, hex(attr), size)
    if not attr & 0x10:
        files[name] = b''.join(card.read(data0 + (c - 2) * spc, spc) for c in chain(cl))[:size]
rg = {h[0][6:]: h[2] for h in hits if str(h[0]).startswith('RANGE')}
if rg and 'DUMP_E  BIN' in files:
    exp = r['_card'].read(rg['start'], rg['count'])
    got = files['DUMP_E  BIN']
    import hashlib
    pristine = E.build(sys.argv[1])[0].read(rg['start'], rg['count'])
    dif = lambda a: [i // 512 for i in range(0, len(got), 512) if got[i:i + 512] != a[i:i + 512]]
    print('盘起始扇区', hex(rg['start']), '扇区数', rg['count'], '导出字节', len(got), 'sha256', hashlib.sha256(got).hexdigest()[:16])
    print('和开机前的 eMMC 映像不同的扇区（相机开机自己写的）：', dif(pristine)[:20])
    print('和仿真结束时的 eMMC 不同的扇区（导出之后相机又写的）：', dif(exp)[:20])
import pickle
pickle.dump(dict(files=files, layout=None), open(sys.argv[5] if len(sys.argv) > 5 else '/dev/null', 'wb'))
