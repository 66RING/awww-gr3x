"""V20 出图参考模型：出图和 tools/tex_model19.py 逐字节相同（那份不改，这里全部照用），只多一份颗粒结果表：
src/tex_tables20.bin = V19 的表（tex_tables19.bin，原样）+ 补零到 T_GLUT + 颗粒结果表 3 档 x 64KB。
  GLUT[档][t][v] = clamp(v + ((t·K[档][v]·256 + 2^19) >> 20))，t = 颗粒瓦片的有符号值（按无符号字节作下标）——
  就是 src/tex_fx19.c grain_span 在 a256 = 256（主图）时每个像素算的那个数。src/tex_fx20.c 主图查表，预览图照旧算。
用法：.venv/bin/python -I tools/tex_model20.py   重生成表
"""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tex_model19 as M19
from tex_model19 import *  # noqa: F401,F403  出图照用 V19 模型
from tex_model19 import T_K, LAB

TABLES = LAB / 'src/tex_tables20.bin'
T_GLUT = 0x14000                  # 81920：V19 表 80512 字节之后，4KB 对齐
GLUT_LEN = 3 * 65536


def glut(base):
    K = np.frombuffer(base, '<i2', 768, T_K).reshape(3, 256).astype(np.int64)
    t = np.arange(256, dtype=np.int64)
    t = np.where(t >= 128, t - 256, t)[:, None]                  # 下标 = 瓦片字节（无符号），值 = 有符号
    v = np.arange(256, dtype=np.int64)[None, :]
    out = []
    for k in range(3):
        d = (t * (K[k][None, :] * 256) + (1 << 19)) >> 20           # numpy >> 对负数是算术右移，和 C 的 s32 >> 一样
        out.append(np.clip(v + d, 0, 255).astype(np.uint8).tobytes())
    return b''.join(out)


def tables():
    base = M19.tables()
    assert len(base) <= T_GLUT
    return base + bytes(T_GLUT - len(base)) + glut(base)


if __name__ == '__main__':
    tb = tables()
    TABLES.write_bytes(tb)
    print(TABLES.relative_to(LAB), len(tb), '字节')
