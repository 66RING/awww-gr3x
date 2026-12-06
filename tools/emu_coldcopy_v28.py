# -*- coding: utf-8 -*-
"""V28：包换 V28（复制自 emu_coldcopy_v28.py）。以下是 V25 的说明：V25：包换 V25（复制自 emu_coldcopy_v28.py）。以下是 V24 的说明：V24：包换 V24（复制自 emu_coldcopy_v28.py）。以下是 V23 的说明：V23：包换 V23（复制自 emu_coldcopy_v22.py）。以下是 V22 那份的说明：V22：包换 V22，页面照 V19。以下是 V21 的说明：V21：包换 V21，页面照 V19。以下是 V20 的说明：V20：包换 V20，页面照 V19（work/awww_card_v19，PAGES.V19）。以下是 V19 的说明：V19：页面 work/awww_card_v19（PAGES.V19），包换 V19。以下是 V18 的说明：V18：页面 128 张（work/awww_card_v19，PAGES.V19），包换成 V18。以下是 V15 的说明：V15：同 V14（页面不变，卡上 work/awww_card_v13），包换成 V15。以下是 V14 的说明：V14：同 V13，包换成 V14。以下是 V13 的说明：V13：125 张（+ 装卷确认 4 张）+ PAGES.V13。以下是 V12 定稿的说明：V12 定稿（reports/v11-plan.md 22.11）：121 张 + 52 个卷盒 + PAGES.V12；关机图改成卡上 AWWW_SHUTDOWN\\ 文件夹（原厂 FAT 库真跑）——
拷完显示菜单时对账导入：本机样张（大文件，读开头抠内嵌预览）+ 一张 720x480 baseline（长文件名，短名 MYPICT~1.JPG）；
机内 GB.IDX / GB01–02.JPG / .THM 和电脑参考（make_goodbye12、jd12_ref）逐字节相同；ADJ 到关机页、→→→ 选样张、OK 配置 → GOODBYE.JPG = 样张预览；
关菜单后调原厂关机画图，原厂拿到我们的 I: 路径。--no-gb：卡上没有文件夹 → 机内没有 GB.IDX / GOODBYE.JPG，关机画图用原厂路径。
以下是改版前的说明：V12 版：104 张 + PAGES.V12；另测关机图（reports/v11-plan.md 22.5）——
卡上 AWWW\\SHUTDOWN.JPG（本机拍的样张）拷贝时抠出内嵌 720x480 预览写进 I:\\AWWW\\GOODBYE.JPG（和 tools/make_goodbye12.py 逐字节相同），
拷完调原厂关机画图 0x5319F180，看原厂画 JPEG 设路径（0x5356B45C）拿到的是我们的 I: 路径、表项调完换回原样；
加 --no-gb：卡上不放 SHUTDOWN.JPG → 机内是 4 字节 NONE、关机画图用原厂路径。
用法：.venv/bin/python -I tools/emu_coldcopy_v28.py [--no-gb] [块数上限]
以下是 V11c 的说明：
V11c 版（src/v11c_film.s）。V11 冷启动实测"拷进相机"、开机加载页和遮幅视图（tools/emu_coldcopy_v10.py 复制来）。
V11 差别：96 张 + PAGES.V11；遮幅挂在根视图子表最后；开机初期（毫秒时钟 < 8000、原厂刚刷新过取景）按 OK 先出加载页（页面指针 5），
再按 OK 换成拷贝页。以下是 V10 的说明：

V10 冷启动实测"拷进相机"和遮幅视图（整套 RTOS + 原厂 FAT 库 + eMMC / SD 卡真映像，tools/emu_coldboot.py）。

卡上：升级包 + AWWW\\（75 张 .AWP + PAGES.V10，work/awww_card_v10/AWWW），机内存储 I: 是空的 FAT32。
开机进到取景后，在原厂消息路由的某一次调用里（tools/emu_coldcall.py）依次：
  0. 冷启动仿真走不到镜头 / 传感器就绪，原厂一直没填取景控制器槽 LVC_SLOT（真机按 OK 时一定有值，V3–V9 都靠它）。
     所以先记下原厂刷新入口 0x5316D0F0 拿到的控制器，插入时槽是空的就用它填上（核对它的根视图 = 原厂 Canvas、有子视图）；
     触发点 = 看到这次刷新以后再过 100 万块的第一次路由调用；
  1. 原厂刷新取景控制器 → refresh_hook 把遮幅视图挂在根视图子表最前面；
  2. awww_on_action(OK)：菜单打开，页面 = 拷贝页（COPY_PAGE），V_COPY = 1；
  3. 原厂取景控制器刷新 0x5316D0F0：真的重画 → 拷贝页画出来（V_COPY = 2）；
  4. awww_on_action(松开 OK)：一次拷完 75 张 + 标记（原厂 TryLoadBytes 从 C: 读、原厂加锁 Write 写 I:）；
  5. 读诊断 DG_COPY、页面指针、V_SRC；DISP 关；再 OK 打开（这次直接从 I: 读）；DISP 关。
跑完解析 eMMC 上的内置存储：AWWW\\ 里 76 个文件和卡上逐字节相同。
用法：.venv/bin/python -I tools/emu_coldcopy_v10.py [块数上限]   输出 work/build/emu_coldcopy_v10.txt
"""
import struct
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import LAB
from build_v28 import blob_and_patches, NAME
from make_goodbye12 import from_file as gb_from_file
from emu_coldcall import run_calls, internal_volume
from unicorn import UC_HOOK_CODE
from unicorn import arm_const as A
import gr3x_fw

