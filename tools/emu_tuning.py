"""IIIx 1.60 出图调色（R2Y 参数生成）的函数级仿真。

做法按 gr3-film-mods（MIT）FINDINGS §3–§6 的公开描述：建一个 ImageTuningStill 对象，跑它的两个初始化方法，
填 ShootingInfo 里的色调号和各项调整（默认 4 = 中间档），调用虚函数 Make，读回 info 块（R2Y 输出在 info+0x120）。
所有地址在 IIIx 1.60 RTOS 里核对过（reports/stage4-color.md）。

info 里关心的输出（相对 info）：
  CCA0  风格矩阵结果（由 FINDINGS §5 描述；这里直接比较整块）
  CSP   RGB→YCbCr 9 位矩阵 info+0x1180
  GAM   4 × 0x800 打包 gamma 表 info+0x120+0x2568…（R,G,B,Y）
  MA    MultiAxial 寄存器 info+0x120+0x100…0x6FF
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu import Emu, BSS1, align
from unicorn import arm_const as A

STILL_VT, LV_VT = 0x53DBD8A0, 0x53DBD938
STILL_MAKE, LV_MAKE = 0x536DD8F0, 0x536DDECC
INIT_A, INIT_B = 0x536DA1FC, 0x536DA62C
# 和颜色无关、要硬件或者场景统计的子模块：直接返回 0（同 FINDINGS 的做法）
SKIP = (0x536DECB4, 0x536E4634, 0x536E4DE4, 0x536E5070, 0x536E7348, 0x536EAF80, 0x536EC3E0, 0x536EB0B0, 0x536E9D1C,
        0x536B82D4, 0x5313FBB8,
        0x536C2A30)   # 取景：影调控制里取场景统计的服务（单例 +4 为空），按直方图自适应，和配方无关
DEFAULTS = {**{o: 4 for o in (0x77D, 0x77E, 0x77F, 0x780, 0x781, 0x782, 0x784, 0x787, 0x792, 0x793, 0x794)},
            0x783: 1, 0x786: 1, 0x798: 1}
INFO_LEN = 0x9000
SI_STILL = 0x71248
NAMES = {11: '标准', 12: '鲜艳', 13: '单色', 14: '柔和单色', 15: '硬调单色', 16: '高反差黑白', 17: '正片',
         18: '漂白', 19: '复古', 20: 'HDR', 21: '交叉冲洗', 22: '负片'}
# 相对 info 的偏移（FINDINGS 的偏移是相对 R2Y 块 info+0x120 的）
REGIONS = {'CCA0': (0x140, 0x152), 'CSP': (0x12A0, 0x12B2), 'MA': (0x1C0, 0x820), 'MA_CTL': (0xB20, 0xB60), 'GAM': (0x2688, 0x5088)}   # gamma：R2Y+0x2568 起 4×0x800，再加 +0x4768 起 4×0x200


def patched_rtos(patches):
    """patches: {地址: 字节}，返回改过的 RTOS 映像（只在内存里）"""
    from emu import RTOS, BASE
    b = bytearray(RTOS.read_bytes())
    for a, data in patches.items():
        b[a - BASE:a - BASE + len(data)] = data
    return bytes(b)


class Tuning:
    def __init__(self, live=False, ram_patch=None, rom_patch=None):
        self.e = e = Emu(verbose=False, cpu=A.UC_CPU_ARM_CORTEX_A15)
        if rom_patch:
            for a, data in rom_patch.items():
                try:
                    e.uc.mem_write(a, data)
                except Exception:          # RTOS 末尾之后的追加区：先映射
                    e.map(a, len(data))
                    e.uc.mem_write(a, data)
            e.uc.mem_write(0x55000000, bytes(e.uc.mem_read(0x5407B540, 0x3A080)))   # .data 重新从（改过的）ROM 复制
        top = align(BSS1)
        e.uc.mem_map(top, 0x56000000 - top)
        # 系统调用（svc，内核服务，比如取时间、锁）：记下来，返回 0，同 FINDINGS 的做法
        from unicorn import UC_HOOK_INTR
        self.svcs = []
        def intr(uc, n, _):
            self.svcs.append(n)
            uc.reg_write(A.UC_ARM_REG_R0, 0)
        e.uc.hook_add(UC_HOOK_INTR, intr)
        for a in SKIP:
            e.stub(a, lambda _: 0)
        e.stub(0, lambda _: 0)
        if ram_patch:
            for a, data in ram_patch.items():
                e.uc.mem_write(a, data)
        self.live = live
        vt = LV_VT if live else STILL_VT
        self.obj, cfg = e.alloc(0x400), e.alloc(0x1000)
        e.w32(self.obj, STILL_VT)
        e.call(INIT_A, self.obj, cfg)
        e.call(INIT_B, self.obj, cfg)
        e.w32(self.obj, vt)
        self.info, self.si = e.alloc(INFO_LEN), e.alloc(0x80000)
        e.uc.mem_write(self.info + 0x82AC, bytes([0 if live else 1]))
        e.w32(self.info + 0x82D0, self.si)

    def make(self, tone, extra=None):
        e = self.e
        st = self.si + (0 if self.live else SI_STILL)
        for o, v in DEFAULTS.items():
            e.uc.mem_write(st + o, bytes([v]))
        e.uc.mem_write(st + 0x77C, bytes([tone]))
        if extra:
            extra(e, st)
        e.asserts.clear()
        e.call(LV_MAKE if self.live else STILL_MAKE, self.obj, self.info, limit=50_000_000)
        return bytes(e.uc.mem_read(self.info, INFO_LEN))


def diff_ranges(a, b):
    out, i, n = [], 0, len(a)
    while i < n:
        if a[i] != b[i]:
            j = i
            while j < n and (a[j] != b[j] or a[j:j + 8] != b[j:j + 8]):
                j += 1
            out.append((i, j))
            i = j
        else:
            i += 1
    return out


def render_all(live=False, tones=range(11, 23), **kw):
    """每个色调用一个新对象（不受上一次 Make 的缓存影响）"""
    out = {}
    for t in tones:
        tu = Tuning(live=live, **kw)
        out[t] = (tu.make(t), list(tu.e.asserts))
    return out


if __name__ == '__main__':
    import hashlib, json
    res = {}
    for live in (False, True):
        outs = render_all(live)
        base = outs[11][0]
        tag = '取景' if live else '拍照'
        for t, (o, asserts) in outs.items():
            rs = diff_ranges(base, o)
            print(tag, t, NAMES[t], '断言', len(asserts), '与标准不同的区段', [(hex(a), b - a) for a, b in rs][:10])
            res[f'{tag}{t}'] = hashlib.sha256(o).hexdigest()
    Path('work/emu_tuning').mkdir(parents=True, exist_ok=True)
    Path('work/emu_tuning/stock.json').write_text(json.dumps(res, indent=1, ensure_ascii=False))
