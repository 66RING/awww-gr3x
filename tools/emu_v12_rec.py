"""V11c 版（src/v12_film.s）。V11 录像模式换卷 / 录制中不开 AWWW 的局部仿真（unicorn，原厂 RTOS + V11 追加区，原厂取主记录、写色调、取景按键处理换成记录桩）。
核对：is_recording 各情形；录像预览时 select_film / deselect_film 照常写色调；正在录制时不动；
awww_on_action：录制中按 OK 不打开、交给原厂；没录时 OK 照常走打开流程（这里只核对没交给原厂）。
用法：.venv/bin/python -I tools/emu_v11_rec.py
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_v10 import build, LAB
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn import arm_const as A

RTOS = LAB / 'work/v1.60/sections/05_RTOS.bin'
EQU = {}
for line in ((LAB / 'src/v12_film.s').read_text() + (LAB / 'src/v12_roll_equ.inc').read_text()).splitlines():
    t = line.split()
    if len(t) >= 3 and t[0] == '.equ':
        try:
            EQU[t[1].rstrip(',')] = int(t[2], 0)
        except ValueError:
            pass
H = 0x60000000
RET = H + 0x8000


def machine(base, code, movie, guard, state, has_obj=1, have_rec=True):
    u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    rt = RTOS.read_bytes()
    u.mem_map(0x53000000, (len(rt) + 0xFFFF) & ~0xFFFF)
    u.mem_write(0x53000000, rt)
    top = 0x53000000 + ((len(rt) + 0xFFFF) & ~0xFFFF)
    end = (base + len(code) + 0xFFFF) & ~0xFFF
    if end > top:
        u.mem_map(max(top, base & ~0xFFF), end - max(top, base & ~0xFFF))
    u.mem_write(base, code)
    u.mem_map(0x55000000, 0x100000)
    u.mem_map(H, 0x20000)
    u.mem_write(RET, struct.pack('<I', 0xEAFFFFFE))
    rec, ud = H + 0x1000, H + 0x3000
    u.mem_write(ud + 4, struct.pack('<I', rec))
    u.mem_write(rec + 0x44, bytes([movie]))
    u.mem_write(rec + 0x1C0, bytes([0]))
    u.mem_write(rec + 0x1C2, bytes([EQU['TONE_STD']]))
    mrec = H + 0xA000                      # 录像记录对象（假），+0x1120 = 录制状态
    u.mem_write(EQU['MREC_GUARD'], struct.pack('<I', guard))
    u.mem_write(EQU['MREC_OBJ'] + 0x18, struct.pack('<I', mrec if has_obj else 0))
    u.mem_write(mrec + EQU['MREC_STATE'], struct.pack('<I', state))
    # V12 一卷 36 张：镜像有效（= 这次开机已经读过机内卷文件），按键入口不去读文件（这台假机器没有文件系统）
    u.mem_write(EQU['AW_RAM'] + EQU['RL_MIR'], struct.pack('<II', 0, EQU['RL_MMAGIC']))
    log = []

    def stub(addr, ret, name):
        def f(uc, a, sz, _):
            r = [uc.reg_read(x) for x in (A.UC_ARM_REG_R0, A.UC_ARM_REG_R1)]
            log.append((name, r[1]))
            uc.reg_write(A.UC_ARM_REG_R0, ret(uc) if callable(ret) else ret)
            uc.reg_write(A.UC_ARM_REG_PC, uc.reg_read(A.UC_ARM_REG_LR))
        u.hook_add(UC_HOOK_CODE, f, None, addr, addr)
    stub(EQU['USERDATA_GET'], ud if have_rec else 0, 'userdata')
    for k in ('TONE_STORE0',):
        def tone(uc, a, sz, _):
            r1 = uc.reg_read(A.UC_ARM_REG_R1)
            log.append(('tone', r1))
            uc.mem_write(rec + 0x1C2, bytes([r1]))
            uc.reg_write(A.UC_ARM_REG_R0, 1)
            uc.reg_write(A.UC_ARM_REG_PC, uc.reg_read(A.UC_ARM_REG_LR))
        u.hook_add(UC_HOOK_CODE, tone, None, EQU[k], EQU[k])
    stub(EQU['LIVE_HANDLER'], 0x77, 'stock_key')
    return u, log, rec


def call(u, fn, *args):
    for r, v in zip((A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3), args):
        u.reg_write(r, v)
    u.reg_write(A.UC_ARM_REG_SP, H + 0x1F000)
    u.reg_write(A.UC_ARM_REG_LR, RET)
    u.emu_start(fn, RET, count=200000)
    return u.reg_read(A.UC_ARM_REG_R0)


def main():
    base, code, syms = build(LAB / 'src/v12_film.s')
    ok = True

    def check(name, got, want):
        nonlocal ok
        good = got == want
        ok &= good
        print(('对 ' if good else '错 ') + name, got, '期望', want)

    # 原厂取单例函数 0x533E8904：标志已置时返回的就是 MREC_OBJ（核对地址没抄错）
    u, log, _ = machine(base, code, 1, 1, 0)
    check('原厂 0x533E8904 返回单例地址', hex(call(u, 0x533E8904)), hex(EQU['MREC_OBJ']))
    for movie, guard, state, has_obj, rec, want in [(0, 1, 2, 1, True, 0), (1, 0, 2, 1, True, 0), (1, 1, 0, 1, True, 0),
                                                    (1, 1, 1, 1, True, 1), (1, 1, 2, 1, True, 1), (1, 1, 3, 1, True, 1),
                                                    (1, 1, 2, 0, True, 0), (1, 1, 2, 1, False, 0)]:
        u, log, _ = machine(base, code, movie, guard, state, has_obj, rec)
        check(f'is_recording 录像{movie} 已构造{guard} 状态{state} 有记录对象{has_obj} 有主记录{rec}', call(u, syms['is_recording']), want)

    # 换卷：录像预览 → 写色调；录制中 → 不写；拍照 → 照常
    for movie, f4, film, want_tone in [(1, 0, 5, [12, 11]), (1, 2, 5, []), (0, 2, 5, [12, 11]), (1, 0, 2, [22]), (1, 2, 2, [])]:
        u, log, rec = machine(base, code, movie, 1, f4)
        call(u, syms['select_film'], film)
        tones = [v for n, v in log if n == 'tone']
        check(f'select_film({film}) 录像{movie} 录制中{f4} 写色调', tones, want_tone)
    for movie, f4, want_tone in [(1, 0, [11]), (1, 2, [])]:
        u, log, rec = machine(base, code, movie, 1, f4)
        u.mem_write(rec + 0x1C2, bytes([EQU['TONE_NEGATIVE']]))
        call(u, syms['deselect_film'])
        check(f'deselect_film 录像{movie} 录制中{f4} 写色调', [v for n, v in log if n == 'tone'], want_tone)

    # 按键入口：录制中 OK → 交原厂、不打开
    u, log, _ = machine(base, code, 1, 1, 2)
    r = call(u, syms['awww_on_action'], H + 0x5000, EQU['ACT_OK'])
    check('录制中按 OK：交给原厂按键处理', [n for n, v in log if n == 'stock_key'], ['stock_key'])
    dg = EQU['AW_RAM'] + EQU['DG'] + 4 * EQU['DG_LOAD']
    check('录制中按 OK：诊断 DG_LOAD 第 30 位置 1', hex(struct.unpack('<I', u.mem_read(dg, 4))[0] & 0x40000000), hex(0x40000000))
    for st in (0, 1, 2, 3):
        u, log, _ = machine(base, code, 0, 1, st)
        check(f'rec_state 状态{st}（不看录像模式）', call(u, syms['rec_state']), st)
    print('结论：', '全部通过' if ok else '有错')
    return ok


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