PKG = LAB / f'work/build/{NAME}/fwdc243b.bin'
SRC = LAB / 'work/awww_card_v19/AWWW'
GB_SAMPLE = LAB / 'work/v12/样张_只读_勿外传/R0003970.JPG'
GB_FN, SETPATH, GB_TAB, STOCK_GB = 0x5319F180, 0x5356B45C, 0x55002B78, 0x53B22ABC
OUT = LAB / 'work/build/emu_coldcopy_v28.txt'
PAGES, CANS, LOAD_PAGE, V_LOAD, DG_LOAD = 128, 52, 5, 0x110, 8
V_TAB, V_SIDX, V_SYNC, TAB_SD = 0xF4, 0x12C, 0x13C, 5
LVC_SLOT, ROOT_OFF, REFRESH = 0x55063918, 0x15C, 0x5316D0F0
PAGE_PTR, V_SRC, V_COPY, V_CFAIL = 0xF0, 0x104, 0x108, 0x10C
AW_RAM, DG_OFF, DG_MAGIC, DG_COPY = 0x5503A080, 0x10, 0x41570D19, 15


def main():
    args = [a for a in sys.argv[1:] if a not in ('--no-gb', '--exfat')]
    with_gb = '--no-gb' not in sys.argv[1:]
    exfat = '--exfat' in sys.argv[1:]
    if exfat:                                    # 机主的卡是 exFAT（2026-11-30 真机：关机图设不了、放进去的看不到）→ 用 macOS 格式化的 exFAT 卡镜像
        import emu_coldboot
        from emu_sdslot import build_card_exfat
        emu_coldboot.build_card = build_card_exfat
    steps = int(args[0]) if args else 2_500_000_000
    if not with_gb:
        OUT = LAB / 'work/build/emu_coldcopy_v28_nogb.txt'
    else:
        OUT = LAB / 'work/build/emu_coldcopy_v28.txt'
    if exfat:
        OUT = OUT.with_name(OUT.stem + '_exfat.txt')
    base, blob, pt, syms, finfo = blob_and_patches()
    info, data, dec = gr3x_fw.inspect(str(PKG))
    rtos = {s['name']: s['body'] for s in gr3x_fw.sections(dec)}['RTOS']
    assert rtos[base - 0x53000000:base - 0x53000000 + len(blob)] == blob, '包里的追加区和现在的构建不一致：先跑 tools/build_v11.py'
    files = {f'AWWW\\{p.name}': p.read_bytes() for p in sorted(SRC.iterdir()) if p.name != 'README.TXT'}
    assert len(files) == PAGES + CANS + 1 and 'AWWW\\PAGES.V19' in files
    card = dict(files)
    card['AWWW\\README.TXT'] = (SRC / 'README.TXT').read_bytes()     # V19：给拆包的人看的话，卡上带着，不该被拷进机内
    want_gb = None
    if with_gb:
        import io
        import numpy as np
        from PIL import Image
        import jd12_ref as JR
        a = np.zeros((480, 720, 3), np.uint8)
        a[..., 0] = np.linspace(0, 255, 720)[None, :]
        a[..., 2] = np.linspace(255, 0, 480)[:, None]
        b = io.BytesIO()
        Image.fromarray(a).save(b, 'JPEG', quality=90)
        mypic = b.getvalue()
        dflt = (SRC.parent / 'AWWW_SHUTDOWN/AWWW.JPG').read_bytes()       # 卡上默认带的那张（tools/make_gb_default12.py）
        card['AWWW_SHUTDOWN\\AWWW.JPG'] = dflt
        if exfat:                                    # exFAT：名字原样（小写）给；超过 12 个字的长名，原厂列目录名字是空的 → 不认（这张不该导入）
            card['AWWW_SHUTDOWN\\mypic.jpg'] = mypic
            card['AWWW_SHUTDOWN\\Holiday photo 2024.jpg'] = mypic[:-2] + b'\xff\xd9'
        else:
            card['AWWW_SHUTDOWN\\My picture.jpg'] = mypic
        card['AWWW_SHUTDOWN\\R0003970.JPG'] = GB_SAMPLE.read_bytes()
        want_gb = gb_from_file(GB_SAMPLE)
        assert want_gb and len(want_gb) > 1024
        thm = lambda j: b'AWC1' + struct.pack('<4H', 312, 140, 300, 200) + JR.thumb(j, 300, 200) + bytes(8)
        want_int = {'AWWW\\GB01.JPG': dflt, 'AWWW\\GB01.THM': thm(dflt),
                    'AWWW\\GB02.JPG': mypic, 'AWWW\\GB03.JPG': want_gb, 'AWWW\\GB02.THM': thm(mypic), 'AWWW\\GB03.THM': thm(want_gb),
                    'AWWW\\GOODBYE.JPG': want_gb}
    lines = []
    say = lambda *a: (lines.append(' '.join(str(x) for x in a)), print(*a, flush=True))
    st = {}

    def kids(ctx):
        root = ctx.u32(ctx.u32(LVC_SLOT) + ROOT_OFF)
        k0, k1 = ctx.u32(root + 0xC), ctx.u32(root + 0x10)
        return [ctx.u32(a) for a in range(k0, k1, 4)]

    def find(ctx, vt):
        return [k for k in kids(ctx) if k and ctx.u32(k) == vt]

    seen = {}
    gbl = []

    def extra(m):
        def on_refresh(uc, a, sz, c):
            if 'lvc' not in seen:
                seen['lvc'], seen['at'] = uc.reg_read(A.UC_ARM_REG_R0), m.n
        def on_setpath(uc, a, sz, c):
            if st.get('gb_armed'):
                gbl.append(uc.reg_read(A.UC_ARM_REG_R1))
        for c in m.cores:
            c.uc.hook_add(UC_HOOK_CODE, on_refresh, c, begin=REFRESH, end=REFRESH)
            c.uc.hook_add(UC_HOOK_CODE, on_setpath, c, begin=SETPATH, end=SETPATH)

    def plan(ctx):
        st['slot_before'] = hex(ctx.u32(LVC_SLOT))
        st['refresh_seen'] = {k: hex(v) for k, v in seen.items()}
        if ctx.u32(LVC_SLOT) == 0:
            ctx.m.cores[0].uc.mem_write(LVC_SLOT, struct.pack('<I', seen['lvc']))
        lvc = ctx.u32(LVC_SLOT)
        root = ctx.u32(lvc + ROOT_OFF)
        st['root'] = dict(addr=hex(root), vt=hex(ctx.u32(root)) if root else None, kids=len(kids(ctx)) if root else 0)
        st['mask_before_refresh'] = len(find(ctx, syms['mask_vtable']))
        yield (REFRESH, [lvc], [])
        ks = kids(ctx)
        st['mask_at_boot'] = find(ctx, syms['mask_vtable'])
        st['mask_first'] = bool(ks) and len(st['mask_at_boot']) == 1 and ks[-1] == st['mask_at_boot'][0]     # V11：挂在最后
        st['kids_boot'] = len(ks)
        st['ok1'] = yield (syms['awww_on_action'], [0, 0x32], [])
        v = find(ctx, syms['awww_vtable'])
        v = v[0] if v else 0
        st['view'] = hex(v)
        st['load'] = dict(page=ctx.u32(v + PAGE_PTR), v_load=ctx.u32(v + V_LOAD), dg=hex(ctx.u32(AW_RAM + DG_OFF + 4 * DG_LOAD))) if v else None
        if v and ctx.u32(v + PAGE_PTR) == LOAD_PAGE:              # 开机初期：先是加载页，再按 OK 不等了
            yield (syms['awww_on_action'], [0, 0x35], [])
            st['load_keep'] = ctx.u32(v + PAGE_PTR) == LOAD_PAGE
            yield (syms['awww_on_action'], [0, 0x32], [])
        st['after_ok'] = dict(page=ctx.u32(v + PAGE_PTR), copy=ctx.u32(v + V_COPY), src=ctx.u32(v + V_SRC)) if v else None
        yield (REFRESH, [lvc], [])
        st['after_refresh'] = dict(page=ctx.u32(v + PAGE_PTR), copy=ctx.u32(v + V_COPY)) if v else None
        st['t_copy0'] = ctx.m.n
        act = 0x35 if v and ctx.u32(v + V_COPY) == 2 else 0x32
        st['copy_key'] = hex(act)
        st['ok2'] = yield (syms['awww_on_action'], [0, act], [])
        st['t_copy1'] = ctx.m.n
        dg = ctx.u32(AW_RAM + DG_OFF + 4 * DG_COPY) if ctx.u32(AW_RAM + 0xC) == DG_MAGIC else None
        st['dg_copy'] = hex(dg) if dg is not None else None
        st['after_copy'] = dict(page=hex(ctx.u32(v + PAGE_PTR)), src=ctx.u32(v + V_SRC), copy=ctx.u32(v + V_COPY),
                                cfail=ctx.u32(v + V_CFAIL), magic=hex(ctx.u32(ctx.u32(v + PAGE_PTR))) if ctx.u32(v + PAGE_PTR) > 4 else None)
        yield (REFRESH, [lvc], [])
        yield (syms['awww_on_action'], [0, 0x36], [])
        yield (syms['awww_on_action'], [0, 0x37], [])
        st['ok3'] = yield (syms['awww_on_action'], [0, 0x32], [])
        p = ctx.u32(v + PAGE_PTR)
        st['reopen'] = dict(page=hex(p), magic=hex(ctx.u32(p)) if p > 4 else None, src=ctx.u32(v + V_SRC), copy=ctx.u32(v + V_COPY))
        st['sync'] = hex(ctx.u32(v + V_SYNC))
        for _ in range(6):                                       # V12 定稿：ADJ 右到关机页，→→→ 第 3 张（样张；第 1 张是卡上默认图），OK 配置
            if ctx.u32(v + V_TAB) == TAB_SD:
                break
            yield (syms['awww_on_action'], [0, 0x10], [])
        st['sd_tab'] = ctx.u32(v + V_TAB)
        yield (syms['awww_on_action'], [0, 0x23], [])
        yield (syms['awww_on_action'], [0, 0x23], [])
        yield (syms['awww_on_action'], [0, 0x23], [])
        st['sd_idx'] = ctx.u32(v + V_SIDX)
        yield (syms['awww_on_action'], [0, 0x32], [])
        yield (REFRESH, [lvc], [])
        yield (syms['awww_on_action'], [0, 0x36], [])
        yield (syms['awww_on_action'], [0, 0x37], [])
        st['mask_end'] = len(find(ctx, syms['mask_vtable']))
        tab0 = ctx.u32(GB_TAB + 8)
        st['gb_armed'] = True
        yield (GB_FN, [0], [])
        st['gb_armed'] = False
        st['gb_setpath'] = [hex(x) for x in gbl]
        st['gb_tab_restored'] = ctx.u32(GB_TAB + 8) == tab0
        st['gb_tab0'] = hex(tab0)

    t0 = time.time()
    r = run_calls(PKG, plan, steps, after_blocks=lambda m: 'at' in seen and m.n > seen['at'] + 1_000_000,
                  extra_setup=extra, card_files=card, sd=True)
    say('包', PKG.relative_to(LAB), info['sha256'][:16], '；耗时', round(time.time() - t0), '秒；块数', r['blocks'], r['why'])
    say('插入调用', {k: v for k, v in r['calls'].items() if k != 'log'})
    for k, v in st.items():
        say('  ', k, v)
    if 't_copy0' in st and 't_copy1' in st:
        say('   拷贝用了', st['t_copy1'] - st['t_copy0'], '块（仿真时间，不代表真机速度）')
    vol = internal_volume(r)
    tree = vol.walk()
    gbn = lambda k: k.split('\\')[-1].startswith(('GB', 'GOODBYE'))
    got = {k: s for k, (s, c) in tree.items() if k.startswith('AWWW\\') and not k.endswith('\\') and not gbn(k)}
    gb_in = vol.data('AWWW\\GOODBYE.JPG') if 'AWWW\\GOODBYE.JPG' in tree else None
    gbs = sorted(k for k in tree if k.startswith('AWWW\\') and gbn(k))
    if with_gb:
        gb_ok = all(k in tree and vol.data(k) == d for k, d in want_int.items()) and 'AWWW\\GB.IDX' in tree
        idx = vol.data('AWWW\\GB.IDX')
        n, conf = struct.unpack_from('<2I', idx, 4)
        ents = [(idx[12 + 60 * i:12 + 52 + 60 * i].split(b'\0')[0].decode(), idx[12 + 60 * i + 56], idx[12 + 60 * i + 57]) for i in range(n)]
        say('机内表：配置', conf, ents)
        gb_ok = gb_ok and conf == 3 and ents == [('AWWW.JPG', 1, 1), ('MYPIC.JPG' if exfat else 'MYPICT~1.JPG', 2, 1), ('R0003970.JPG', 3, 1)] and st.get('sd_idx') == 3
        gb_ok = gb_ok and int(st.get('sync', '0'), 16) >> 16 == 3          # 第二次打开：表一样不写
    else:
        gb_ok = gbs == []
    say('机内关机图文件：', gbs, '；逐字节和参考相同', gb_ok, '' if gb_ok else ('不同：', [(k, len(vol.data(k)) if k in tree else None, len(d)) for k, d in want_int.items() if k not in tree or vol.data(k) != d]))
    want_path = hex(syms['gb_path']) if with_gb else hex(STOCK_GB)
    gb_draw_ok = st.get('gb_setpath') == [want_path] and st.get('gb_tab_restored') and st.get('gb_tab0') == '0x53b5f540'
    say('关机图：卡上', 'AWWW_SHUTDOWN\\（默认图 + 720x480 + 样张）' if with_gb else '没有文件夹', '；机内 GOODBYE.JPG', len(gb_in) if gb_in is not None else None, '字节')
    say('关机画图：原厂拿到的路径', st.get('gb_setpath'), '预期', want_path, '；表项换回原样', st.get('gb_tab_restored'), st.get('gb_tab0'), '→', gb_draw_ok)
    same = all(k in got and vol.data(k) == d for k, d in files.items())
    say('机内 AWWW\\：', len(got), '个文件；和卡上逐字节相同', same, '；多出来的', sorted(set(got) - set(files)))
    say('卡上 README.TXT 没拷进机内：', 'AWWW\\README.TXT' not in got)
    say('机内其它：', sorted(k for k in tree if not k.startswith('AWWW\\')))
    say('串口最后几行：', [l for l in r['uart'].splitlines()[-5:]])
    fw_log = [l for l in r['firmware_log'] if 'Resource' in l or 'error' in l.lower()]
    say('固件日志里 Resource / error：', fw_log[-10:])
    ok = (r['calls']['done'] and st.get('root', {}).get('kids', 0) > 0 and st.get('mask_first') and st.get('after_ok', {}).get('page') == 3 and st.get('dg_copy') is not None
          and int(st['dg_copy'], 16) & 0xFFFF == (min(PAGES, 127) << 8 | 0xA0) | (0x8000 if st['copy_key'] == '0x35' else 0)
          and st['after_copy']['src'] == 1 and st['after_copy']['magic'] == hex(0x32505741)
          and st['reopen']['magic'] == hex(0x32505741) and st['reopen']['copy'] == 0 and same and len(got) == PAGES + CANS + 1 and 'AWWW\\README.TXT' not in got
          and st.get('load_keep', True)
          and st.get('mask_end') == 1 and gb_ok and gb_draw_ok)
    say('结论：', '通过' if ok else '失败')
    OUT.write_text('\n'.join(lines) + '\n')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
