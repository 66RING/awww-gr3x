"""打 V28（未放行，勿刷）：V27（已放行，25645d45，真机 OK）+ 关机图导入时 4:4:4 → 4:2:2
（机主 2026-12-05：后加的关机图真关机不显示，原厂关机解码器不认 4:4:4；选 A：只管 720x480）。界面 src/v28_film.s（v27_film.s 复制来：换 v28_menu.s、加 gb422.inc），C 单元 src/gb422.c（电脑参考 tools/gb422_ref.py）；挂点、补丁、出图和 V27 一样。以下是 V27 的说明：
打 V27（未放行，勿刷）：V26（已放行，774e41fd；真机仍没黑边——原厂遍历经提取器第二张虚表 +0xC 调，V25/V26 挂的第一张虚表那格走不到）+ 第二张虚表那格改指转接口。以下是 V26 的说明：打 V26（未放行，勿刷）：V25（已放行，a06c95b6；真机录像回放不花了但没黑边——回放读的是 H264 提取器，V25 只挂了 Video 提取器）+ H264 录像提取器挂 mh_extract。以下是 V25 的说明：打 V25（未放行，勿刷）：V24（已放行，2ad38e00，照片真裁切真机 OK）+ 录像机内回放（reports/v25-plan.md；src/v25_film.s 说明）：
tkhd 读方法换 mp4_tkhd_read（修花屏）、录像注释填值器 / 提取器虚表各一格换 mv_set / mv_extract（画幅记进 0x22A、回放读进胶片格）。
以下是 V24 的说明：打 V24（未放行，勿刷）：V23（已放行，1a837739，真机没裁）只去掉 jpeg_post 挂点（src/v24_film.s 说明）；出图 C 照用 tex_fx23.c。以下是 V23 的说明：
打 V23（未放行，勿刷）：V22（已放行，a8b47db9；tools/build_v22.py 原样重打）+ 照片画幅真裁切（机主 2026-12-04，reports/v23-plan.md）：
出图换 src/tex_fx23.c（tools/tex_model23.py；表同 V22），界面 src/v23_film.s（v22_film.s 复制来），多三个挂点：
JpegEncodeMacroProcess::Execute 结尾 0x5350492C → jpeg_post（编码完把主图描述符改回）、Exif 0xA002 / 0xA003 取值的 bl
0x535FFA40 / 0x535FFA74 → exif_w / exif_h（换成裁后的宽高）。以下是 V22 的说明：
打 V22（未放行，勿刷）：V21（已放行，f8f7acd8；tools/build_v21.py 原样重打）只换出图：src/tex_fx22.c + tex_tables22.bin（tools/tex_model22.py），
CineStill 800T 用自己的高光门槛表（reports/v22-halo.md）；界面 src/v22_film.s（v21_film.s 复制来，只换 include）。以下是 V21 的说明：
打 V21（未放行，勿刷）：V20（已放行，3b130213；tools/build_v20.py 原样重打）+ 开机 Fn 快捷说明框上着卷不显示
（机主 2026-12-01 视频 IMG_5471；src/v21_fnlist.s 说明；reports/v19-plan.md 第 9 节）。界面 src/v21_film.s（v20_film.s 复制来 + include v21_fnlist.s），
多一处补丁：取景更新视图表槽 0x53B2FBA8（原 0x53172280）→ fnlist_upd。出图、片边、卡上页面和 V20 一样。
以下是 V20 的说明：
打 V20（未放行，勿刷）：V19（已放行，1767b5b5；tools/build_v19.py 原样重打）只省计算量（机主 2026-12-01"一起优化"，
reports/v19-plan.md 第 6–8 节）——出图换 src/tex_fx20.c + tex_tables20.bin（tools/tex_model20.py），片边换 src/roll20.c；
界面 src/v20_film.s（v19_film.s 复制来）；挂点、补丁、卡上页面（PAGES.V19）和 V19 完全一样。出图和 V19 逐字节相同、屏幕逐像素相同。
以下是 V19 的说明：
打 V19（未放行，勿刷）：V18（已放行，f7137a3c；tools/build_v18.py 原样重打）+ 机主 2026-12-01 外观定稿（reports/v19-plan.md）：
  · 时间戳 = 胶片机日期背（src/tex_fx19.c，参考模型 tools/tex_model19.py，外观定稿 tools/model_datebk19.py）；
  · 关于 → 本机信息不再盖测试用的诊断数字；
  · 卡上页面 work/awww_card_v19（PAGES.V19）：免责协议加一条、开发目的重排、关机说明按新文件名规则（tools/pages19.py）。
界面 src/v19_film.s（v18_film.s 复制来）；其余挂点、补丁和 V18 完全一样。
用法：.venv/bin/python -I tools/build_v19.py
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

NAME = 'v28_未放行_勿刷'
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
    (0x535FFA40, 0xEBFF4226, 'exif_w', 'bl'),            # V23：Exif 0xA002 取值（bl 0x535D02E0）→ 裁后的宽
    (0x535FFA74, 0xEBFF4219, 'exif_h', 'bl'),            # V23：Exif 0xA003 取值（bl 0x535D02E0）→ 裁后的高
    (0x5323B688, 0xE1A0C00D, 'sw_hook', 'b'),            # V14：OnOperationSwitchMessage 入口（mov ip, sp）→ 一卷 36 张按状态拦实体键（V13 挂 0x5323B918 那处 bl，真机按键不走那里）
]


def parts():
    """→ (界面 base, 界面代码, 界面符号, 出图补丁 dict, 出图信息)"""
    build_tex.VARIANTS[23] = (LAB / 'src/tex_fx23.c', LAB / 'src/tex_fx23.inc', 'tex_model23')   # V23：登记一份（build_tex.py 不改）
    build_tex.EXTRA[23] = ['-mno-unaligned-access']
    build_tex.generate(version=23)                      # tex_fx23.c → tex_fx23.inc；tex_tables23.bin = V22 的表
    make_pb_icons12.build()                             # V12：回放胶片图标 src/pb_icons12.bin
    make_roll18.build()                                 # V18：片边素材 + 状态小图 src/roll18_art.bin
    make_menu18.build()                                 # V18：菜单动态素材 + 作废页张数 src/menu18_art.bin
    build_c18.generate()                                # C 单元（共用的 .inc 内容不变；roll18 / menu18 / void18 新编）
    text, _ = build_c18.compile_c(LAB / 'src/roll20.c', '.Lr20', 'roll_paint')   # V20：片边省计算量版（src/roll20.inc）
    text = text.replace('tools/build_c18.py', 'tools/build_v20.py（build_c18.compile_c）')
    if not (LAB / 'src/roll20.inc').exists() or (LAB / 'src/roll20.inc').read_text() != text:
        (LAB / 'src/roll20.inc').write_text(text)
    build_c18.EXTRA['gb422.c'] = ['-fwrapv']           # V28：转码器（解码部分同 jd12）坏数据时整数回绕；build_c18.py 不改
    text, labels = build_c18.compile_c(LAB / 'src/gb422.c', '.Lq28', 'gb422_run')
    text = text.replace('tools/build_c13.py', 'tools/build_v28.py（build_c18.compile_c）')
    assert {'gb422_need', 'gb422_work_bytes'} <= set(labels)
    if not (LAB / 'src/gb422.inc').exists() or (LAB / 'src/gb422.inc').read_text() != text:
        (LAB / 'src/gb422.inc').write_text(text)
    base, code, syms = build(LAB / 'src/v28_film.s')
    assert all(k in syms for k in ('gb422_need', 'gb422_run', 'gb422_work_bytes', 'sd_import'))   # V28
    import re as _re                                                  # V28：汇编里的代码标号（函数）一律 4 字节对齐
    fn = set()
    for f in ('src/v28_film.s', 'src/v28_menu.s', 'src/v18_roll.s', 'src/v18_void.s', 'src/v21_fnlist.s'):
        fn |= set(_re.findall(r'^([A-Za-z_]\w*):\s*\n\s+(?:push|mov|ldr|str|sub|add|cmp|bl?|bx|tst|stmfd)\b', (LAB / f).read_text(), _re.M))
    for f in LAB.glob('src/*.inc'):
        fn |= set(_re.findall(r'\.type\s+(\w+),%function', f.read_text()))
    bad = sorted(k for k in fn if k in syms and syms[k] & 3)
    assert not bad, f'代码没对齐：{bad}'
    assert 'tex_tune_wrap' not in syms and 'tex_need_df' not in syms   # V7 的质感出图挂点不要了
    assert 'jpeg_post' not in syms and all(k in syms for k in ('exif_w', 'exif_h', 'tex_post', 'tex_exif_fix', 'tex_cr_put', 'tex_cr_clear', 'tex_uncrop'))   # V23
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
    (0x53131C4E, 0x18AD, 'mp4_tkhd_read'),     # V25：tkhd 建盒：+0x2C 读（相机回放按 tkhd 摆画面）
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


# V25 录像机内回放：H264MakernoteEntryDataSetter 虚表 +0x10、PentaxMakernoteVideoMetaDataExtractor 虚表 +0x10
MV_SET_SLOT, MV_SETTER = 0x53D32718, 0x5361BB4C
MV_EXT_SLOT, MV_EXTRACT = 0x53D32968, 0x5361E760
MH_EXT_SLOT, MH_EXTRACT = 0x53D32218, 0x53617ED4
MV_EXT2_SLOT, MV_EXT2 = 0x53D32984, 0x5361EC18      # V27：第二张虚表 +0xC（原厂遍历真正调的）
MH_EXT2_SLOT, MH_EXT2 = 0x53D32234, 0x536183B4     # V26：PentaxMakernoteH264MetaDataExtractor +0x10（回放录像真正走的）


def mv_patch(rtos, syms):
    for slot, cur in ((MV_SET_SLOT, MV_SETTER), (MV_EXT_SLOT, MV_EXTRACT), (MH_EXT_SLOT, MH_EXTRACT), (MV_EXT2_SLOT, MV_EXT2), (MH_EXT2_SLOT, MH_EXT2)):
        v, = struct.unpack_from('<I', rtos, slot - RTOS_BASE)
        assert v == cur, f'{slot:#x} 原值 {v:#x}'
    assert syms['mv_set'] & 3 == 0 and syms['mv_extract'] & 3 == 0 and syms['mh_extract'] & 3 == 0
    return {MV_SET_SLOT: struct.pack('<I', syms['mv_set']), MV_EXT_SLOT: struct.pack('<I', syms['mv_extract']),
            MH_EXT_SLOT: struct.pack('<I', syms['mh_extract']),
            MV_EXT2_SLOT: struct.pack('<I', syms['mv_ext_thunk']), MH_EXT2_SLOT: struct.pack('<I', syms['mh_ext_thunk'])}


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


# V21 开机 Fn 快捷说明框：LiveViewController 更新视图表（0x53B2FA40 起，每项 8 字节：函数, 调整）第 45 项 → fnlist_upd
FNLIST_SLOT, FNLIST0, FNLIST_TAB = 0x53B2FBA8, 0x53172280, 0x53B2FA40


def fnlist_patch(rtos, syms):
    cur, adj = struct.unpack_from('<2I', rtos, FNLIST_SLOT - RTOS_BASE)
    assert cur == FNLIST0 and adj == 0, f'{FNLIST_SLOT:#x} 原值 {cur:#x} / {adj:#x}'
    assert (FNLIST_SLOT - FNLIST_TAB) // 8 == 45 and (FNLIST_SLOT - FNLIST_TAB) % 8 == 0
    tab = struct.unpack_from('<6I', rtos, 0x53B3023C + 0x18 * 45 - RTOS_BASE)
    assert tab == (12, 0, 0, 0, 0, 0), tab                      # 取景视图表第 45 项 = ListView（类型 12）
    words = struct.unpack_from(f'<{len(rtos) // 4}I', rtos)
    assert words.count(FNLIST0) == 1, '0x53172280 在原厂里不止一处被当数据引用'
    assert syms['fnlist_upd'] & 3 == 0
    return {FNLIST_SLOT: struct.pack('<I', syms['fnlist_upd'])}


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
    hp.update(mv_patch(rtos, syms))                   # V25
    hp.update(exp_patch(rtos, syms))
    hp.update(s2_patch(rtos, syms))
    sfi_check(rtos)
    hp.update(guide_patch(rtos, syms))
    hp.update(fnlist_patch(rtos, syms))
    assert not set(pt) & set(fp) and not set(hp) & (set(pt) | set(fp))
    pt.update(fp)
    pt.update(hp)
    return base, blob, pt, syms, finfo


def main():
    base, blob, pt, syms, finfo = blob_and_patches()
    m, img = pack(NAME, pt, (base, blob), sec_patches=icon_patch(),
                  note='V28：V27 + 关机图导入时 4:4:4 转 4:2:2（原厂关机解码器不认 4:4:4）。V27：V26 + 录像提取器第二张虚表 +0xC 改指转接口（原厂遍历真正调的那格）。V26：V25 + 回放录像读画幅改挂 H264 提取器（V25 挂错了 Video 提取器，真机没黑边）。V25：V24 + 录像机内回放（相机读裁后 tkhd 当 1920x1080，修花屏；录像注释记画幅，回放盖画幅黑边）。未放行，勿刷。')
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
