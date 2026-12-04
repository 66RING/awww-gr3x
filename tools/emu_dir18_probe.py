"""V18（2026-12-01，机主真机：关机图设不了、放进去看不到；卡是 exFAT）：emu_dir12_probe 复制来，目录项缓冲 0x400（先填 0xAA 看写到哪）、
加根目录和长名路径，--exfat 用 exFAT 卡（emu_sdslot.build_card_exfat）。以下是 V12 的说明：探针（V12 关机画面改版，reports/v11-plan.md 22.11）：原厂列目录函数怎么用。
冷启动（V11c 已放行包，只用来开机；调的全是原厂函数），卡上放 AWWW_SHUTDOWN\\ 里几种文件，插入调用：
  FS_opendir 0x5383F6D8(路径, 出参) / FS_readdir 0x5383F758(句柄, 0x330 字节项) / FS_closedir 0x5383F7B4(句柄)
记下返回值、出参、每一项的原始字节，看名字 / 属性 / 大小在哪。
用法：.venv/bin/python -I tools/emu_dir12_probe.py   输出 work/build/emu_dir12_probe.txt
"""
import struct
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from emu_coldcall import run_calls
from unicorn import UC_HOOK_CODE

PKG = LAB / 'work/build/v17_已放行/fwdc243b.bin'
EXFAT = '--exfat' in sys.argv
OUT = LAB / ('work/build/emu_dir18_probe_exfat.txt' if '--exfat' in sys.argv else 'work/build/emu_dir18_probe.txt')
OPENDIR, READDIR, CLOSEDIR = 0x5383F6D8, 0x5383F758, 0x5383F7B4
RES_GET, FS_OBJ, NEW = 0x53627BDC, 0x53596ACC, 0x536AF2A8
ENT = 0x330
PATHS = ['C:\\', 'C:\\AWWW_S~1', 'C:\\AWWW_SHUTDOWN', 'C:\\AWWW_SHUTDOWN\\', 'C:\\AWWW']

CARD = {
    'AWWW_SHUTDOWN\\R0001234.JPG': b'\xff\xd8' + b'A' * 3000,
    'AWWW_SHUTDOWN\\Holiday photo 2024.jpg': b'\xff\xd8' + b'B' * 70000,
    'AWWW_SHUTDOWN\\b.jpg': b'\xff\xd8' + b'C' * 10,
    'AWWW_SHUTDOWN\\note.txt': b'hello',
    'AWWW_SHUTDOWN\\sub\\x.jpg': b'\xff\xd8',
    'AWWW_SHUTDOWN\\IMG_20240101_123456789.jpeg': b'\xff\xd8' + b'D' * 500,
    'AWWW\\A01A.AWP': b'P' * 64,
}


def main():
    if EXFAT:
        import emu_coldboot
        from emu_sdslot import build_card_exfat
        emu_coldboot.build_card = build_card_exfat
    lines = []
    say = lambda *a: (lines.append(' '.join(str(x) for x in a)), print(*a, flush=True))
    st = {}

    def plan(ctx):
        r = yield (RES_GET, [], [])
        res = ctx.u32(r + 4) if r else 0
        fs = ctx.u32(res + 0x38) if res else 0
        vt = ctx.u32(fs) if fs else 0
        fs2 = yield (FS_OBJ, [], [])
        st['objs'] = dict(res=hex(res), fs=hex(fs), vt=hex(vt), fs2=hex(fs2), vt2=hex(ctx.u32(fs2)) if fs2 else None,
                          m50=hex(ctx.u32(vt + 0x50)), m74=hex(ctx.u32(vt + 0x74)), m78=hex(ctx.u32(vt + 0x78)), m7c=hex(ctx.u32(vt + 0x7C)))
        print(st['objs'], flush=True)
        uc = ctx.m.cores[0].uc
        def wr(a, b):
            uc.mem_write(a, bytes(b))
        def alloc(n):
            a = yield (NEW, [n], [])
            wr(a, bytes(n))
            return a
        m8 = ctx.u32(fs + 8)
        nd = ctx.u32(m8 + 0x20); tb = ctx.u32(m8 + 0x14)
        drv = [(k, chr(ctx.mem(tb + 0x18 * k + 4, 1)[0] or 63), ctx.mem(tb + 0x18 * k, 0x18).hex()) for k in range(min(nd, 8))]
        print('drives', hex(m8), nd, drv, flush=True)
        st['drives'] = drv
        scr = ctx.put(bytes(8), 8)
        wtest = yield (NEW, [64], [])
        print('new ->', hex(wtest), flush=True)
        for path in PATHS:
            pa = yield from alloc(64); wr(pa, path.encode() + b'\0')
            out = yield from alloc(16)
            err = yield from alloc(16)
            print('opendir', path, hex(pa), hex(out), hex(err), flush=True)
            r = yield (ctx.u32(vt + 0x74), [fs, pa, out, err], [])
            h = ctx.u32(out)
            rec = dict(open=hex(r & 0xFFFFFFFF), out=ctx.mem(out, 16).hex(), err=hex(ctx.u32(err)), ents=[])
            print('  ->', rec, flush=True)
            if r != 0:
                e = yield from alloc(0x400)
                er = yield from alloc(16)
                for k in range(14):
                    wr(e, b'\xAA' * 0x400)
                    rr = yield (ctx.u32(vt + 0x78), [fs, h, e, er], [])
                    raw = ctx.mem(e, 0x400)
                    rec['ents'].append((hex(rr & 0xFFFFFFFF), hex(ctx.u32(er)), raw))
                    print('  readdir', hex(rr & 0xFFFFFFFF), hex(ctx.u32(er)), raw[:48], flush=True)
                    if rr == 0:
                        break
                rec['close'] = hex((yield (ctx.u32(vt + 0x7C), [fs, h, 0], [])) & 0xFFFFFFFF)
            st[path] = rec

    t0 = time.time()
    seen = {}

    def extra(m):                     # 同 emu_coldcopy_v12：看到原厂取景刷新再过 100 万块，第一次路由调用时插入（开机后界面闲下来就不路由了）
        def on_refresh(uc, a, sz, c):
            seen.setdefault('at', m.n)
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_CODE, on_refresh, c, begin=0x5316D0F0, end=0x5316D0F0)
    r = run_calls(PKG, plan, 400_000_000,
                  after_blocks=lambda m: 'at' in seen and m.n > seen['at'] + 1_000_000, extra_setup=extra, card_files=CARD, sd=True)
    say('包', PKG.relative_to(LAB), '；耗时', round(time.time() - t0), '秒；块数', r['blocks'], r['why'])
    say('插入调用', {k: v for k, v in r['calls'].items() if k != 'log'})
    for path, rec in st.items():
        if path in ('objs', 'drives'):
            say('objs', rec)
            continue
        say(path, 'open', rec['open'], 'out', rec['out'], 'err', rec['err'], 'close', rec.get('close'))
        for rr, er, raw in rec['ents']:
            last = max((i for i in range(len(raw)) if raw[i] != 0xAA), default=-1)
            txt = ''.join(chr(b) if 32 <= b < 127 else '.' for b in raw[:last + 1])
            say('   ', rr, er, '写到', hex(last + 1), raw[:0x30].hex(), '|', txt.replace('.' * 8, '…'))
    OUT.write_text('\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
