"""整机冷启动仿真（第四轮）：从 BOOT 起跑，eMMC 里是用固件包拼出来的映像（tools/emmc_image.py）。

真机冷启动：芯片内的 Boot ROM 把 BOOT 装到 0x50B00000 → BOOT（核 3 主导）初始化 eMMC、读分区表、把 RTOS / SRIC / 命令表 /
调整数据 / Linux 装进内存，在 0x50ADF0xx 写装载标志 → 核 0..2 跳 RTOS（0x53000000），核 3 跳 Linux（0x41000000）。
这里从 BOOT 的复位向量开始（Boot ROM 那一步没有仿真，只照它的结果把 BOOT 放进内存）；核 3 到 Linux 入口就停住（Linux 不在范围内）。
其余外设沿用 emu_smp.py 的模型（GIC、节拍、SGI、I2C、串口、轮询放行），eMMC = tools/emu_sdhci.py。
用法：.venv/bin/python -I tools/emu_coldboot.py <包1> [<包2>] [--steps N]
"""
import argparse
import struct
import sys
from pathlib import Path

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gr3x_fw
from emu_smp import Machine
from emu_sdhci import Sdhci, attach
from emu_log import attach_log
from emu_usio import Usio
from emu_gpio import Gpio
from emu_subcpu import Exiu, SubCpu
from emu_hdmac import Hdmac
from emu_sric import Sric, SIO_CH as SRIC_CH
from emu_sdslot import SD_BASE, build_card
from emu_fwdec import FwDecoder
from emmc_image import build

BOOT_LOAD = 0x50B00000
BOOT_WAIT = 0x50B0261C
EMMC_BASE = 0x19120200      # BOOT 驱动（0x50B022D0）：标准 SDHCI 寄存器在 0x19120200；0x191200FC 只读一个版本号（要求 ≥ 3.00）
EMMC_VER = 0x191200FC
EMMC_PHY = 0x19120010
EMMC_TAP = 0x19120018
LINUX_ENTRY = 0x41000000


