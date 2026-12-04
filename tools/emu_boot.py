"""整机冷启动仿真（第一轮：差分）：原厂包和候选包各自从 RTOS 复位入口跑起来，比两边走过的路径。

做法：从固件包解出整个映像，按 BOOT 的做法把 RTOS 段装到 0x53000000，CPU 置 SVC 模式、关中断，从复位向量 0x53000000 起跑。
外设寄存器没有模型：没映射的地址第一次访问时补零页（读到 0）。跑到出错、卡死（同一段代码反复转）或步数上限为止。
两边同样的起点、同样的外设假设，记录：
  · 基本块序列的摘要（逐块地址做哈希）、走过的不同代码块数、最后停在哪里、为什么停；
  · 有没有任何读写 / 执行落到追加区（0x540B55C0 起）——开机路径碰到这里，说明这片内存有别的用途，追加代码会被覆盖或打乱开机。
差分结论只覆盖"仿真走得到的那一段开机路径"：外设读回 0 以后的分支和真机不一定一样，这一点要在报告里写清楚。
用法：.venv/bin/python -I tools/emu_boot.py <包1> [<包2> …] [--steps N]
"""
import argparse
import hashlib
import struct
import sys
from pathlib import Path

from unicorn import (Uc, UcError, UC_ARCH_ARM, UC_MODE_ARM, UC_PROT_ALL, UC_HOOK_BLOCK, UC_HOOK_MEM_UNMAPPED,
                     UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_HOOK_MEM_FETCH, UC_HOOK_INTR, UC_HOOK_CODE)
from unicorn import arm_const as A

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gr3x_fw

RTOS_LOAD = 0x53000000
APPEND_AT = 0x540B55C0


def image(path):
    info, data, dec = gr3x_fw.inspect(str(path))
    rows = {r['name']: r for r in gr3x_fw.sections(dec)}
    return rows['RTOS']['body'], info['sha256'][:16]


