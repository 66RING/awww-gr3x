"""仿真测试：原厂按键模型 SwitchModel。

1. 在仿真里跑按键注册函数 0x5323C6D4，读出"AppEvent 编号 → 硬件码"表和每个键的行为类型；
2. 模拟按下 / 松开 Fn、OK、DISP、左、右、ADJ：调用 OnOperationSwitchMessage 0x5323B688(this, 编号, 按下=1/松开=0, 0)，
   在事件发送函数 0x5323B200(this, 编号, 事件) 入口记录发出的事件。

注意：注册函数后半段会读开机时才建好的全局对象，这里用 auto_map（空指针读到零页）把路径摸出来，
所以只用来读表和看事件，不代表整机行为。
"""
import sys
from pathlib import Path

from unicorn import UC_HOOK_CODE

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu

REGISTER = 0x5323C6D4
ON_SWITCH = 0x5323B688
SEND = 0x5323B200
EXPECT = {4: 'DISP', 8: 'OK', 9: 'UP', 10: 'DOWN', 11: 'LEFT', 12: 'RIGHT', 27: 'FUNC', 29: 'ADJR', 30: 'ADJP', 31: 'ADJL'}
NAMES = {4: 'DISP', 8: 'OK', 9: '上', 10: '下', 11: '左', 12: '右', 27: 'Fn', 29: 'ADJ右', 30: 'ADJ按', 31: 'ADJ左'}
EVT = ['MAIN', 'S1', 'S2', 'DISP', 'MENU', 'INFO', 'LV', 'OK', 'UP', 'DOWN', 'LEFT', 'RIGHT', 'XV', 'GREEN', 'RAW',
       'STLMOV', 'FLPOP', 'AFMOD', 'DOOR', 'USB', 'RCRELEASE', 'HDMI', 'FUNC', 'WIRELESS', 'ADJR', 'ADJP', 'ADJL',
       'PLAY', 'CONV_LENS', 'SD', 'MINIPLUG', 'FDIAL', 'RDIAL', 'MODEDIAL', 'FUNCDIAL', 'UPDOWNDIAL']


def main():
    e = Emu(auto_map=True, verbose=False)
    obj = e.alloc(0x1000)
    try:
        e.call(REGISTER, obj)
    except RuntimeError:
        pass                      # 后半段依赖开机状态，表在前半段已经填好
    print('编号  名字      硬件码       行为类型  对应 EVT_SWITCH')
    ok = True
    for app, name in NAMES.items():
        hw = e.u32(obj + 0xC + 4 * (app - 1))
        mode = e.uc.mem_read(obj + 0xC0 + app - 1, 1)[0]
        evt = EVT[(hw & 0xFFF) - 0x201] if 0 <= (hw & 0xFFF) - 0x201 < len(EVT) else '?'
        print(f'{app:>4}  {name:<8}  {hw:#010x}  {mode}         {evt}')
        ok &= evt == EXPECT[app]                      # 硬件码低位 - 0x201 = EVT_SWITCH 序号
    sent = []
    e.uc.hook_add(UC_HOOK_CODE, lambda uc, a, s, u: sent.append((e.r(1), e.uc.mem_read(e.r(2), 1)[0])),
                  begin=SEND, end=SEND)
    print('\n按键动作 -> 发出的事件（编号, 事件类型字节）')
    for app in (27, 8, 4):
        for press in (1, 0):
            sent.clear()
            try:
                e.call(ON_SWITCH, obj, app, press, 0, limit=200000)
            except RuntimeError:
                pass              # 事件已经发出，后面进入 UI 队列和任务调度，仿真不跟
            print(f'  {NAMES[app]:<5} {"按下" if press else "松开"}: {sent}')
            ok &= sent == [(app, 2 if press else 1)]
    print('\n结论一致' if ok else '\n有不一致')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