def run(pkg, steps, tick=20000, setup=None, subcpu=None, board_raw=7, m0_version=(1, 0, 0, 0), sd=True, start_factor=0, handover=None, power=None, card_pkg=None, card_files=None):
    info, data, dec = gr3x_fw.inspect(str(pkg))
    secs = {s['name']: s['body'] for s in gr3x_fw.sections(dec)}
    card, layout = build(pkg)
    m = Machine(None, tick, images=[(BOOT_LOAD, secs['BOOT'])], ncore=4, entry=BOOT_LOAD,
                mpidr_from=[(0x53000000, secs['RTOS'])])
    # eMMC 中断 = GIC 308（RTOS 中断表项 0x538F924C → 入口 0x5384AD6C → 中断程序 0x53878350，读 0x19120230）。
    # BOOT 用轮询；RTOS 的 eMMC 驱动（0x538796A4）是等中断置的标志，超时 16 s。
    emmc = Sdhci(m, EMMC_BASE, card, irq=308, name='emmc')
    attach(m, emmc)
    m.cores[0].uc.mem_write(EMMC_VER, (0x00020000).to_bytes(4, 'little'))
    m.devices.append((EMMC_BASE - 0x200, EMMC_BASE + 0x100))

    # 0x19120010：PHY 寄存器的间接访问口（BOOT 0x50B026A4 / 0x50B02844）：写入 地址 | 数据<<8 | 第 24 位（写）/ 第 25 位（读），
    # 第 26 位 = 完成，16..23 位 = 读回的数据（校准寄存器 9 要第 7 位 = 锁定）。模型：立即完成；PHY 寄存器存表，没写过的读 0x80
    phy = {}

    def phy_r(uc, access, addr, sz, value, _):
        v = int.from_bytes(bytes(uc.mem_read(EMMC_PHY, 4)), 'little')
        if v & (3 << 24) and not v & (1 << 26):
            reg, dat = v & 0xFF, (v >> 8) & 0xFF
            if v & (1 << 24):
                phy[reg] = dat
            v = (v & ~(0xFF << 16)) | (1 << 26) | ((phy.get(reg, 0x80) if v & (1 << 25) else dat) << 16)
        uc.mem_write(EMMC_PHY, v.to_bytes(4, 'little'))
    for c in m.cores:
        c.uc.hook_add(UC_HOOK_MEM_READ, phy_r, None, begin=EMMC_PHY, end=EMMC_PHY + 3)

    # 0x19120018：调谐延迟档（8..13 位），第 15 位 = 更新，硬件做完自己清（BOOT 0x50B02B38）
    def tap_r(uc, access, addr, sz, value, _):
        v = int.from_bytes(bytes(uc.mem_read(EMMC_TAP, 4)), 'little')
        uc.mem_write(EMMC_TAP, (v & ~0x8000).to_bytes(4, 'little'))
    for c in m.cores:
        c.uc.hook_add(UC_HOOK_MEM_READ, tap_r, None, begin=EMMC_TAP, end=EMMC_TAP + 3)
    # SD 卡槽（0x1B020000，见 emu_sdslot.py）：sd=True 时插一张卡，根目录放被测的这个包（FWDC243B.BIN）；
    # sd=False 时不插卡（当前状态寄存器读 0）。
    sdcard = None
    if sd:
        sdcard = build_card({'FWDC243B.BIN': Path(card_pkg or pkg).read_bytes(), **(card_files or {})})   # card_pkg：卡上放别的包（如机内 V1、卡上原厂 = 刷回演练）；card_files：卡上另放的文件（V10 自动拷）
        sdc = Sdhci(m, SD_BASE, sdcard, irq=300, name='sd')   # 中断 300（入口 0x5384AC4C → 0x530A9860，读 0x1B020030/38）
        sdc.present_extra = 1 << 19
        attach(m, sdc)
        m.devices.append((SD_BASE, SD_BASE + 0x100))
    log = attach_log(m)
    # USIO 串口：通道 4 = 主 CPU 当 SPI 主机的某个外设（开机时写一串寄存器，再周期读寄存器 1/0；身份未查，回 0）；
    # 通道 6 = 副 CPU 通信（主 CPU 当从机）。见 emu_usio.py
    # 通道 6 配成主机模式时是在和 SRIC（防抖芯片）说话：见 emu_sric.py
    sric = Sric(m)
    sric.attach()
    fwdec = FwDecoder(m)                                  # 升级包硬件解压引擎（0x1B030000，中断 310），见 emu_fwdec.py
    fwdec.attach()
    usio = Usio(m, subcpu or (lambda ch, b: sric.byte(b) if ch == SRIC_CH else 0))
    usio.attach()
    dmas = [Hdmac(m, u, usio) for u in (0, 1)]        # HDMAC0/1：副 CPU 通信的接收走 HDMAC1 通道 0
    for d in dmas:
        d.attach()
    usio.dma = dmas
    gpio = Gpio(m)
    gpio.attach()
    sric.wire(gpio)
    exiu = Exiu(m)
    exiu.attach()
    m.sub = sub = SubCpu(m, gpio, exiu, usio)             # 副 CPU：握手线、通信线、外部中断，见 emu_subcpu.py
    sub.startup(m0_version, power)
    # 0x50800000 交接块：BOOT 之前那一级（掩膜 ROM，和副 CPU 握手）填的，仿真从 BOOT 起跑所以要替它填。
    # +0 = 0x5AA5A55A（副 CPU 握手成功，否则 RTOS 报 "CPU M0 HS NG"，0x536B47C8）；+4 低 8 位 = 开机原因（start factor，原始值 1..6 经 0x53D1A848 映射成 1,2,0,3,4,6；
    # 映射后 6 = AppStartUpModel 的 "Startup : Update"，0x53229174；默认填 0 = 正常开机）；
    # +8 低 4 位 = 板版本原始值，RTOS 查表 0x53D1A82C（0,3,6,9,0xC,0xF,0x10,0x11）得板版本，0 会触发
    # SystemConfig.cpp:172 断言。代码只对 3、6（早期样机）做特例，真机值未知，默认按量产板填 7 → 0x11（假设）。
    # BOOT 自己会把 +0x10/+0x20/+0x24 写成 0xFFFFFFFF（0x50B01590），不碰 +0/+8。
    if not m.mapped(0x50800000):
        m.share(0x50800000, 0x10000)
    m.cores[0].uc.mem_write(0x50800000, struct.pack('<I', 0x5AA5A55A))
    m.cores[0].uc.mem_write(0x50800004, struct.pack('<I', start_factor & 0xFF))
    m.cores[0].uc.mem_write(0x50800008, struct.pack('<I', board_raw & 0xF))
    for off, v in (handover or {}).items():            # 其余交接字（试验用），{偏移: 32 位值}
        m.cores[0].uc.mem_write(0x50800000 + off, struct.pack('<I', v & 0xFFFFFFFF))

    waits = []

    def wait_call(uc, addr, sz, c):                 # BOOT 的通用等待（地址、位、等 1 / 等 0、超时）
        from unicorn import arm_const as A
        w = (hex(uc.reg_read(A.UC_ARM_REG_R0)), hex(uc.reg_read(A.UC_ARM_REG_R1)), uc.reg_read(A.UC_ARM_REG_R2),
             hex(uc.reg_read(A.UC_ARM_REG_LR)))
        if not waits or waits[-1][0] != w:
            waits.append([w, 1])
        else:
            waits[-1][1] += 1
    for c in m.cores:
        c.uc.hook_add(UC_HOOK_CODE, wait_call, c, begin=BOOT_WAIT, end=BOOT_WAIT)

    def park(uc, addr, sz, c):
        c.error = f'停住：核 {c.id} 跳到 Linux 入口 {addr:#x}（不在仿真范围）'
        c.pc = addr
        uc.emu_stop()
    for c in m.cores:
        c.uc.hook_add(UC_HOOK_CODE, park, c, begin=LINUX_ENTRY, end=LINUX_ENTRY)
    if setup:                                       # 调试用：调用方在开跑前再挂自己的钩子
        setup(m)
    why = m.run(steps)
    flags = {hex(0x50ADF000 + 4 * i): m.u32(0x50ADF000 + 4 * i) == 0xA55A5AA5 for i in range(11)}
    return dict(label=f'{Path(pkg).parent.name}/{Path(pkg).name} ({info["sha256"][:16]})', blocks=m.n,
                unique_blocks=len(m.seen), digest=m.h.hexdigest()[:16], why=why, emmc_cmds=emmc.cmds, boot_waits_last=waits[-6:],
                emmc_first=card.log[:30], load_flags=flags, i2c=len(m.i2c_log), forced=m.forced[:12],
                cores=[dict(id=c.id, pc=hex(c.pc), blocks=c.n, idle=c.idle, err=getattr(c, 'error', None)) for c in m.cores],
                append_touched=m.touched, uart=m.uart.decode('latin-1'), firmware_log=[t for _, _, t in log], _m=m, _card=card, _emmc=emmc, _usio=usio, _gpio=gpio, _sub=sub, _exiu=exiu, _dma=dmas, _sric=sric, _sd=sdcard, _fwdec=fwdec)


