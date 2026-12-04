"""AWWW 菜单对原厂代码的改动（唯一来源）：每处 = (地址, 原指令, 改成 bl 到哪个符号)。

  0x53222838  bl 0x5320C844（取景按键处理）          → bl awww_on_action   入口
  0x5327B3A4  strb r1,[r3,#0x1c2]（组 No0 写色调）    → bl tone_store_hook0 原厂改色调时清掉这一组的胶片号
  0x5327B3C4  strb r1,[r3,#0x1c4]（No1）              → bl tone_store_hook1
  0x5327B3E4  strb r1,[r3,#0x1c6]（No2）              → bl tone_store_hook2
  0x5327A0FC  bl 0x5326CC40（恢复设置·拍摄设置部分） → bl reset_hook      恢复设置时胶片号一起作废
出图那边的改动在 tools/film_tables.py。
"""
import struct


def bl(frm, to):
    off = (to - frm - 8) >> 2
    assert -(1 << 23) <= off < (1 << 23), f'bl {frm:#x} → {to:#x} 够不到'
    return 0xEB000000 | (off & 0xFFFFFF)


SITES = [
    (0x53222838, bl(0x53222838, 0x5320C844), 'awww_on_action'),
    (0x5327B3A4, 0xE5C311C2, 'tone_store_hook0'),
    (0x5327B3C4, 0xE5C311C4, 'tone_store_hook1'),
    (0x5327B3E4, 0xE5C311C6, 'tone_store_hook2'),
    (0x5327A0FC, bl(0x5327A0FC, 0x5326CC40), 'reset_hook'),
]
# 质感出图（V7 起；符号不在时跳过）：3 处 bl 0x536DB7D8 → bl tex_tune_wrap；0x535131C0 ldrb r3,[r1,#0x77c] → b tex_need_df
TEX_SITES = [(0x536DC124, bl(0x536DC124, 0x536DB7D8), 'tex_tune_wrap'),
             (0x536DC894, bl(0x536DC894, 0x536DB7D8), 'tex_tune_wrap'),
             (0x536DD29C, bl(0x536DD29C, 0x536DB7D8), 'tex_tune_wrap')]
NEED_DF = (0x535131C0, 0xE5D1377C, 'tex_need_df')


def patches(rtos, syms, rtos_base=0x53000000, only=None):
    """rtos = 原厂 RTOS 字节；返回 {地址: 4 字节}。原指令不对就报错。"""
    out = {}
    for site, orig, sym in SITES:
        if only and sym not in only:
            continue
        ins, = struct.unpack_from('<I', rtos, site - rtos_base)
        assert ins == orig, f'{site:#x} 原指令 {ins:#010x}，预期 {orig:#010x}'
        out[site] = struct.pack('<I', bl(site, syms[sym]))
    if 'tex_tune_wrap' in syms and not only:
        for site, orig, sym in TEX_SITES + [NEED_DF]:
            ins, = struct.unpack_from('<I', rtos, site - rtos_base)
            assert ins == orig, f'{site:#x} 原指令 {ins:#010x}，预期 {orig:#010x}'
            w = bl(site, syms[sym])
            out[site] = struct.pack('<I', w if sym != 'tex_need_df' else (w & 0x00FFFFFF) | 0xEA000000)
    return out
