"""打 V18（未放行，勿刷）：V17（已放行，6e89aef2；tools/build_v17.py 原样重打）+ 机主 2026-11-30 三项（reports/v11-plan.md 22.18）：
  · 没拍满作废 = 删掉这一卷拍的照片：拍摄文件信息唯一调用处 0x534E1864 的 bl → sfi_hook（记编号），删除照原厂 RequestDeleteSingle 发；
  · AWWW 相机开着且上着卷时不画原厂 Fn 指引：指引视图虚表画那一格 0x53C0AA1C → guide_draw；
  · 片边加电池 / 白平衡 / 裁切 / 微距小图（src/roll18.c）。界面 src/v18_film.s，卡上页面 work/awww_card_v18（PAGES.V18）。
以下是 V17 的说明：V16（已放行，b4facac4；tools/build_v16.py 原样重打）+ 回放胶片图标修正（reports/v11-plan.md 22.17）：
  拍照写 makernote 0x208 时只看我们用的前 12 字节是不是 0（真机原厂第 26–27 字节是 3F 0F，V12–V16 要求整段全 0，一张都没写）；关于页字 13 加回放诊断。
以下是 V16 的说明：打 V16：V15（已放行，fd8f727f；tools/build_v15.py 原样重打）+ V15 真机反馈（待过片还能拍、开机自动拍一张）的改动（reports/v11-plan.md 22.16）：
  撤掉 V15 的 0x536A7074 挂点（它让轮询对象假报一次全按）；改换 S1/S2 开关类虚表里 GetMessage 那一格（0x53D5BF2C）→ s2_msg：要拦快门时全按按下 / 对应松开不发。
以下是 V15 的说明：打 V15：V14（已放行，ea01a698；tools/build_v14.py 原样重打）+ V14 真机反馈（待过片 / 拍满还能按快门拍）的改动（reports/v11-plan.md 22.15）：
  快门全按在原厂底层的 S1/S2 抑制判断 0x536A7074 入口挂 s12_chk：卷状态要拦快门时回"抑制"，原厂就不发全按消息；关于页诊断字 13 记快门的路。
以下是 V14 的说明：打 V14：V13（已放行，27354002；tools/build_v13.py 原样重打）+ V13 真机反馈的改动（reports/v11-plan.md 22.14）：
  按键过滤挂到 OnOperationSwitchMessage 入口 0x5323B688（V13 的 0x5323B918 那处恢复原样）、PLAY 没拍满任何界面都拦、U 档先于 DISP 档判断。
以下是 V13 的说明：打 V13：V12 + V12 真机反馈的改动（reports/v11-plan.md 22.12–22.13）。
  · 界面 src/v14_film.s（V13 的 v13_film.s 只把 include 换成 src/v14_roll.s）、出图 src/tex_fx11.c（不变）、录像画幅 src/mov12.c（→ src/mov12.inc）；
  · V12 新挂点：原厂 MOV 封装库三种盒（tkhd / avc1 / avcC）建盒函数里的方法指针（Thumb movw/movt 立即数），见 MP4_PATCHES；
    关机控制器画关机图那一条 bl（0x5319F234，见 HOOKS）。
产物：work/build/v12_已放行/（2026-11-30 机主放行）fwdc243b.bin + manifest.json。V11c 仍用 tools/build_v11c.py 原样重打。
用法：.venv/bin/python -I tools/build_v18.py
"""
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_awww import build, LAB
from awww_patches import patches as ui_patches, bl
from film_tables import build_patch
from film_order import FITTED8, ORDER10
from emu import RTOS
from make_film_icons import OUT8 as ICON_DIR
from pack_fw import pack, MAX_PKG
import build_tex
import build_c13
import build_c18
import make_pb_icons12
import make_roll18
import make_menu18

NAME = 'v18_已放行'
AW_RAM, AW_RAM_LEN = 0x5503A080, 0x80          # 和 src/v11c_film.s 一致
RTOS_BASE = 0x53000000