# 升级开机的条件（RTOS 1.60 BootBuildPackage 0x5382208C / 0x53821D08、FwUpdate 0x53628404）：
#   · 交接块 +0xC = 0x5AA5A55A：开机原因判断走到 SearchUpdateFw，并且按"用户升级包"找（C:\FWDC*.BIN）；
#     不置这个字就不找升级包（正常开机）。谁、在什么条件下置它，在 BOOT 之前那一级，没读到（假设：真机按升级流程开机时置上）。
#   · 电源：电源选择 = 1（机身电池）、电量等级 4，否则 "update battery NG"。
UPDATE_BOOT = dict(handover={0xC: 0x5AA5A55A}, power=(1, 4))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('fw', nargs='+')
    ap.add_argument('--steps', type=int, default=20_000_000)
    ap.add_argument('--update', action='store_true', help='升级开机：见 UPDATE_BOOT')
    a = ap.parse_args()
    res = []
    for p in a.fw:
        r = run(p, a.steps, **(UPDATE_BOOT if a.update else {}))
        res.append(r)
        print({k: v for k, v in r.items() if not k.startswith('_') and k not in ('uart', 'firmware_log')})
        print('串口输出：')
        print(r['uart'])
        print('固件日志（最后 40 行）：')
        for t in r['firmware_log'][-40:]:
            print('   ', t)
    if len(res) > 1:
        print('逐块相同：', all(r['digest'] == res[0]['digest'] for r in res[1:]))
        print('串口输出相同：', all(r['uart'] == res[0]['uart'] for r in res[1:]))
        print('固件日志相同：', all(r['firmware_log'] == res[0]['firmware_log'] for r in res[1:]))
        print('追加区被碰到：', [r['append_touched'] for r in res])


if __name__ == '__main__':
    main()