def run(rtos, steps, label, tick=0):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    try:
        uc.ctl_set_cpu_model(A.UC_CPU_ARM_CORTEX_A15)      # 原厂代码里有 udiv，A9 模型不认
    except Exception:
        pass
    size = (len(rtos) + 0xFFFFF) & ~0xFFFFF
    uc.mem_map(RTOS_LOAD, size, UC_PROT_ALL)
    uc.mem_write(RTOS_LOAD, rtos)
    mapped = [(RTOS_LOAD, RTOS_LOAD + size)]
    auto = []

    def unmapped(uc, access, addr, sz, value, _):
        a0 = addr & ~0xFFFF
        try:
            uc.mem_map(a0, 0x10000, UC_PROT_ALL)
        except UcError:
            return False
        auto.append(a0)
        return len(auto) < 4000
    uc.hook_add(UC_HOOK_MEM_UNMAPPED, unmapped)
    h = hashlib.sha256()
    blocks = []
    seen = set()
    order = []
    last = {}
    state = dict(n=0, stuck=None, irq_due=False, next_tick=tick or 1 << 62, ticks=0, idle_ff=0)

    def block(uc, addr, sz, _):
        state['n'] += 1
        h.update(struct.pack('<I', addr))
        if addr not in seen:
            order.append((state['n'], addr))
        seen.add(addr)
        if len(blocks) < 64:
            blocks.append(addr)
        c = last.get(addr, 0) + 1
        last[addr] = c
        if c > 3_000_000:
            state['stuck'] = addr
            uc.emu_stop()
        if state['n'] >= steps:
            uc.emu_stop()
        elif state['n'] >= state['next_tick'] and not uc.reg_read(A.UC_ARM_REG_CPSR) & 0x80:
            state['irq_due'] = True                         # 节拍到了且没关中断：停下来，在外层按 ARM 规则进 IRQ
            uc.emu_stop()
    uc.hook_add(UC_HOOK_BLOCK, block)
    # 多核开机屏障（0x5306E0F0：sev 后等其余核把 [0x5505328C] 数到 r1）：单核仿真里当作其余核已到位
    barrier = [0]

    def smp_barrier(uc, addr, sz, _):
        barrier[0] += 1
        uc.mem_write(0x5505328C, struct.pack('<I', uc.reg_read(A.UC_ARM_REG_R1)))
    uc.hook_add(UC_HOOK_CODE, smp_barrier, begin=0x5306E124, end=0x5306E124)
    touched = []
    # GIC CPU 接口（0x1D002000）：IAR(+0xC) 读出当前要处理的中断号，没有就 1023；节拍中断号 131（内核节拍函数 0x530519BC）
    GICC = 0x1D002000
    gic = dict(cur=1023, acks=0)

    def gicc_read(uc, access, addr, sz, value, _):
        if addr == GICC + 0xC:
            uc.mem_write(GICC + 0xC, struct.pack('<I', gic['cur']))
            if gic['cur'] != 1023:
                gic['acks'] += 1
            gic['cur'] = 1023
    if tick:
        try:
            uc.mem_map(0x1D000000, 0x10000, UC_PROT_ALL)
            mapped.append((0x1D000000, 0x1D010000))
        except UcError:
            pass
        uc.hook_add(UC_HOOK_MEM_READ, gicc_read, begin=GICC, end=GICC + 0xFFF)

    def take_irq(ret):
        cpsr = uc.reg_read(A.UC_ARM_REG_CPSR)
        uc.reg_write(A.UC_ARM_REG_CPSR, (cpsr & ~0x3F) | 0x12 | 0x80)   # IRQ 模式、关 IRQ、ARM 状态
        uc.reg_write(A.UC_ARM_REG_SPSR, cpsr)
        uc.reg_write(A.UC_ARM_REG_LR, ret + 4)                         # 处理程序入口先 sub lr, lr, #4
        gic['cur'] = 131
        state['ticks'] += 1
        state['next_tick'] = state['n'] + tick
        return 0x53000018

    def mem(uc, access, addr, sz, value, _):
        if len(touched) < 20:
            touched.append((access, hex(addr), hex(uc.reg_read(A.UC_ARM_REG_PC))))
    uc.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE | UC_HOOK_MEM_FETCH, mem, begin=APPEND_AT, end=RTOS_LOAD + size)
    intr = []
    pending = []
    svc_count = [0]

    def on_intr(uc, n, _):
        pc = uc.reg_read(A.UC_ARM_REG_PC)
        if n == 2:                                     # SVC：按 ARM 规则进 SVC 模式、跳向量 +8（RTOS 系统调用）
            pending.append(pc)
            svc_count[0] += 1
        else:
            intr.append((n, hex(pc)))
        uc.emu_stop()
    uc.hook_add(UC_HOOK_INTR, on_intr)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x1D3)                       # SVC，关 IRQ/FIQ
    uc.reg_write(A.UC_ARM_REG_SP, 0x54FF0000)
    why = '步数上限'
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    skipped = []
    start = RTOS_LOAD
    while True:
        try:
            uc.emu_start(start, 0xFFFFFFFF, count=0)
            if state['irq_due'] and state['stuck'] is None and state['n'] < steps and not pending:
                state['irq_due'] = False
                start = take_irq(uc.reg_read(A.UC_ARM_REG_PC))
                continue
            state['irq_due'] = False
            if pending and state['stuck'] is None and state['n'] < steps:
                ret = pending.pop()
                cpsr = uc.reg_read(A.UC_ARM_REG_CPSR)
                thumb = cpsr & 0x20
                uc.reg_write(A.UC_ARM_REG_CPSR, (cpsr & ~0x3F) | 0x13 | 0x80)   # SVC 模式、关 IRQ、ARM 状态
                uc.reg_write(A.UC_ARM_REG_SPSR, cpsr)
                uc.reg_write(A.UC_ARM_REG_LR, ret)
                start = 0x53000008
                continue
            break
        except UcError as ex:
            pc = uc.reg_read(A.UC_ARM_REG_PC)
            ins = next(md.disasm(bytes(uc.mem_read(pc, 4)), pc), None)
            # unicorn 不认的 cp15 安全态 / 调试寄存器读写：当空操作跳过（读出 0），记下来
            if ins and ins.mnemonic in ('mcr', 'mrc') and ins.op_str.startswith('p15') and len(skipped) < 200:
                if ins.mnemonic == 'mrc':
                    rd = ins.op_str.split(',')[2].strip()
                    regs = {f'r{i}': getattr(A, f'UC_ARM_REG_R{i}') for i in range(13)}
                    regs.update(sb=A.UC_ARM_REG_R9, sl=A.UC_ARM_REG_R10, fp=A.UC_ARM_REG_R11, ip=A.UC_ARM_REG_R12)
                    if rd in regs:
                        uc.reg_write(regs[rd], 0)
                skipped.append(f'{pc:#x} {ins.mnemonic} {ins.op_str}')
                start = pc + 4
                continue
            idle = ins and (ins.mnemonic == 'wfe' or bytes(uc.mem_read(pc - 4, 4)) == bytes.fromhex('02f020e3'))
            if idle and tick and not uc.reg_read(A.UC_ARM_REG_CPSR) & 0x80 and state['n'] < steps:
                state['idle_ff'] += 1                       # 空闲：快进到下一拍
                start = take_irq(pc)
                continue
            if idle:
                why = f'进入空闲循环（wfe，{pc:#x}）：所有任务都在等中断，没有定时器/中断模型就到此为止'
                state['idle'] = pc
                break
            why = f'出错：{ex}'
            break
    pc = uc.reg_read(A.UC_ARM_REG_PC)
    if state['stuck'] is not None:
        why = f'卡在 {state["stuck"]:#x}（反复执行，多半是在等外设）'
    elif intr:
        why = f'软中断/异常 {intr[0]}'
    return dict(label=label, blocks=state['n'], unique_blocks=len(seen), digest=h.hexdigest()[:16],
                pc=hex(pc), why=why, svc=svc_count[0], smp_barrier=barrier[0], ticks=state['ticks'], irq_acked=gic['acks'], idle_ff=state['idle_ff'], skipped_cp15=skipped[:8], auto_mapped=len(auto), append_touched=touched, first_blocks=[hex(b) for b in blocks[:12]], _uc=uc, _order=order)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('fw', nargs='+')
    ap.add_argument('--steps', type=int, default=3_000_000)
    ap.add_argument('--tick', type=int, default=0, help='每多少个基本块来一次 131 号节拍中断（0 = 不模拟中断）')
    a = ap.parse_args()
    res = []
    for p in a.fw:
        rtos, tag = image(p)
        r = run(rtos, a.steps, tick=a.tick, label=f'{Path(p).parent.name}/{Path(p).name} ({tag})')
        res.append(r)
        print({k: v for k, v in r.items() if not k.startswith('_')})
    if len(res) > 1:
        same = all(r['digest'] == res[0]['digest'] and r['pc'] == res[0]['pc'] for r in res[1:])
        print('开机路径（仿真走到的部分）逐块相同：', same)
        print('追加区被碰到：', [r['append_touched'] for r in res])


if __name__ == '__main__':
    main()