# (地址, 原指令, 符号, 'b' / 'bl')
HOOKS = [
    (0x533AD3C0, 0xE5D0209E, 'vis_hook', 'b'),
    (0x5316F3B8, 0xE300313B, 'route_hook', 'b'),
    (0x535048E4, 0xE28110F8, 'jpeg_hook', 'bl'),
    (0x5316D0F0, 0xE1A0C00D, 'refresh_hook', 'b'),       # V10：界面控制器刷新入口（mov ip, sp）→ 取景时挂遮幅视图
    (0x5319F234, 0xEB023C9B, 'gb_draw', 'bl'),           # V12：关机控制器画关机图（bl 0x5322E4A8）→ 机内有 GOODBYE.JPG 就换表项
    (0x534E1864, 0xEB0005D3, 'sfi_hook', 'bl'),          # V18：媒体任务调 SetShootingFileInfo 0x534E2FB8 的唯一一处 → 先照原厂、再记编号
    (0x5323B688, 0xE1A0C00D, 'sw_hook', 'b'),            # V14：OnOperationSwitchMessage 入口（mov ip, sp）→ 一卷 36 张按状态拦实体键（V13 挂 0x5323B918 那处 bl，真机按键不走那里）
]


def parts():
    """→ (界面 base, 界面代码, 界面符号, 出图补丁 dict, 出图信息)"""
    build_tex.generate(version=11)                      # 先把 tex_fx11.c 编成 tex_fx11.inc、重生成 tex_tables11.bin
    make_pb_icons12.build()                             # V12：回放胶片图标 src/pb_icons12.bin
    make_roll18.build()                                 # V18：片边素材 + 状态小图 src/roll18_art.bin
    make_menu18.build()                                 # V18：菜单动态素材 + 作废页张数 src/menu18_art.bin
    build_c18.generate()                                # C 单元（共用的 .inc 内容不变；roll18 / menu18 / void18 新编）
    base, code, syms = build(LAB / 'src/v18_film.s')
    assert 'tex_tune_wrap' not in syms and 'tex_need_df' not in syms   # V7 的质感出图挂点不要了
    assert 'tex_run' in syms and 'jpeg_tex' in syms and 'tex_tables' in syms and 'jpeg_diag' not in syms
    assert 'heal' in syms and 'route_check' not in syms and 'diag_offs' not in syms
    assert (syms['tex_tables'] & 15) == 0
    assert 'mp4_avcc_size' in syms and 'mov_avcc_crop' in syms and 'mov_sizes' in syms
    assert 'gb_draw' in syms and 'sd_sync' in syms and 'cam_key' in syms and 'gb_entry' in syms and 'gb_extract' in syms and 'mn_set' in syms and 'pb_extract' in syms and 'pb_filter' in syms and 'pb_draw' in syms
    assert all(k in syms for k in ('sw_hook', 's2_msg', 'cap_block', 'sw_block', 'drive_fix', 'roll_paint', 'roll_shot', 'roll_draw', 'roll_key', 'roll_disp', 'roll_on_encode', 'roll_vtable', 'roll_art', 'msg_key'))
    assert all(k in syms for k in ('sfi_hook', 'sfi_note', 'void_ask', 'void_key', 'void_go', 'void_tick', 'void_resume', 'void_ov', 'del_one',
                                   'handle_put', 'mm_get', 'shots_flush', 'shots_new', 'pend_set', 'pend_clear', 'guide_draw', 'roll_status',
                                   'st_read', 'batt_level', 'rec_add', 'rec_ok', 'rec_next', 'rec_to_void', 'menu_void'))   # V18
    assert 'is_recording' in syms and 'mask_place' in syms and 'rec_state' in syms and 'rec_mark' in syms                  # V11 的改动在
    at0 = lambda sym, n: code[syms[sym] - base:syms[sym] - base + n]
    assert at0('tex_offs', 5) == bytes([0x55, 0x56, 0x61, 0x62, 0x57]) and at0('tex_levels', 5) == bytes([4, 4, 3, 8, 4])
    at = lambda sym, n: code[syms[sym] - base:syms[sym] - base + n]
    assert list(at('film_order', len(ORDER10))) == ORDER10, '界面里的胶片顺序和 film_order.ORDER10 不一致'
    assert at('fav_offs', 7) == bytes([0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x3E, 0x3F])
    fbase = (base + len(code) + 0x3F) & ~0x3F
    fp, finfo = build_patch(base=fbase, icons=True, movie=True, all_films=FITTED8, icon_dir=ICON_DIR)
    return base, code, syms, fp, finfo


def icon_patch():
    meta = json.loads((ICON_DIR / 'icons.json').read_text())
    data = (ICON_DIR / 'icons.bin').read_bytes()
    assert len(data) == 1600 * 4 * len(meta['films'])
    return {('ICONBIN', meta['spare_pixel_offset'] * 4): data}


