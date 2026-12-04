"""从固件包拼一个 eMMC 映像（给冷启动仿真用；只在内存里，不落盘、不碰相机）。

布局依据：
  · BOOT（0x50B00A48）先读引导分区 1 的第 0..1 扇区，取 +0x40（用哪一份分区表，0 = 先用 A）、+0x44 / +0x48（分区表 A / B 的起始扇区），
    再从用户区读 0x87 个扇区的分区表到 0x50B70100；
  · 分区表 = 若干组，每组 0x870 字节：+0 分区容量（字节，BOOT 只看非 0，RTOS 0x5362C64C 拿它当读取长度上限；早先误当成“有效”填 1）、+4 当前项、+8 起两项（每项 0x434 字节）：
    +0 目标地址、+4 入口、+8 起始扇区、+0xC 字节数、+0x10 扇区数（0 = 按字节数算）。组号 = PARTPARA 里的顺序号；
  · PARTPARA 段：头一个字之后每 16 字节一项（大小、装载地址、0、入口），顺序和包里各段标志字高 16 位的分区号一致：
    0 BOOT、1 RTOS、2 SRIC、3 SHELLCMD、4 ICONBIN、5 LINUX、6 INITFS、7..9 大分区、10..14 调整数据、15 起其余。
【模型假设，真机布局不一定一样】各分区在用户区里的起始扇区由这里自己排（从 1 MB 起，按 1 MB 对齐顺序排），
  分区表 A / B 放在 0x800 / 0x900 扇区；引导分区第 0 扇区 = BOOTPARA + 上面三个字。调整数据（10..14 组）没有来源（每台相机自己的，
  固件包里没有），写成全 0 但标为有效。其余没有内容的组标为无效。
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gr3x_fw
from emu_sdhci import EmmcCard, SECTOR
from fat_image import build_drives

GROUP = 0x870
ENTRY = 0x434
SECTION_PART = {'BOOT': 0, 'RTOS': 1, 'SRIC': 2, 'SHELLCMD': 3, 'ICONBIN': 4, 'LINUX': 5, 'INITFS': 6}
ADJ_GROUPS = (10, 11, 12, 13, 14)
TABLE_A, TABLE_B = 0x800, 0x900


# 用户区容量：BOOT 读扇区前做越界检查（0x50B03F54）用的是 32 位的 MB<<20>>9，容量 ≥ 4096 MB 会溢出成 0、所有读都被拒，
# 所以真机颗粒一定小于 4 GB。这里取常见“4 GB”eMMC 的实际扇区数 0x748000（≈3.56 GiB），是假设值，不是从机器读到的。
USER_SECTORS = 0x748000


def build(pkg, user_bytes=USER_SECTORS * 512):
    info, data, dec = gr3x_fw.inspect(str(pkg))
    secs = {s['name']: s['body'] for s in gr3x_fw.sections(dec)}
    pp = secs['PARTPARA']
    nent = (len(pp) - 4) // 16
    parts = [struct.unpack_from('<4I', pp, 4 + 16 * i) for i in range(nent)]
    card = EmmcCard(user_bytes // SECTOR)
    table = bytearray(0x87 * SECTOR)
    lba = 0x1000                                       # 2 MB 起（分区表在前面）
    layout = []
    content = {SECTION_PART[n]: b for n, b in secs.items() if n in SECTION_PART}
    for g, (size, load, _, entry) in enumerate(parts):
        if g * GROUP + 8 + ENTRY > len(table):
            break
        body = content.get(g)
        if body is None and g in ADJ_GROUPS:
            body = bytes(size)
        if body is None or not size:
            continue
        nsec = (size + SECTOR - 1) // SECTOR
        card.load(0, lba, body)
        e = g * GROUP
        struct.pack_into('<II', table, e, size, 0)       # +0 = 分区容量（字节）：RTOS 读分区时拿它当长度上限（0x5362C64C）
        struct.pack_into('<5I', table, e + 8, load, entry, lba, len(body), 0)
        layout.append((g, hex(load), hex(entry), hex(lba), len(body)))
        lba += (nsec + 0x7FF) & ~0x7FF
    card.load(0, TABLE_A, bytes(table))
    card.load(0, TABLE_B, bytes(table))
    hdr = bytearray(2 * SECTOR)
    hdr[:len(secs['BOOTPARA'])] = secs['BOOTPARA']
    struct.pack_into('<3I', hdr, 0x40, 0, TABLE_A, TABLE_B)
    card.load(1, 0, bytes(hdr))
    # 数据盘（A/B/E/F/G/H/内置存储）：按 FDRVPARA 排在 0x1A4000 起，RES 里的文件放进 A、B 盘，见 fat_image.py
    layout += build_drives(card, secs['FDRVPARA'], secs['RES'])
    return card, layout
