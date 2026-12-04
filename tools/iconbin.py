#!/usr/bin/env python3
"""GR IIIx 1.60 ICONBIN 图标目录导出（只读）。

用法（在 GR-IIIx-Lab 目录下）：
  .venv/bin/python -I tools/iconbin.py export work/v1.60/sections work/v1.60/icons/png

格式（2026-11-24 从 1.60 原厂包解出，已和渲染结果对上）：
- RTOS 装载在 0x53000000；.data 从 ROM 0x5407B540 拷到 RAM 0x55000000（长度 0x3A080），
  装载信息在 RTOS 文件偏移 0x450。
- 图标目录：RAM 0x550020FC 起，671 个 32 位指针（id 0..0x29E），每个指针指向 RTOS
  rodata（0x53B5E010..0x53B5F500）里的 8 字节描述符：
    word0 = (高 << 16) | 宽
    word1 = ICONBIN 内的像素偏移（单位：像素，字节偏移 = word1 * 4）
- 像素：RGBA8888，非预乘，行与行之间无填充。
- 这 671 项覆盖了整个 ICONBIN（18,354,964 字节），中间没有空闲空间。
"""
import json, os, struct, sys
import numpy as np
from PIL import Image

ROM, LMA, VMA, DSIZE = 0x53000000, 0x5407B540, 0x55000000, 0x3A080
CATALOG, COUNT = 0x550020FC, 0x29F


def load(sec_dir):
    rtos = open(os.path.join(sec_dir, "05_RTOS.bin"), "rb").read()
    ic = open(os.path.join(sec_dir, "11_ICONBIN.bin"), "rb").read()
    lma, vma, size = struct.unpack_from("<3I", rtos, 0x450)
    if (lma, vma, size) != (LMA, VMA, DSIZE):
        raise SystemExit("RTOS 装载信息和 1.60 不一致，拒绝继续：%x %x %x" % (lma, vma, size))
    return rtos, ic


def rd(rtos, addr):
    off = addr - VMA + LMA - ROM if addr >= VMA else addr - ROM
    return struct.unpack_from("<I", rtos, off)[0]


def catalog(rtos, ic):
    out = []
    for i in range(COUNT):
        p = rd(rtos, CATALOG + 4 * i)
        dim, pix = rd(rtos, p), rd(rtos, p + 4)
        w, h = dim & 0xFFFF, dim >> 16
        off = pix * 4
        ok = w * h > 0 and off + w * h * 4 <= len(ic)
        out.append(dict(id=i, id_hex=hex(i), desc_addr=hex(p), w=w, h=h,
                        byte_off=off, bytes=w * h * 4, valid=ok))
    return out


def export(sec_dir, out_dir):
    rtos, ic = load(sec_dir)
    cat = catalog(rtos, ic)
    os.makedirs(out_dir, exist_ok=True)
    for c in cat:
        if not c["valid"]:
            continue
        a = np.frombuffer(ic[c["byte_off"]:c["byte_off"] + c["bytes"]], dtype=np.uint8)
        Image.fromarray(a.reshape(c["h"], c["w"], 4).copy()).save(
            os.path.join(out_dir, "%03x_%dx%d.png" % (c["id"], c["w"], c["h"])))
    json.dump(cat, open(os.path.join(out_dir, "catalog.json"), "w"), indent=1)
    print("导出 %d 个图标到 %s" % (sum(c["valid"] for c in cat), out_dir))


if __name__ == "__main__":
    if len(sys.argv) != 4 or sys.argv[1] != "export":
        raise SystemExit(__doc__)
    export(sys.argv[2], sys.argv[3])