def aw_ram_unreferenced(rtos):
    """AW_RAM（.data 末尾 0x5503A080 到 BSS 开头 0x5503A100 的空隙）原厂没有引用：字面量、movw/movt 拼出来的地址都不落在
    [AW_RAM, AW_RAM+0xC0) 里（往后多看 0x40）。.data 最后的 0x5503A074/78/7C 是三个各自单独引用的字（没有更长的结构跨进来）。
    BSS 起点 0x5503A100 那个字面量（启动代码清零的起点）不算。返回发现的引用（应为空）。"""
    lo, hi = AW_RAM, AW_RAM + AW_RAM_LEN + 0x40
    n = len(rtos) // 4
    W = struct.unpack_from(f'<{n}I', rtos)
    out = []
    for i, w in enumerate(W):
        if AW_RAM <= w < AW_RAM + AW_RAM_LEN:
            out.append(('字面量', RTOS_BASE + 4 * i, w))
        if (w & 0x0FF00000) == 0x03000000 and (w >> 28) == 0xE:                 # movw rd, #lo
            rd, low = (w >> 12) & 15, ((w >> 4) & 0xF000) | (w & 0xFFF)
            for j in range(i + 1, min(n, i + 12)):
                v = W[j]
                if (v & 0x0FF00000) == 0x03400000 and ((v >> 12) & 15) == rd:  # movt rd, #hi
                    val = ((((v >> 4) & 0xF000) | (v & 0xFFF)) << 16) | low
                    if lo <= val < hi and val != 0x5503A100:
                        out.append(('movw/movt', RTOS_BASE + 4 * i, val))
                    break
    return out


# V12 录像画幅：(movw 地址, 原 imm16 低半, 符号)；movt 紧跟在 movw 后面（+4），原高半都是 0x5313
MP4_PATCHES = [
    (0x53131C5C, 0x1A55, 'mp4_tkhd_write'),    # tkhd 建盒：+0x30 写
    (0x53134050, 0x3D01, 'mp4_avc1_size'),     # avc1 建盒：+0x28 大小
    (0x5313406C, 0x3DE9, 'mp4_avc1_write'),    # avc1 建盒：+0x30 写
    (0x53135F44, 0x5E31, 'mp4_avcc_size'),     # avcC 建盒：+0x28 大小
    (0x53135F60, 0x5EB9, 'mp4_avcc_write'),    # avcC 建盒：+0x30 写
]


def t2_mov(top, rd, imm):
    """Thumb-2 MOVW（top=0）/ MOVT（top=1）rd, #imm16 → 4 字节（两个半字，小端）"""
    h1 = (0xF2C0 if top else 0xF240) | (((imm >> 11) & 1) << 10) | ((imm >> 12) & 0xF)
    h2 = (((imm >> 8) & 7) << 12) | (rd << 8) | (imm & 0xFF)
    return struct.pack('<HH', h1, h2)


def mp4_patches(rtos, syms):
    out = {}
    for site, lo, sym in MP4_PATCHES:
        cur = rtos[site - RTOS_BASE:site - RTOS_BASE + 8]
        assert cur == t2_mov(0, 3, lo) + t2_mov(1, 3, 0x5313), f'{site:#x} 原指令不对：{cur.hex()}'
        to = syms[sym]
        assert to & 3 == 0                              # ARM 代码（地址最低位 0：原厂 blx 寄存器时切到 ARM）
        out[site] = t2_mov(0, 3, to & 0xFFFF)
        out[site + 4] = t2_mov(1, 3, to >> 16)
    return out


def hook_patches(rtos, syms):
    out = {}
    for site, orig, sym, kind in HOOKS:
        ins, = struct.unpack_from('<I', rtos, site - RTOS_BASE)
        assert ins == orig, f'{site:#x} 原指令 {ins:#010x}，预期 {orig:#010x}'
        w = bl(site, syms[sym])
        out[site] = struct.pack('<I', w if kind == 'bl' else (w & 0x00FFFFFF) | 0xEA000000)
    return out


# V12 回放胶片图标（写）：makernote 填值器 0x53606738 的内嵌跳转表里 0x208 那一格（原值 = 原厂分支 0x53607C5C）换成 mn_set
MN_JT, MN_TAG, MN_CASE = 0x53606768, 0x208, 0x53607C5C


