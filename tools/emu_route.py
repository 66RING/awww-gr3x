"""仿真：原厂"消息 → 负责的控制器"查找 0x5316F3B8(仓库, 消息)。

仓库是静态对象 0x55063914（0x5316F350 返回它），每格是一个懒创建的控制器指针。
这里把仓库前 0x400 字节每格填成标记值 0x0E000000+偏移，然后对每个按键消息调用查找函数，
看返回的是哪一格。取景控制器 LiveViewController 在 +4。
消息格式（第一轮推断）：类型<<24 | (0x100 + EVT_SWITCH 序号)，类型 1 松开 / 2 按下 / 4 长按? / 8 连发?
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu

ROUTE = 0x5316F3B8
EVT = ['MAIN', 'S1', 'S2', 'DISP', 'MENU', 'INFO', 'LV', 'OK', 'UP', 'DOWN', 'LEFT', 'RIGHT', 'XV', 'GREEN', 'RAW',
       'STLMOV', 'FLPOP', 'AFMOD', 'DOOR', 'USB', 'RCRELEASE', 'HDMI', 'FUNC', 'WIRELESS', 'ADJR', 'ADJP', 'ADJL',
       'PLAY', 'CONV_LENS', 'SD', 'MINIPLUG', 'FDIAL', 'RDIAL', 'MODEDIAL', 'FUNCDIAL', 'UPDOWNDIAL']
MARK = 0x0E000000


def main():
    e = Emu(auto_map=True, verbose=False)
    repo = e.alloc(0x400)
    for off in range(0, 0x400, 4):
        e.w32(repo + off, MARK + off)
    res = {}
    for kind in (2, 1, 4, 8):
        for i, n in enumerate(EVT):
            msg = (kind << 24) | (0x100 + i)
            try:
                r = e.call(ROUTE, repo, msg, limit=200000)
                res[msg] = f'仓库+{r - MARK:#x}' if MARK <= r < MARK + 0x400 else f'{r:#x}'
            except RuntimeError as ex:
                res[msg] = '出错'
            if kind == 2 or n in ('FUNC', 'DISP', 'OK', 'LEFT', 'RIGHT', 'ADJR', 'ADJP', 'ADJL'):
                print(f'{msg:#010x} {n:<10} -> {res[msg]}')
    return res


if __name__ == '__main__':
    main()
