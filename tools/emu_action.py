"""仿真：原厂 ActionModel 的事件处理 0x532231E4(this, 事件)。

按键事件在 UI 队列里是 {u16 AppEvent 编号, 数据指针, 来源}，数据第 0 字节 2 = 按下、1 = 松开。
ActionModel 按编号和按下/松开把按键翻译成"动作号"，再调 0x53221A1C(this, 动作号) 发出去。
这里把 0x53221A1C 换成记录桩，对每个键的按下 / 松开各喂一次，列出翻译结果。
（ActionModel 其他字段读自开机状态，这里用 auto_map 读到零，所以只代表"默认状态"下的翻译。）
"""
import struct
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu

ON_EVENT = 0x532231E4
EMIT = 0x53221A1C
NAMES = {4: 'DISP', 8: 'OK', 9: '上', 10: '下', 11: '左', 12: '右', 27: 'Fn', 29: 'ADJ右', 30: 'ADJ按', 31: 'ADJ左'}


def main(ids=range(1, 40)):
    e = Emu(auto_map=True, verbose=False)
    out = []
    e.stub(EMIT, lambda em: out.append(('动作', em.r(1))) or 0)
    obj = e.alloc(0x800)
    res = {}
    for i in ids:
        for kind in (2, 1):
            data = e.alloc(8)
            e.uc.mem_write(data, bytes([kind]))
            ev = e.alloc(16)
            e.uc.mem_write(ev, struct.pack('<HHII', i, 0, data, 0))
            out.clear()
            try:
                e.call(ON_EVENT, obj, ev, limit=300000)
                err = ''
            except RuntimeError as ex:
                err = ' 出错'
            res[(i, kind)] = [a for _, a in out]
            if out or i in NAMES:
                print(f'{i:3d} {NAMES.get(i, ""):<5} {"按下" if kind == 2 else "松开"}: 动作 {[hex(a) for a in res[(i, kind)]]}{err}')
    return res


if __name__ == '__main__':
    main()