def mn_patch(rtos, syms):
    slot = MN_JT + 4 * MN_TAG
    head = struct.unpack_from('<3I', rtos, 0x53606758 - RTOS_BASE)
    assert head == (0xE300240C, 0xE1530002, 0x979FF103), f'填值器分发指令不对：{[hex(x) for x in head]}'   # movw r2,#0x40c; cmp r3,r2; ldrls pc,[pc,r3,lsl #2]
    cur, = struct.unpack_from('<I', rtos, slot - RTOS_BASE)
    assert cur == MN_CASE, f'{slot:#x} 原值 {cur:#x}'
    return {slot: struct.pack('<I', syms['mn_set'])}


# V12 回放胶片图标（读）：makernote 提取器虚表那一格 → pb_extract；简版读取器白名单调用（不收 0x208）→ pb_filter
PB_EXT_SLOT, PB_EXTRACT = 0x53D2FDFC, 0x535F2394
PB_FILTER_SITE, PB_FILTER = 0x535D3EDC, 0x535D3D0C


def pb_patch(rtos, syms):
    cur, = struct.unpack_from('<I', rtos, PB_EXT_SLOT - RTOS_BASE)
    assert cur == PB_EXTRACT, f'{PB_EXT_SLOT:#x} 原值 {cur:#x}'
    ins, = struct.unpack_from('<I', rtos, PB_FILTER_SITE - RTOS_BASE)
    assert ins == bl_word(PB_FILTER_SITE, PB_FILTER), f'{PB_FILTER_SITE:#x} 原指令 {ins:#x}'
    return {PB_EXT_SLOT: struct.pack('<I', syms['pb_extract']),
            PB_FILTER_SITE: struct.pack('<I', bl_word(PB_FILTER_SITE, syms['pb_filter']))}


# V12 一卷 36 张 · 曝光读数（计划 22.9）：取景控制器虚表里"拍摄信息更新"那一格 → exp_hook（先跑原厂再读快照）
LV_UPD_SLOT, LV_UPDATE = 0x53B2FA14, 0x5317681C


def exp_patch(rtos, syms):
    cur, = struct.unpack_from('<I', rtos, LV_UPD_SLOT - RTOS_BASE)
    assert cur == LV_UPDATE, f'{LV_UPD_SLOT:#x} 原值 {cur:#x}'
    nxt, = struct.unpack_from('<I', rtos, LV_UPD_SLOT + 4 - RTOS_BASE)
    assert nxt == 0x5316D0F0, f'下一格应是取景刷新 0x5316D0F0：{nxt:#x}'
    words = struct.unpack_from(f'<{len(rtos) // 4}I', rtos)
    assert words.count(LV_UPDATE) == 1, '0x5317681C 在原厂里不止一处被当数据引用'
    return {LV_UPD_SLOT: struct.pack('<I', syms['exp_hook'])}


# V16 快门：S1/S2 开关类（DspIoS1S2Switch）虚表里 GetMessage 那一格 → s2_msg（要拦快门时全按按下 / 对应松开不发）
S2_MSG_SLOT, S2_GETMSG, S2_VTABLE = 0x53D5BF2C, 0x536A7604, 0x53D5BF18


def s2_patch(rtos, syms):
    cur, = struct.unpack_from('<I', rtos, S2_MSG_SLOT - RTOS_BASE)
    assert cur == S2_GETMSG, f'{S2_MSG_SLOT:#x} 原值 {cur:#x}'
    vt = struct.unpack_from('<6I', rtos, S2_VTABLE - RTOS_BASE)
    assert vt == (0x536A773C, 0x536A7778, 0x536A7814, 0x536A7520, 0x536A75E0, 0x536A7604), [hex(x) for x in vt]
    words = struct.unpack_from(f'<{len(rtos) // 4}I', rtos)
    assert words.count(S2_GETMSG) == 1, '0x536A7604 在原厂里不止一处被当数据引用'
    assert struct.unpack_from('<I', rtos, 0x536A7074 - RTOS_BASE)[0] == 0xE5D00008     # V15 的挂点不动（原厂）
    return {S2_MSG_SLOT: struct.pack('<I', syms['s2_msg'])}


