"""V22 出图参考模型：和 tools/tex_model20.py（= V19 出图）完全一样，只多一张 CineStill 800T 自己的高光门槛表 T_HALO8。
800T 的胶片曲线把纯白压到 Y ≈ 232，V9 起的门槛表（Y 233 起才非 0）够不着，800T 红晕从没触发（reports/v22-halo.md）。
T_HALO8 = 原门槛整体往下平移 HALO8_SHIFT（21）：离白点的距离和 400D 一样。强度、半径、颜色不变。
src/tex_tables22.bin = tex_tables20.bin，只在 T_GLUT 前补零的空隙里写 T_HALO8（0x13B00，256 字节）。
用法：.venv/bin/python -I tools/tex_model22.py   重生成表
"""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
from tex_model19 import *  # noqa: F401,F403  出图照用 V19 / V20 模型（仿真里 TM.* 都从这里取）
import tex_model20 as M20
import tex_model19 as M19
from tex_model11 import HALO_T0, HALO_T1, FILM_HALO
from tex_model19 import LAB

TABLES = LAB / 'src/tex_tables22.bin'
T_HALO8 = 0x13B00
HALO8_SHIFT = 21
FILM_800T = 10
assert FILM_HALO == (10, 36)


def halo8():
    y = np.arange(256, dtype=np.float64)
    t0, t1 = HALO_T0 - HALO8_SHIFT, HALO_T1 - HALO8_SHIFT
    return np.round(255 * np.clip((y - t0) / (t1 - t0), 0, 1)).astype(np.uint8)


def tables():
    b = bytearray(M20.tables())
    assert len(b) == 0x44000 and b[0x13A80:0x14000] == bytes(0x14000 - 0x13A80)   # V19 表 80512 字节之后到 T_GLUT 全是补零
    b[T_HALO8:T_HALO8 + 256] = halo8().tobytes()
    return bytes(b)


def load_tables():
    return M19.load_tables()


def process(Y, C, fmt, lv, t, a256, seed, tabs, info=None, work_ok=True, film=0):
    """同 tex_model19.process；800T 换门槛表"""
    if film == FILM_800T:
        tabs = tabs[:4] + (halo8(),) + tabs[5:]
    return M19.process(Y, C, fmt, lv, t, a256, seed, tabs, info=info, work_ok=work_ok, film=film)


if __name__ == '__main__':
    tb = tables()
    TABLES.write_bytes(tb)
    h = halo8()
    print(TABLES.relative_to(LAB), len(tb), '字节；800T 门槛', int(np.argmax(h > 0)), '起、', int(np.argmax(h == 255)), '满')