# V18 Fn 指引：LiveViewOperationGuideView 虚表 0x53C0A9D0 的画（+0x4C）→ guide_draw（上着卷不画；否则跳回原厂 GroupView 画）
GUIDE_SLOT, GUIDE_DRAW0, GUIDE_VT = 0x53C0AA1C, 0x53393D28, 0x53C0A9D0


def guide_patch(rtos, syms):
    cur, = struct.unpack_from('<I', rtos, GUIDE_SLOT - RTOS_BASE)
    assert cur == GUIDE_DRAW0, f'{GUIDE_SLOT:#x} 原值 {cur:#x}'
    assert GUIDE_SLOT - GUIDE_VT == 0x4C
    return {GUIDE_SLOT: struct.pack('<I', syms['guide_draw'])}


# V18 拍摄文件信息：0x534E1864 是 bl SetShootingFileInfo，紧跟 b 0x534E17E4；全固件只这一处调它
SFI_SITE, SFI_FUNC = 0x534E1864, 0x534E2FB8


def sfi_check(rtos):
    w = struct.unpack_from(f'<{len(rtos) // 4}I', rtos)
    calls = [RTOS_BASE + 4 * i for i, v in enumerate(w) if (v & 0x0F000000) == 0x0B000000 and (v >> 28) == 0xE
             and (RTOS_BASE + 4 * i + 8 + (((v & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4) == SFI_FUNC]
    assert calls == [SFI_SITE], [hex(a) for a in calls]
    assert w.count(SFI_FUNC) == 0, '0x534E2FB8 被当数据引用'
    nxt = w[(SFI_SITE + 4 - RTOS_BASE) // 4]
    assert (nxt >> 24) == 0xEA and SFI_SITE + 4 + 8 + (((nxt & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4 == 0x534E17E4


def bl_word(at, to):
    return 0xEB000000 | (((to - at - 8) >> 2) & 0xFFFFFF)


def blob_and_patches():
    base, code, syms, fp, finfo = parts()
    fbase = finfo['base']
    blob = code + bytes(fbase - base - len(code)) + fp.pop(fbase)
    rtos = RTOS.read_bytes()
    refs = aw_ram_unreferenced(rtos)
    assert not refs, f'AW_RAM 有原厂引用：{[(k, hex(a), hex(v)) for k, a, v in refs]}'
    pt = ui_patches(rtos, syms)
    hp = hook_patches(rtos, syms)
    hp.update(mp4_patches(rtos, syms))
    hp.update(mn_patch(rtos, syms))
    hp.update(pb_patch(rtos, syms))
    hp.update(exp_patch(rtos, syms))
    hp.update(s2_patch(rtos, syms))
    sfi_check(rtos)
    hp.update(guide_patch(rtos, syms))
    assert not set(pt) & set(fp) and not set(hp) & (set(pt) | set(fp))
    pt.update(fp)
    pt.update(hp)
    return base, blob, pt, syms, finfo


def main():
    base, blob, pt, syms, finfo = blob_and_patches()
    m, img = pack(NAME, pt, (base, blob), sec_patches=icon_patch(),
                  note='V18：V17 + 没拍满作废删照片（只删这一卷记下的编号）+ AWWW 相机上卷时藏 Fn 指引 + 片边电池 / 白平衡 / 裁切 / 微距。未放行，勿刷。')
    print(json.dumps({k: m[k] for k in ('sha256', 'bytes', 'checks', 'decoded_matches_plan', 'frames', 'sections_byte_identical_to_stock',
                                        'rtos_prefix_identical_except_patches', 'header_identical_to_stock')}, ensure_ascii=False, indent=1))
    print('追加', m['rtos']['appended'], '字节；改动', len(pt), '处：', ', '.join(sorted(m['rtos']['patches'])))
    print(f'包 {m["bytes"]} 字节，升级上限 {MAX_PKG}，余量 {MAX_PKG - m["bytes"]}')
    ok = all(m['checks'].values()) and m['decoded_matches_plan'] and m['rtos_prefix_identical_except_patches']
    ok &= set(m['sections_byte_identical_to_stock']) == {'BOOTPARA', 'DRAMPARA', 'PARTPARA', 'M0', 'BOOT', 'LINUX', 'INITFS', 'SRIC',
                                                          'CPU', 'SHELLCMD', 'FDRVPARA'} and m['header_identical_to_stock']
    ok &= m['bytes'] <= MAX_PKG
    print('打包检查全部通过' if ok else '打包检查有失败')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
