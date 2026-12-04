"""V11c 版（src/v11c_film.s）。仿真测试：V11 完整固件（src/v11c_film.s；tools/emu_v11.py 复制来改，V10 那份不动）。
V11 和 V10 不同、这里跟着改的地方：质感第 5 项暗角（+0x57，四档）、V10 存的四项设置照样有效（暗角当关）、
出图任何一项开着都申请 111616 字节工作区、出图参考模型换成 tools/tex_model11.py（不再用相机方向）。
页面换成 V11 那套（work/awww_card_v11，96 页，质感五行，标记 PAGES.V11）。以下是 V10 的说明：
仿真测试：V10 完整固件（src/v10_film.s，在 tools/emu_v9.py 上改；以下说明里的“V9”项 V10 照样要过）。原说明：
V9 完整固件（src/v9_film.s + 52 卷出图 + 质感出图 + 图标改动），按真机布置（在 tools/emu_v8.py 上改）：
整个追加区装在 RTOS 末尾，RTOS 映像设成只读 + 可执行（往代码区写会直接报错），原厂代码按 tools/build_v8.py 的改动打好。
真实代码：V8 界面和挂点、质感出图（tex_fx.c 编出来的汇编）、原厂写色调函数（带钩子）、原厂读档修正、原厂恢复设置、原厂视图
（GroupView / Canvas / 重画 / SetVisible）、一级页表（RTOS 映像里的静态表）。
桩：SD 卡底层（tools/emu_sdcard.py 的 FakeCard，卡上放 work/awww_card_v11/AWWW 的 96 页，AWP2）、"全部生效"、原厂取景按键处理；
出图那边：本地时间、毫秒时钟、刷缓存、DramController 实例、operator new / delete（记下来核对）。

界面（画布逐像素和"卡上页面 + 应有的叠加图"比）：
  1. 关闭状态：OK 以外的键原样交给原厂；
  2. 主记录里有 V5D 的诊断记录（+0x76 = 0xD4）：第一次按键就整组清零，其余字节不动；
  3. 没插卡：OK 打开提示页，别的键不动，OK 关闭并吞掉松开；
  4. V7 留下的主记录（选着第 5 卷、V7 格式的收藏和质感）：OK 打开落在第 5 卷，画布 = 页面 + 空心星 + 已装卷；V7 的收藏、质感原样有效；
  5. → / ← 走完 52 卷（循环）；同时最多 2 页在内存；未装卷的卷显示灰标签；
  6. OK 装卷：胶片号、校验、"全部生效" (12,n) → (11,n)、出图色调；菜单不关、标签变绿；再按 OK 卸卷：回标准，标签变灰，菜单还开着；
     装着 A 卷时在 B 卷上 OK 直接换成 B；
  7. 理光正片 / 负片 / 高反差：OK 装卷 = 原厂色调 17 / 22 / 16，标签变绿；再 OK 卸卷 → 标准；
  8. ↑ 加星；ADJ 右 → 质感页，四项 ↑↓ 循环、档位 ←→ 循环，写进主记录 +0x55/56/61/62 并有校验；OK 不关菜单；
  9. 关于页 ↑↓ 循环；OK 不关；本机信息页盖诊断数字（16 个字，逐位核对）；ADJ 右循环到收藏页（顶栏、页码 01 / 01、星、标签）；
 10. 收藏页：←→ 只在有星的卷之间走，页码跟着变；收藏页 OK 也是装卷 / 卸卷；去掉所有星 → 收藏空页，只认 ADJ / DISP；
 11. DISP 关闭：吞掉随后的长按 / 松开，别的键清标志照常；
 12. 打开时把视图挪到根视图子表最后（另有子视图加在后面也一样）；
 13. V9 原厂 SetVisible 从外面藏菜单：打开后 HEAL_MS 内不藏（记次数、调用者），过了就照办；自己关不记；
 14. V9 菜单开着时半按 / 全按（0x05 / 0x07）：关菜单、动作原样交给原厂、不吞键；MENU / PLAY 吞掉、菜单不关；路由挂点寄存器原样交回；
 14b. V9 自我保护（路由时）：根视图里丢了 → 新建并打开；被藏 → 重显；不在最上层 → 挪上去；次数上限；超时清标志；
      关着时 DISP / 半按等清"应当开着"；AW_RAM 乱的 / 上次开机留下的不起作用；正在补救（重入）不动；
 15. 原厂菜单改色调清胶片号；关机重开胶片、收藏、质感都还在；恢复设置只作废胶片号；
 16. 质感设置被破坏（校验不对）：显示第 0 档，换档时先清零再写；
 16b. V9 录像模式：质感页 = 灰页 S0VA，↑↓←→ 不改档位；ADJ 照常切页；回到拍照模式恢复正常质感页；
 16c. V9 换页先放旧页再读：翻 52 卷、切页全程最多 1 页在内存；下一页读不到 → 按原位置重显、位置不变；
 16d. V9 AWP2 原色块头坏了（越界）：这一块和后面的不画，别的照画，不写出画布；
 17. 代码区只读、全程没被写；没有断言；页面全部释放。
质感出图（JPEG 编码前挂点，逐字节和 tools/tex_model9.py 比；诊断在 AW_RAM 的 DG 字）：
 18. 挂点：除 r1（+0xF8，原厂那条）外寄存器和标志原样交回；
 19. 四项全关 / 录像 / 没有主记录：一个字节都不动，不刷缓存、不申请内存、不计数；
 20. 各档组合（主图 4:2:2 / 4:2:0、行宽大于宽）：主图和同比例预览图 = 模型，比例不同的小图不动，行尾空白不动；
     每张图读前、写后各刷一遍 Y 和 CbCr；HDF 开着才申请 96KB 工作区并释放；诊断计数、结果 + 耗时、方向；
 21. 安全检查：回放编辑标志、请求 / 输出标志、描述符格式 / 尺寸 / 对齐 / 只读地址 / 平面重叠、预览图和主图重叠、拍摄属性在只读区：
     整张不动（或只跳过那张预览图），结果码对；工作区申请失败：HDF 跳过、别的照做；
 22. 全尺寸 6000x4000（四项全开、HDF 强）：和模型逐字节相同，记下仿真耗时。
 26. V9 同一张不重复处理（E6）：2 秒内同一块图再编码 → 整张不动、结果 E6；过了 2 秒 / 内容不同 / 记录被破坏 → 照常处理；
 27. V9 时间戳按相机方向：0..5 六个方向和模型相同；转正以后和"横拍同尺寸的图"字形逐像素相同、位置都在右下角；
 28. V9 800T / 400D 红晕：质感全关也处理（申请工作区）、= 模型、高光周围 Cr 升高；别的卷不动；4:2:0；和 HDF 同开。
出图调色（tools/emu_tuning.py，拍照和取景各一遍）：
 23. V8 补丁、没有主记录：原厂色调 0–24 逐字节相同；
 24. 第 3 / 5 / 13 / 24 / 35 / 36 / 44 / 52 卷：和完整版（默认装载地址）同条件输出逐字节相同，且和标准不同；
 25. 录像（主记录 +0x44 ≠ 0）也用胶片色（V8 的 FILM_IN_MOVIE）。
用法：.venv/bin/python -I tools/emu_v9.py [--quick]（--quick 跳过 22 的全尺寸；--ui 只跑界面）
"""
import shutil
import struct
import sys
import time
from pathlib import Path

import numpy as np
from unicorn import UC_PROT_READ, UC_PROT_EXEC, UC_HOOK_CODE
from unicorn import arm_const as A

sys.path.insert(0, str(Path(__file__).resolve().parent))
from build_v11c import blob_and_patches, ICON_DIR, AW_RAM
from emu import Emu, LAB, BASE as RTOS_BASE, align
from emu_sdcard import CARD, FakeCard
from emu_entry import CANVAS_CTOR, LIVE_HANDLER, LVC_SLOT, RES_GET, SET_SURFACE, REDRAW, W, H
from make_pages10 import decode as decode_page
from make_hint import decode as decode_hint
from design_v8 import decode_sprite
from film_order import ORDER10 as ORDER, FILMS8 as FILMS, FITTED8
import emu_tuning as T
from emu_film_tone import user_record
from film_tables import build_patch
import tex_model11 as TM

ACT = {'Fn': 0x16, 'DISP': 0x36, 'OK': 0x32, '左': 0x20, '右': 0x23, '上': 0x1A, '下': 0x1D,
       'ADJ右': 0x10, 'ADJ按': 0x0E, 'ADJ左': 0x0B, 'MENU': 0x0A}
USERDATA, GUARD, APPLY_ALL, FIXUP, REC, SAVE_LEN = 0x55063F30, 0x55063ED0, 0x532750F8, 0x53246DF8, 0xB28, 0xB26
DIAG = [0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x37, 0x3D, 0x3E, 0x3F, 0x55, 0x56, 0x57, 0x61, 0x62, 0x63, 0x69, 0x6A, 0x6B, 0x75, 0x76, 0x77]
TEX_OFFS, TEX_LEVELS = (0x55, 0x56, 0x61, 0x62, 0x57), (4, 4, 3, 8, 4)   # V11：第 5 项暗角
V7_TEX_OFFS = (0x55, 0x56, 0x57, 0x61, 0x62)
FAV_BYTES = (0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x3E, 0x3F)
CARD_SRC = LAB / 'work/awww_card_v11/AWWW'
PAGE_COUNT = 96                                  # V11：V10 的 75 + 暗角 4 + 机内非 3:2 灰显 16 + RAW 提示 1
OVBLOB = (LAB / 'src/awww10_overlay.bin').read_bytes()
OV_TAB_FAV, OV_STAR_ON, OV_STAR_OFF, OV_BADGE_ON, OV_BADGE_OFF, OV_FAV_EMPTY, OV_DIG, OV_HEX = 0, 1, 2, 3, 4, 5, 6, 46
HEX_W, DIAG_X, DIAG_Y, DIAG_DX, DIAG_DY = 10, 252, 328, 8 * 10 + 12, 20
# 视图字段（v9_film.s）
V_TAB, V_POS, V_ITEM, V_ABOUT = 0xF4, 0xF8, 0xFC, 0x100
# AW_RAM（v9_film.s）
ST_CHK, ST_FLAGS, ST_TOPEN, ST_MAGIC, DG_MAGIC_OFF, DG_MAGIC, DG_OFF = 0x00, 0x04, 0x08, 0x4157AA09, 0x0C, 0x41570D19, 0x10
HEAL_MS, HEAL_MAX = 6000, 4
(DG_OPEN, DG_ATTACH, DG_REATT, DG_RESHOW, DG_DFMT, DG_REFUSE, DG_DY, DG_DWH, DG_DS, DG_DRAW, DG_JCNT, DG_JRES, DG_DIR,
 DG_ROOT, DG_KEY, DG_COPY) = range(16)
SET_VISIBLE, ROUTE, ROUTE_CONT, NEEDS_DISPLAY = 0x533AD3C0, 0x5316F3B8, 0x5316F3BC, 0x533AD308
GROUPVIEW_CTOR = 0x53393CB4
# 出图那边的原厂函数（桩）
USERDATA_GET, DT_INST, LOCAL_TIME, NOW_MS = 0x5320B31C, 0x536BD838, 0x536B6510, 0x536AFBE4
DRAM_INST, CACHE_FLUSH, OP_NEW, OP_DELETE = 0x536BBC30, 0x536BBC3C, 0x536AF2A8, 0x536AF2E4
ORIENT_OBJ, ORIENT_GET = 0x53525D5C, 0x53547FF4
E6_OFF, E6_MAGIC = 0x50, 0x4157E609
WORK_LEN = 111616                      # V11：tex_fx11.c WORK_LEN（HDF 96KB + 暗角 / 颗粒的表）


def load_v8(e):
    """V9 追加区 + 全部补丁装进仿真，RTOS 映像设成只读 + 可执行（函数名沿用）。"""
    base, blob, pt, syms, finfo = blob_and_patches()
    end = base + len(blob)
    mapped_end = RTOS_BASE + align(len(e.rtos))
    if end > mapped_end:
        e.map(mapped_end, align(end) - mapped_end)
    e.uc.mem_write(base, blob)
    for a, b in pt.items():
        e.uc.mem_write(a, b)
    e.uc.mem_protect(RTOS_BASE, align(end) - RTOS_BASE, UC_PROT_READ | UC_PROT_EXEC)
    return base, blob, pt, syms, finfo


def put(out, k, at=None):
    x, y, rgb = decode_sprite(OVBLOB, k)
    if at:
        x, y = at
    out[y:y + rgb.shape[0], x:x + rgb.shape[1], :3] = rgb
    out[y:y + rgb.shape[0], x:x + rgb.shape[1], 3] = 255


# =====================================================================================================================
def ui_checks(report):
    folder = CARD / 'AWWW'
    if folder.exists():
        shutil.rmtree(folder)
    e = Emu(verbose=False, fast=True)
    base, blob, pt, syms, finfo = load_v8(e)
    end = base + len(blob)
    fsyms = finfo['syms']

    card = FakeCard(e)
    internal = LAB / 'work/emu/internal'                 # V10：机内存储 I:（每次从空开始）
    if internal.exists():
        shutil.rmtree(internal)
    internal.mkdir(parents=True)
    card.internal = internal
    holder = e.alloc(8)
    e.w32(holder + 4, card.res)
    e.stub(RES_GET, lambda em: holder)
    stock = []
    e.stub(LIVE_HANDLER, lambda em: stock.append(em.r(1)) or 1)
    applied = []

    def apply_all(em):
        r = em.u32(USERDATA + 4)
        b = bytes(em.uc.mem_read(r, 0x1C3))
        applied.append((b[0x1C2], b[5]))
        return 0
    e.stub(APPLY_ALL, apply_all)
    clock = [123_456]                                    # 原厂毫秒时钟（桩）：测试里手动往前拨
    tick = [0]                                           # V10：每读一次时钟自动往前拨多少（拷贝超时测试用）

    def now_ms(em):
        em.uc.mem_write(em.r(0), struct.pack('<Q', clock[0]))
        clock[0] += tick[0]
        return None
    e.stub(NOW_MS, now_ms)
    rng0 = np.random.default_rng(9)                      # AW_RAM 开机不初始化：放乱数据
    e.uc.mem_write(AW_RAM, bytes(rng0.integers(0, 256, 0x80, dtype=np.uint8)))
    dg = lambda i: e.u32(AW_RAM + DG_OFF + 4 * i)
    st = lambda: (e.u32(AW_RAM + ST_FLAGS), e.u32(AW_RAM + ST_TOPEN),
                  e.u32(AW_RAM + ST_CHK) == ST_MAGIC ^ e.u32(AW_RAM + ST_FLAGS) ^ e.u32(AW_RAM + ST_TOPEN))
    root = e.alloc(0x100)
    e.call(CANVAS_CTOR, root, 0, 0, W, stack_args=(H,))
    pixels = e.alloc(W * H * 4, 64)
    surf = e.alloc(0x28)
    e.uc.mem_write(surf + 2, b'\x05')
    e.w32(surf + 8, pixels)
    e.uc.mem_write(surf + 0x18, struct.pack('<6H', W, H, W, H, W, H))
    e.call(SET_SURFACE, root, surf)
    lvc = e.alloc(0x6A0)
    e.w32(lvc + 0x15C, root)
    e.w32(LVC_SLOT, lvc)
    am = e.alloc(0x800)

    rng = np.random.default_rng(8)
    e.w32(GUARD, e.u32(GUARD) | 1)
    defaults = e.alloc(REC)
    e.uc.mem_write(defaults, bytes(REC))
    e.uc.mem_write(defaults + 0x1C2, bytes([11, 0, 11, 0, 11]))
    for k in range(8):
        r = e.alloc(REC)
        e.uc.mem_write(r, bytes(e.uc.mem_read(defaults, REC)))
        e.w32(USERDATA + 4 + 4 * k, r)
    e.w32(USERDATA + 0x24, defaults)
    rec = lambda: e.u32(USERDATA + 4)
    rbyte = lambda o: bytes(e.uc.mem_read(rec() + o, 1))[0]
    wbyte = lambda o, v: e.uc.mem_write(rec() + o, bytes([v]))
    r0 = rec()
    for o in DIAG:
        e.uc.mem_write(r0 + o, bytes([int(rng.integers(1, 256))]))
    e.uc.mem_write(r0 + 0x76, b'\xD4')
    e.uc.mem_write(r0 + 5, bytes([5, 0, 0]))
    e.uc.mem_write(r0 + 0xD, bytes([0xA7, 5 ^ 0x3C, 0]))

    pages = {}

    def page(name):
        if name not in pages:
            pages[name] = decode_page((CARD_SRC / f'{name}.AWP').read_bytes())
        return pages[name]
    hint = decode_hint((LAB / 'src/awww10_hint.bin').read_bytes())

    def live():
        a = sum(1 for x in card.allocs if x[0] == '分配')
        return a - sum(1 for x in card.allocs if x[0] == '释放')
    peak = [0]

    def press(name_or_act):
        stock.clear()
        applied.clear()
        a = ACT.get(name_or_act, name_or_act)
        r = e.call(syms['awww_on_action'], am, a)
        peak[0] = max(peak[0], live())
        return r

    def screen():
        e.uc.mem_write(pixels, b'\x55' * (W * H * 4))
        e.call(REDRAW, root, limit=40_000_000)           # V11b：0x55 脏底是半透明，遮幅区每个像素都走压黑底那条路（真机只有原厂半透明像素才走）
        return np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4).copy()

    def blank():
        return not screen().any()                        # 原厂重画先把画布清零；我们不画 = 全 0

    def kids():
        k0, k1 = e.u32(root + 0xC), e.u32(root + 0x10)
        return [e.u32(p) for p in range(k0, k1, 4)]

    def view():
        for v in kids():
            if v and e.u32(v) == syms['awww_vtable']:
                return v
        return 0
    vf = lambda o: e.u32(view() + o)
    pos = lambda: vf(V_POS)
    tab = lambda: vf(V_TAB)
    film = lambda: ORDER[pos()]
    is_open = lambda: view() != 0 and bytes(e.uc.mem_read(view() + 0x9E, 1))[0] != 0
    out_tone = lambda: e.call(fsyms['film_tone_of'], 11)

    def films():
        b = bytes(e.uc.mem_read(rec(), 0x10))
        return tuple(b[5:8]), b[0xD] == 0xA7 and b[0xE] == (b[5] ^ b[6] ^ b[7] ^ 0x3C)

    def starred():
        b = bytes(e.uc.mem_read(rec(), 0x40))
        s = 0x6B
        for o in FAV_BYTES:
            s ^= b[o]
        if b[0x37] != 0x5F or b[0x3D] != s:
            return set()
        return {n for n in range(1, FILMS + 1) if b[FAV_BYTES[(n - 1) // 8]] >> ((n - 1) % 8) & 1}

    def tex():
        b = bytes(e.uc.mem_read(rec(), 0x70))
        s = 0x51
        for o in TEX_OFFS:
            s ^= b[o]
        return tuple(b[o] for o in TEX_OFFS), b[0x63] == 0x3E and b[0x69] == s

    def cur():
        """V11：理光正片 / 负片 / 高反差只有这一组胶片号也是 1 / 2 / 31（AWWW 装的）才算；原厂菜单切过去的不算"""
        (f, _, _), ok = films()
        t = rbyte(0x1C2)
        if t in (17, 22, 16):
            return f if ok and f == {17: 1, 22: 2, 16: 31}[t] else 0
        return f if (t == 11 and ok and 3 <= f <= FILMS and f != 31) else 0

    def film_exp(n=None, fav=False, k=None, m=None):
        n = n or film()
        out = page(f'R{n:02d}A').copy()
        if fav:
            put(out, OV_TAB_FAV)
            for s, v in enumerate((k // 10, k % 10, m // 10, m % 10)):
                put(out, OV_DIG + 10 * s + v)
        put(out, OV_STAR_ON if n in starred() else OV_STAR_OFF)
        put(out, OV_BADGE_ON if cur() == n else OV_BADGE_OFF)
        return out

    def about_exp(k):
        out = page(f'A0{k + 1}A').copy()
        if k == 0:
            for i in range(16):
                val = dg(i) + (i == DG_DRAW)             # 重画时先给 DG_DRAW 加一再画数字
                x, y = DIAG_X + (i & 3) * DIAG_DX, DIAG_Y + (i >> 2) * DIAG_DY
                for d in range(8):
                    put(out, OV_HEX + ((val >> (28 - 4 * d)) & 15), (x + d * HEX_W, y))
        return out

    def tex_exp():
        i = vf(V_ITEM)
        return page(f'S0{i + 1}{chr(65 + tex()[0][i] if tex()[1] else 65)}')

    def fav_empty_exp():
        out = np.full((H, W, 4), 0x55, np.uint8)
        put(out, OV_FAV_EMPTY)
        return out
    same = lambda want: np.array_equal(screen(), want)

    def idle(want):
        """什么都没变：原厂不重画（画布保持填进去的 0x55）；强制标脏重画以后仍是原来那页"""
        quiet = (screen() == 0x55).all()
        e.call(NEEDS_DISPLAY, view())
        return quiet and same(want)

    # 1
    before = bytes(e.uc.mem_read(rec(), REC))
    for name in ('Fn', '左', '右', '上', '下', 'DISP', 'MENU', 'ADJ按', 'ADJ右', 'ADJ左'):
        r = press(name)
        report(r == 1 and stock == [ACT[name]], f'1. 关闭状态 {name} 交给原厂 {[hex(x) for x in stock]}：')
    after = bytes(e.uc.mem_read(rec(), REC))
    changed = {i for i in range(REC) if before[i] != after[i]}
    # 2
    report(changed == {o for o in DIAG if before[o]} and all(after[o] == 0 for o in DIAG) and films() == ((5, 0, 0), True),
           f'2. 诊断记录整组清零：改过的字节 {sorted(hex(i) for i in changed)}，胶片号仍 {films()}：')

    # 3 没插卡
    pre3 = screen()                                      # 真机条件：取景画面已经画过很多帧（根视图不脏），第一次按 OK
    pre3b = screen()
    r = press('OK')
    s3 = np.array_equal(screen()[..., :3], hint[..., :3])
    s3a = [not pre3.any(), bool((pre3b == 0x55).all()), s3]
    moves = []
    for name in ('左', '右', '上', '下', 'ADJ右', 'ADJ左'):
        moves.append((press(name), list(stock), e.u32(view() + 0xF0)))
    press('OK')
    sc3 = screen()
    closed = not is_open() and not sc3.any()
    s3a.append(closed)
    eat = rbyte(0x2F)
    rel = (press(0x35), list(stock))
    after_rel = (press('左'), list(stock))
    report(r == 1 and s3 and all(m == (1, [], 1) for m in moves) and closed and eat == 0xE8 and rel == (1, []) and after_rel == (1, [0x20])
           and live() == 0,
           f'3. 没插卡：OK 打开提示页 {s3}，其余键不动 {all(m == (1, [], 1) for m in moves)}，OK 关闭 {closed}（吞键标志 {eat:#x}），'
           f'松开吞掉 {rel}，之后 ← 照常 {after_rel}：')
    report(all(s3a), f'3a. V9 真机条件（取景画面已画过、根视图不脏）：第一帧清屏、第二帧不重画、第一次按 OK 就画出来、关闭整屏重画不留残影 {s3a}：')

    # 插卡
    folder.mkdir(parents=True)
    for f in CARD_SRC.glob('*.AWP'):
        shutil.copy(f, folder / f.name)
    # 4：V7 留下的收藏（5 个字节 + 校验，+0x3E/3F 是 0）和质感（5 项，漏光 0）
    r = rec()
    for o in FAV_BYTES + (0x37, 0x3D, 0x57, 0x63, 0x69):
        e.uc.mem_write(r + o, b'\0')
    e.uc.mem_write(r + 0x1F, bytes([1 << 7]))                # V7 收藏第 24 卷：第 23 位 = +0x1F 的第 7 位
    s = 0x6B ^ (1 << 7)
    e.uc.mem_write(r + 0x37, bytes([0x5F]))
    e.uc.mem_write(r + 0x3D, bytes([s]))
    v7tex = dict(zip(V7_TEX_OFFS, (2, 1, 0, 1, 0)))           # 颗粒中、HDF 弱、漏光关、日期、3:2
    t = 0x51
    for o, v in v7tex.items():
        e.uc.mem_write(r + o, bytes([v]))
        t ^= v
    e.uc.mem_write(r + 0x63, bytes([0x3E]))
    e.uc.mem_write(r + 0x69, bytes([t]))
    press('OK')
    s4 = film() == 5 and tab() == 1 and is_open() and same(film_exp())
    report(s4 and live() == 1 and starred() == {24} and tex() == ((2, 1, 1, 0, 0), True),
           f'4. V7 的记录：OK 打开第 {film()} 卷（位置 {pos()}），画布 = 页面 + 空心星 + 已装卷 {s4}；收藏 {starred()}，质感 {tex()}：')

    # 5
    seen = []
    for _ in range(FILMS):
        press('右')
        seen.append(film())
    i5 = ORDER.index(5)
    want = ORDER[i5 + 1:] + ORDER[:i5 + 1]
    back = []
    for _ in range(3):
        press('左')
        back.append(film())
    s5 = same(film_exp())
    report(seen == want and back == [ORDER[i5 - 1], ORDER[i5 - 2], ORDER[i5 - 3]] and peak[0] <= 2 and s5 and cur() == 5,
           f'5. → 走完 52 卷（循环）{seen == want}，← 往回 {back}，未装卷标签 {s5}，最多同时 {peak[0]} 页：')

    # 6
    n = film()
    press('OK')
    f6, v6 = films()
    ap = list(applied)
    t6 = out_tone()
    s6a = is_open() and same(film_exp()) and cur() == n
    press('OK')
    f6b = films()
    t6b = out_tone()
    s6b = is_open() and same(film_exp()) and cur() == 0 and rbyte(0x2F) == 0
    press('OK')                                          # 再装上 n，然后到 n+1 那卷直接换
    press('右')
    n2 = film()
    press('OK')
    s6c = films()[0] == (n2, 0, 0) and out_tone() == 22 + n2 and same(film_exp()) and is_open()
    report(f6 == (n, 0, 0) and v6 and ap == [(12, n), (11, n)] and t6 == 22 + n and s6a and f6b[0] == (0, 0, 0) and t6b == 11 and s6b
           and s6c and live() == 1,
           f'6. OK 装第 {n} 卷：胶片号 {f6} 有效={v6}，"全部生效" {ap}，出图色调 {t6}，菜单开着、绿标签 {s6a}；再 OK 卸卷 {f6b[0]} '
           f'色调 {t6b}、灰标签 {s6b}；在第 {n2} 卷上 OK 直接换 {s6c}：')

    # 7
    modes = []
    for want_film, want_tone in ((1, 17), (2, 22), (31, 16)):
        while film() != want_film:
            press('右')
        press('OK')
        a = (rbyte(0x1C2), cur(), same(film_exp()), is_open())
        press('OK')
        b = (rbyte(0x1C2), cur(), is_open())
        modes.append((want_film, a, b))
    ok7 = all(a == (wt, wf, True, True) and b == (11, 0, True) for (wf, a, b), wt in zip(modes, (17, 22, 16)))
    report(ok7 and out_tone() == 11, f'7. 原厂模式（卷, 装卷后 (色调, 当前, 画面, 开着), 卸卷后 (色调, 当前, 开着)）{modes}：')

    # 8
    while film() != 13:
        press('右')
    press('上')
    star8 = starred() == {13, 24} and same(film_exp())
    press('ADJ右')
    s8 = [tab() == 2 and same(tex_exp()) and vf(V_ITEM) == 0]
    press('下')
    press('右')
    s8.append(same(page('S02C')) and tex() == ((2, 2, 1, 0, 0), True))          # HDF 弱 → 中
    press('右'); press('右')
    s8.append(same(page('S02A')) and tex() == ((2, 0, 1, 0, 0), True))          # 中 → 强 → 关（循环）
    press('左')
    s8.append(same(page('S02D')) and tex() == ((2, 3, 1, 0, 0), True))          # 关 ← 强（循环）
    press('下'); press('下')
    for _ in range(9):
        press('右')                                    # 8 档循环一圈多一格 → 4:3
    s8.append(vf(V_ITEM) == 3 and same(page('S04B')) and tex() == ((2, 3, 1, 1, 0), True))
    press('下')
    s8.append(vf(V_ITEM) == 4 and same(page('S05A')))  # V11：第 5 项暗角（关）
    press('右'); press('右')
    s8.append(same(page('S05C')) and tex() == ((2, 3, 1, 1, 2), True))      # 暗角 关 → 弱 → 中，写 +0x57、五项校验
    press('左')
    s8.append(same(page('S05B')) and tex() == ((2, 3, 1, 1, 1), True))
    press('下')
    s8.append(vf(V_ITEM) == 0 and same(page('S01C')))  # 5 项循环回颗粒（中）
    press('上')
    s8.append(vf(V_ITEM) == 4 and same(page('S05B')))
    press('上')
    s8.append(vf(V_ITEM) == 3 and same(page('S04B')))
    press('OK')
    s8.append(is_open() and idle(page('S04B')) and tex() == ((2, 3, 1, 1, 1), True) and vf(V_ITEM) == 3 and stock == [])
    report(star8 and all(s8), f'8. ↑ 加星 {star8}；质感页 五项 / 档位循环、记录、OK 不关 {s8}：')

    # 9
    press('ADJ右')
    s9 = [tab() == 3 and same(about_exp(0))]
    for name, k in (('下', 1), ('下', 2), ('下', 0), ('上', 2)):
        press(name)
        s9.append(vf(V_ABOUT) == k and same(about_exp(k)))
    press('OK')
    s9.append(is_open() and idle(about_exp(2)) and vf(V_ABOUT) == 2 and stock == [])
    press('下')
    keep9 = dg(DG_DS)
    e.w32(AW_RAM + DG_OFF + 4 * DG_DS, 0x89ABCDEF)       # 诊断数字逐位核对：随便放一个
    s9.append(same(about_exp(0)))
    e.w32(AW_RAM + DG_OFF + 4 * DG_DS, keep9)
    press('ADJ右')
    order_fav = [x for x in ORDER if x in (13, 24)]
    k13 = order_fav.index(13) + 1
    s9.append(tab() == 0 and film() == 13 and same(film_exp(fav=True, k=k13, m=2)))
    press('ADJ左')
    s9.append(tab() == 3 and same(about_exp(0)))
    press('ADJ按')
    s9.append(tab() == 0)
    report(all(s9), f'9. 关于页 ↑↓ 循环、OK 不关、本机信息诊断数字、ADJ 右到收藏页（页码 {k13:02d} / 02）、ADJ 左回关于、ADJ 按 = 下一个：{s9}：')

    # 10
    s10 = []
    press('右')
    s10.append(film() == order_fav[k13 % 2] and same(film_exp(fav=True, k=k13 % 2 + 1, m=2)))
    press('右')
    s10.append(film() == 13 and same(film_exp(fav=True, k=k13, m=2)))
    press('OK')                                          # 收藏页装卷 13
    s10.append(films()[0] == (13, 0, 0) and same(film_exp(fav=True, k=k13, m=2)) and is_open())
    press('OK')
    s10.append(films()[0] == (0, 0, 0) and is_open())
    press('上')                                          # 去掉 13 的星：留在这页、空心星
    s10.append(starred() == {24} and film() == 13 and same(film_exp(fav=True, k=0, m=1)))
    press('右')
    s10.append(film() == 24 and same(film_exp(fav=True, k=1, m=1)))
    press('上')
    s10.append(starred() == set() and same(film_exp(fav=True, k=0, m=0)))
    press('右')                                          # 一卷都没了 → 收藏空页
    s10.append(e.u32(view() + 0xF0) == 2 and same(fav_empty_exp()))
    acts = [(press(nm), list(stock)) for nm in ('上', 'OK', '左', '右', '下')]
    s10.append(all(a == (1, []) for a in acts) and e.u32(view() + 0xF0) == 2 and is_open() and starred() == set())
    press('ADJ按')
    s10.append(tab() == 1 and film() == 24 and same(film_exp()))
    press('上')                                          # 加回 24、13 的星，后面用
    while film() != 13:
        press('右')
    press('上')
    s10.append(starred() == {13, 24})
    report(all(s10) and live() == 1, f'10. 收藏页 ←→ / 页码 / OK 装卸 / 去星 / 收藏空页 / 只认 ADJ、DISP：{s10}：')

    # 11
    r = press('DISP')
    eat = rbyte(0x2F)
    rel = [(press(a), list(stock)) for a in (0x38, 0x38, 0x37)]
    nxt = (press('左'), list(stock))
    press('OK'); press('DISP')
    other = (press('右'), list(stock), rbyte(0x2F))
    report(r == 1 and eat == 0xE7 and all(x == (1, []) for x in rel) and nxt == (1, [0x20]) and other == (1, [0x23], 0) and live() == 0
           and not is_open(),
           f'11. DISP 关闭（标志 {eat:#x}），吞掉 0x38/0x38/0x37 {rel}，之后 ← 照常 {nxt}；标志下按 → 清标志并照常 {other}；在用 {live()} 页：')

    # 12 另一个子视图加在我们后面，再打开时挪回最后
    other_v = e.alloc(0x100)
    e.call(GROUPVIEW_CTOR, other_v, 0, 0, 16, stack_args=(16,))
    vt = e.u32(root)
    e.call(e.u32(vt + 0x30), root, other_v)
    order_before = kids()
    press('OK')
    order_after = kids()
    s12 = order_before[-1] == other_v and order_after[-1] == view() and sorted(order_before) == sorted(order_after) and same(film_exp())
    report(s12, f'12. 打开时挪到最上层：之前 {[hex(x) for x in order_before]} → 之后 {[hex(x) for x in order_after]}：')

    # 13 原厂 SetVisible 从外面藏菜单（V9：打开后 HEAL_MS 内不让藏）
    stk = e.alloc(16)
    e.w32(stk, 0x5320ABCD)
    e.uc.reg_write(A.UC_ARM_REG_R11, stk + 4)
    ref0 = dg(DG_REFUSE)
    dsc0 = [dg(i) for i in (DG_DFMT, DG_DY, DG_DWH)]
    clock[0] += 1000
    e.call(SET_VISIBLE, view(), 0)
    d13 = (dg(DG_REFUSE) - ref0, is_open())
    clock[0] += HEAL_MS                                  # 过了保护时间：照办
    e.uc.reg_write(A.UC_ARM_REG_R11, stk + 4)
    e.call(SET_VISIBLE, view(), 0)
    d13b = (is_open(),)
    press('OK')                                          # 重新打开（被别人关的，没有吞键标志）
    press('DISP')                                        # 自己关：不记
    press(0x37)
    d13c = (dg(DG_REFUSE) - ref0, st()[0], [dg(i) for i in (DG_DFMT, DG_DY, DG_DWH)] == dsc0)
    press('OK')
    report(d13 == (1, True) and d13b == (False,) and d13c == (1, 0, True) and is_open(),
           f'13. 打开后 1 秒外面 SetVisible(0)：没让藏 {d13[0]} 次、还开着 {d13[1]}；过了 {HEAL_MS} 毫秒照办（关了）{d13b}；'
           f'自己关不记、清标志、V10 描述符诊断字不受影响 {d13c}：')

    # 14 菜单开着时 半按 / 全按：关菜单并交给原厂；MENU / PLAY 吞掉
    s14 = []
    for act in (0x05, 0x07):
        if not is_open():
            press('OK')
            screen()                                     # 真机上打开后至少画过一帧（不画就关，原厂不重画，是仿真里的人为情况）
        r = press(act)
        scr = screen()
        d14 = (r, list(stock), is_open(), rbyte(0x2F), live(), st()[0], int((scr != 0).sum()), int((scr == 0x55).sum()))
        s14.append((hex(act), d14 == (1, [act], False, 0, 0, 0, 0, 0) or d14))
        r = press(act + 1)                               # 松开：菜单已经关了，照常交给原厂
        s14.append((hex(act + 1), r == 1 and stock == [act + 1]))
    press('OK')
    for act in (0x39, 0x3A, 0x3B, 0x0A):
        r = press(act)
        s14.append((hex(act), r == 1 and stock == [] and is_open()))
    regs = {}

    def cont(em):
        regs.update({k: em.r(k) for k in (0, 1, 2, 3)}, ip=em.uc.reg_read(A.UC_ARM_REG_IP))
        return None
    e.stub(ROUTE_CONT, cont)
    e.uc.reg_write(A.UC_ARM_REG_IP, 0x1234)
    e.call(ROUTE, 0x11111111, 0x02000101, 0x22222222)
    s14.append(('寄存器', regs == {0: 0x11111111, 1: 0x02000101, 2: 0x22222222, 3: 0x13B, 'ip': 0x1234} and is_open()))
    report(all(ok for _, ok in s14), f'14. 半按 / 全按关菜单并交给原厂、松开照常；MENU / PLAY 吞掉；路由挂点寄存器 {s14}：')

    # 14b 自我保护（路由时检查）
    route = lambda: e.call(ROUTE, 0x11111111, 0x02000150, 0)
    vt_root = e.u32(root)

    def detach(v):                                       # 模拟"根视图里没有了"：从子表摘掉，父指针清零（原厂重建根视图时就是这样丢的）
        ks = [k for k in kids() if k != v]
        k0 = e.u32(root + 0xC)
        for i, k in enumerate(ks):
            e.w32(k0 + 4 * i, k)
        e.w32(root + 0x10, k0 + 4 * len(ks))
        e.w32(v + 4, 0)
    s14b = []
    press('DISP'); press(0x37)
    press('OK')
    t_open = clock[0]
    s14b.append(('打开记下', st() == (1, t_open, True)))
    old = view()
    att0, re0 = dg(DG_ATTACH), dg(DG_REATT)
    clock[0] += 500
    detach(old)
    route()
    s14b.append(('丢了→挂回', view() not in (0, old) and is_open() and dg(DG_REATT) - re0 == 1 and dg(DG_ATTACH) - att0 == 1
                 and dg(DG_ROOT) == root and same(film_exp()) and st()[0] == 0x101))
    e.call(syms['set_page'], old, 0)                     # 孤儿的页面（真机上会漏掉；这里手动还回去，后面好数页数）
    v = view()
    e.uc.mem_write(v + 0x9E, b'\0')                      # 模拟别的途径把可见标志清了
    clock[0] += 500
    rs0 = dg(DG_RESHOW)
    route()
    s14b.append(('被藏→重显', view() == v and is_open() and dg(DG_RESHOW) - rs0 == 1 and same(film_exp()) and st()[0] == 0x201))
    e.call(e.u32(vt_root + 0x30), root, (lambda o: (e.call(GROUPVIEW_CTOR, o, 0, 0, 16, stack_args=(16,)), o)[1])(e.alloc(0x100)))
    route()
    s14b.append(('不在最上层→挪上去', kids()[-1] == v and st()[0] == 0x201))
    k0 = kids()
    route()
    s14b.append(('正常时不动', kids() == k0 and dg(DG_RESHOW) - rs0 == 1))
    for k in range(2):                                   # 还能补救 2 次（上限 HEAL_MAX = 4）
        e.uc.mem_write(v + 0x9E, b'\0')
        route()
    s14b.append(('第 3、4 次', is_open() and st()[0] == 0x401))
    e.uc.mem_write(v + 0x9E, b'\0')
    route()
    s14b.append(('满了不再补救', not is_open() and dg(DG_RESHOW) - rs0 == 3 and st()[0] == 0x401))
    clock[0] = t_open + HEAL_MS
    route()
    s14b.append(('超时清标志', st()[0] == 0 and not is_open()))
    press('OK')
    e.uc.mem_write(view() + 0x9E, b'\0')
    press('DISP')                                        # 关着（被藏了）时按 DISP：交给原厂、清标志
    s14b.append(('关着按 DISP', stock == [0x36] and st()[0] == 0))
    route()
    s14b.append(('清了就不补救', not is_open()))
    press(0x37)
    press('OK')
    e.uc.mem_write(view() + 0x9E, b'\0')
    press(0x05)                                          # 被藏时半按：交给原厂、清标志
    s14b.append(('关着半按', stock == [0x05] and st()[0] == 0))
    press(0x06)
    press('OK')
    fl, to, _ = st()
    e.w32(AW_RAM + ST_FLAGS, fl | 2)                     # 正在补救（重入）：不动
    e.w32(AW_RAM + ST_CHK, ST_MAGIC ^ (fl | 2) ^ to)
    e.uc.mem_write(view() + 0x9E, b'\0')
    route()
    s14b.append(('重入不动', not is_open()))
    for tag, (fl, to, good) in (('乱的', (0x1, clock[0], False)), ('上次开机留下的（时刻在后面）', (0x1, clock[0] + 10_000, True)),
                                ('上次开机留下的（很早以前）', (0x1, clock[0] - 100_000, True))):
        e.w32(AW_RAM + ST_FLAGS, fl)
        e.w32(AW_RAM + ST_TOPEN, to)
        e.w32(AW_RAM + ST_CHK, (ST_MAGIC ^ fl ^ to) if good else 0x12345678)
        route()
        s14b.append((tag, not is_open() and (st()[0] == 0 if good else not st()[2])))
    press('OK')
    s14b.append(('再按 OK 正常', is_open() and same(film_exp()) and st()[0] == 1))
    press('DISP'); press(0x37)
    report(all(ok for _, ok in s14b), f'14b. 自我保护 {s14b}：')

    # 15
    press('OK')
    while film() != 24:
        press('右')
    press('OK')
    press('DISP'); press(0x37)
    sel = films()
    e.call(0x5327B394, USERDATA, 12)
    e.call(0x5327B394, USERDATA, 11)
    cleared = films()
    press('OK')
    while film() != 44:
        press('右')
    press('OK')
    press('DISP'); press(0x37)
    fav_b, tex_b, films_b = starred(), tex(), films()
    saved = bytes(e.uc.mem_read(rec(), SAVE_LEN))
    new = e.alloc(REC)
    e.uc.mem_write(new, bytes(e.uc.mem_read(defaults, REC)))
    e.uc.mem_write(new, saved)
    e.stub(0x5324075C, lambda em: 0)
    e.stub(0x532419CC, lambda em: 0)
    e.call(FIXUP, USERDATA, new, 0, limit=2_000_000)
    e.w32(USERDATA + 4, new)
    kept = (starred() == fav_b, tex() == tex_b, films() == films_b == ((44, 0, 0), True), out_tone() == 22 + 44)
    try:
        e.call(syms['reset_hook'], USERDATA, limit=5_000_000)
        how = '原厂真跑'
    except RuntimeError as ex:
        how = f'原厂恢复函数跑不通（{str(ex)[:40]}），换桩'
        e.stub(0x5326CC40, lambda em: 0)
        e.call(syms['reset_hook'], USERDATA)
    reset = (films()[1] is False, out_tone() == 11, starred() == fav_b, tex() == tex_b)
    report(sel == ((24, 0, 0), True) and cleared[0] == (0, 0, 0) and all(kept) and all(reset),
           f'15. 原厂改色调清胶片号 {cleared}；关机重开（收藏, 质感, 第 44 卷, 出图）都在 {kept}；恢复设置（{how}）'
           f'（胶片作废, 出图标准, 收藏在, 质感在）{reset}：')

    # 16
    wbyte(0x69, rbyte(0x69) ^ 0xFF)
    press('OK')
    while tab() != 2:
        press('ADJ右')
    while vf(V_ITEM) != 1:
        press('下')
    s16a = same(page('S02A'))
    press('右')
    t16 = tex()
    press('DISP')
    report(s16a and t16 == ((0, 1, 0, 0, 0), True), f'16. 质感校验不对：显示第 0 档 {s16a}；换档先清零再写 {t16}：')

    # 16b 录像模式
    wbyte(0x44, 1)
    t0 = tex()
    press('OK')
    while tab() != 2:
        press('ADJ右')
    s16b = [same(page('S0VA'))]
    for k in ('上', '下', '左', '右', 'OK'):
        press(k)
    s16b += [tex() == t0, idle(page('S0VA')), is_open()]
    press('ADJ右')
    s16b.append(same(about_exp(vf(V_ABOUT))))
    press('ADJ左')
    s16b.append(same(page('S0VA')))
    press('DISP')
    wbyte(0x44, 0)
    press('OK')
    while tab() != 2:
        press('ADJ右')
    s16b.append(same(tex_exp()))
    press('右')
    s16b.append(tex() != t0 and same(tex_exp()))
    press('左')
    press('DISP')
    report(all(s16b) and live() == 0, f'16b. 录像模式质感页灰、按键不改档、ADJ 照常、回拍照恢复 {s16b}：')

    # 16e V11：机内画幅不是 3:2（主记录 +0x4C2 ≠ 0，1:1 = 3）→ 画幅一行灰（S1..）、选到画幅 = S14A、←→ 不换档；改回 3:2 恢复
    t0 = tex()
    wbyte(0x4C2, 3)
    press('OK')
    while tab() != 2:
        press('ADJ右')
    while vf(V_ITEM) != 0:
        press('下')
    lv = lambda i: chr(65 + tex()[0][i])
    s16e = [same(page(f'S11{lv(0)}'))]
    press('右')
    s16e.append(same(page(f'S11{lv(0)}')) and tex()[0][0] == (t0[0][0] + 1) % 4)     # 别的项照常换档
    press('左')
    for _ in range(3):
        press('下')
    s16e.append(vf(V_ITEM) == 3 and same(page('S14A')))
    for k in ('右', '右', '左'):
        press(k)
    s16e += [tex() == t0, idle(page('S14A')), is_open()]
    press('下')
    s16e.append(vf(V_ITEM) == 4 and same(page(f'S15{lv(4)}')))
    press('上')
    s16e.append(same(page('S14A')))
    press('DISP')
    wbyte(0x4C2, 0)
    press('OK')
    s16e.append(same(tex_exp()) and vf(V_ITEM) == 3)
    press('右')
    s16e.append(tex()[0][3] == (t0[0][3] + 1) % 8 and same(tex_exp()))
    press('左')
    press('DISP')
    s16e.append(tex() == t0)
    report(all(s16e) and live() == 0, f'16e. 机内 1:1：画幅灰、不换档、别的项照常、改回 3:2 恢复 {s16e}：')

    # 16f V11：RAW / RAW+JPEG（+0x4C0 = 1 / 2；+0x114 强制格式，3 = 不强制）→ 提示页 S0RA、按键不改档
    t0 = tex()
    f114, f4c0 = rbyte(0x114), rbyte(0x4C0)
    s16f = []
    for force, form, raw in ((3, 1, True), (3, 2, True), (3, 0, False), (0, 1, False), (1, 0, True), (2, 0, True), (9, 1, True)):
        wbyte(0x114, force)
        wbyte(0x4C0, form)
        press('OK')
        while tab() != 2:
            press('ADJ右')
        for k in ('上', '右', '左', '下', '右'):
            press(k)
        ok = same(page('S0RA')) and tex() == t0 if raw else same(tex_exp())
        press('DISP')
        if not raw:
            wbyte(0x114, 3); wbyte(0x4C0, 0)                 # 刚才换过档：复原
            b = bytearray(e.uc.mem_read(rec(), 0x70))
            sm = 0x51
            for o, v in zip(TEX_OFFS, t0[0]):
                b[o] = v
                sm ^= v
            b[0x69] = sm
            e.uc.mem_write(rec(), bytes(b))
        s16f.append(((force, form), ok))
    wbyte(0x114, f114)
    wbyte(0x4C0, f4c0)
    report(all(x[1] for x in s16f) and tex() == t0 and live() == 0, f'16f. RAW / RAW+JPEG 质感页换提示页、不改档；强制格式优先 {s16f}：')

    # 16g V11：开机加载页。开机初期（毫秒时钟 < 8000）、原厂 600 毫秒内刷新过取景时按 OK → 先挂固件里的加载页（不读页），
    # 取景刷新里只换点（400 毫秒一帧，局部重画），路由消息里（load_tick(1)）原厂安静 600 毫秒 / 停够 2500 毫秒就换菜单；OK 直接换
    PP, V_LOAD, LR_T, LR_CHK, LR_MAGIC = 0xF0, 0x110, 0x64, 0x60, 0x41571D0A
    load_pg = decode_hint((LAB / 'src/awww11_loading.bin').read_bytes())
    dots_raw = np.frombuffer((LAB / 'src/awww11_dots.bin').read_bytes(), np.uint8).reshape(3, 14, 48, 4)

    def load_exp(k):
        out = load_pg.copy()
        out[168:182, 306:354] = dots_raw[k]
        return out
    lv_refresh = lambda: e.call(0x5316D0F0, lvc)
    tick_ = lambda may: e.call(syms['load_tick'], may)
    t_save = clock[0]
    press('OK')
    while tab() != 1:
        press('ADJ右')
    press('DISP')
    s16g = []
    clock[0] = 1500
    lv_refresh()
    clock[0] = 1700
    a0 = len(card.allocs)
    press('OK')
    s16g.append(('开机初期按 OK 出加载页、不读页', vf(PP) == 5 and vf(V_LOAD) == 1 and same(load_exp(0)) and len(card.allocs) == a0))
    press(0x35)
    s16g.append(('松开 OK 不管（不重画）', vf(PP) == 5 and idle(load_exp(0))))
    clock[0] = 2150
    lv_refresh()
    s16g.append(('取景刷新里换点、不换菜单', vf(PP) == 5 and vf(V_LOAD) == 2 and same(load_exp(1))))
    clock[0] = 2560
    lv_refresh()
    s16g.append(('第三帧', vf(V_LOAD) == 3 and same(load_exp(2))))
    clock[0] = 2900
    tick_(1)
    s16g.append(('原厂刚刷新过：路由里还不换', vf(PP) == 5 and same(load_exp(0)) and vf(V_LOAD) == 1))
    clock[0] = 3200
    tick_(1)
    d = dg(8)
    s16g.append(('安静 600 毫秒：换菜单', vf(PP) > 5 and vf(V_LOAD) == 0 and same(film_exp()) and is_open()))
    s16g.append(('诊断 开机毫秒 / 停了多久 / 出过加载页', (d & 0xFFFF, (d >> 16) & 0x7FFF, d >> 31) == (1700, 1500, 1)))
    press('DISP')
    clock[0] = 3300
    lv_refresh()
    clock[0] = 3400
    press('OK')
    s16g.append(('第二次开机初期按 OK 又是加载页', vf(PP) == 5))
    press('OK')
    s16g.append(('加载页上再按 OK：直接换菜单', vf(PP) > 5 and same(film_exp()) and is_open()))
    press('DISP')
    clock[0] = 4000
    lv_refresh()
    press('OK')
    stay = []
    for t in range(4300, 7300, 300):                   # 原厂一直在刷新（每 300 毫秒）：停够 2500 毫秒才换
        clock[0] = t
        lv_refresh()
        tick_(1)
        if vf(PP) != 5:
            break
        stay.append(t)
    s16g.append(('原厂一直刷新：停够 2500 毫秒换', stay == list(range(4300, 6700, 300)) and t == 6700 and same(film_exp())))
    press('DISP')
    clock[0] = 9000
    lv_refresh()
    press('OK')
    s16g.append(('开机 8 秒后不出加载页', vf(PP) > 5 and same(film_exp()) and (dg(8) >> 31) == 0))
    press('DISP')
    clock[0] = 2000
    e.w32(AW_RAM + LR_T, 5000)
    e.w32(AW_RAM + LR_CHK, LR_MAGIC ^ 5000)
    press('OK')
    s16g.append(('上次开机留下的时刻不算', vf(PP) > 5))
    press('DISP')
    lv_refresh()
    e.w32(AW_RAM + LR_CHK, 0)
    clock[0] = 2100
    press('OK')
    s16g.append(('校验不对不算', vf(PP) > 5))
    press('DISP')
    clock[0] = t_save
    report(all(x[1] for x in s16g) and live() == 0, f'16g. 开机加载页 {s16g}：')

    # 16c 换页先放旧页；读不到
    press('OK')
    while tab() != 1:
        press('ADJ右')
    card.max_live = 1                                    # 第二块就分不出来：真先放了旧页才能翻过去
    a0 = len(card.allocs)
    s16c = []
    for _ in range(FILMS):
        press('右')
        s16c.append(same(film_exp()))
    for _ in range(4):
        press('ADJ右')
    s16c = [all(s16c), not any(x[0] == '失败' for x in card.allocs[a0:]), live() == 1]
    while tab() != 1:
        press('ADJ右')
    p1 = pos()
    gone = folder / f'R{ORDER[(p1 + 1) % FILMS]:02d}A.AWP'
    keep = gone.read_bytes()
    gone.unlink()
    press('右')
    s16c += [pos() == p1, same(film_exp()), live() == 1]
    gone.write_bytes(keep)
    card.max_live = None
    press('DISP')
    report(all(s16c) and live() == 0, f'16c. 换页先放旧页（全程 1 页）、下一页读不到按原位置重显 {s16c}：')

    # 16d AWP2 块头坏了
    name = f'R{ORDER[(p1 + 1) % FILMS]:02d}A'
    raw = bytearray((CARD_SRC / f'{name}.AWP').read_bytes())
    i = 4 + 1024
    for y in range(H):
        x = 0
        while x < W:
            x += raw[i]
            i += 2
    bad = bytearray(raw)
    struct.pack_into('<H', bad, i, 700)                  # x = 700，x + w > 720
    (folder / f'{name}.AWP').write_bytes(bytes(bad))
    cut = bytearray(raw)
    cut[i:i + 8] = bytes(8)                              # 应有的样子：只有游程
    want = decode_page(bytes(cut[:i + 8]) + bytes(len(raw) - i - 8))
    press('OK')
    while tab() != 1:
        press('ADJ右')
    press('右')
    put(want, OV_STAR_ON if ORDER[pos()] in starred() else OV_STAR_OFF)
    put(want, OV_BADGE_ON if cur() == ORDER[pos()] else OV_BADGE_OFF)
    s16d = [pos() == (p1 + 1) % FILMS, same(want)]
    press('DISP')
    (folder / f'{name}.AWP').write_bytes(bytes(raw))
    report(all(s16d) and live() == 0 and not e.asserts, f'16d. AWP2 块头越界：这块不画、别的照画 {s16d}：')


    # 18 V10 拷进相机（机主选"A 自动拷"）
    V_SRC, V_COPY, V_CFAIL = 0x104, 0x108, 0x10C
    copy_pg = decode_hint((LAB / 'src/awww10_copy.bin').read_bytes())
    fail_pg = decode_hint((LAB / 'src/awww10_fail.bin').read_bytes())
    mark = (CARD_SRC / 'PAGES.V11').read_bytes()
    all_names = sorted(p.name for p in CARD_SRC.glob('*.AWP'))
    i_files = lambda: sorted(p.name for p in internal.glob('AWWW/*'))
    reads = lambda drive, a: [x for x in card.log[a:] if x[0] == '打开' and x[2] == 1 and x[1][:2] == drive]

    def fresh():                                         # 换一个新的菜单对象（拷失败的记号跟着对象走）
        press('DISP') if is_open() else None
        press(0x37)
        v = view()
        if v:
            detach(v)

    def wipe_internal():
        if (internal / 'AWWW').exists():
            shutil.rmtree(internal / 'AWWW')
    (folder / 'PAGES.V11').write_bytes(mark)             # 卡上是完整的 V11 文件夹（带标记），机内是空的
    wipe_internal()
    fresh()
    card.max_live = 1                                    # 拷贝时内存里也只有一块
    a0 = len(card.log)
    press('OK')
    s18 = [('打开先显示拷贝页', same(copy_pg) and vf(V_COPY) == 2 and not i_files())]
    press(0x35)                                          # 松开 OK：拷贝页已经画过 → 开始拷
    ok_files = i_files() == sorted(all_names + ['PAGES.V11']) and all(
        (internal / 'AWWW' / n).read_bytes() == (CARD_SRC / n).read_bytes() for n in all_names) and \
        (internal / 'AWWW/PAGES.V11').read_bytes() == mark
    c = dg(DG_COPY)
    s18.append((f'拷完 {PAGE_COUNT} 张 + 标记，逐字节相同', ok_files))
    s18.append((f'诊断 A0 / {PAGE_COUNT} 张 / 先画过', (c & 0xFF, (c >> 8) & 0x7F, (c >> 15) & 1) == (0xA0, PAGE_COUNT, 1)))
    s18.append(('拷完显示当前标签页、以后先读机内', same(film_exp()) and vf(V_SRC) == 1 and vf(V_COPY) == 0))
    s18.append(('全程内存里最多一块', not any(x[0] == '失败' for x in card.allocs) and live() == 1))
    a1 = len(card.log)
    press('右')
    s18.append(('翻页读机内', same(film_exp()) and reads('I:', a1) and not reads('C:', a1)))
    press('DISP')
    card.card_present = False                            # 拔卡：照常打开、翻页（全部从机内读）
    press('OK')
    s18.append(('拔卡照常打开', same(film_exp()) and vf(V_SRC) == 1))
    press('右')
    fl = same(film_exp())
    press('ADJ右')
    press('下')
    tx = tab() == 2 and same(tex_exp())
    press('ADJ右')
    s18.append(('拔卡翻页 / 切页', fl and tx and tab() == 3 and same(about_exp(vf(V_ABOUT)))))
    press('DISP')
    card.card_present = True
    # 机内某页坏了 / 没了：退回读卡
    press('OK')
    while tab() != 1:
        press('ADJ右')
    nxt = f'R{ORDER[(pos() + 1) % FILMS]:02d}A.AWP'
    (internal / 'AWWW' / nxt).unlink()
    a2 = len(card.log)
    press('右')
    s18.append(('机内缺页退回读卡', same(film_exp()) and bool(reads('C:', a2))))
    (internal / 'AWWW' / nxt).write_bytes((CARD_SRC / nxt).read_bytes())
    press('DISP')
    card.max_live = None
    # 机内已经有标记：不再拷（写文件次数不变）
    w0 = getattr(card, 'writes', 0)
    fresh()
    press('OK')
    press(0x35)
    s18.append(('已在机内不再拷', getattr(card, 'writes', 0) == w0 and same(film_exp()) and vf(V_SRC) == 1))
    press('DISP')
    report(all(ok for _, ok in s18) and live() == 0, f'18. 拷进相机 {s18}：')

    # 18b 失败：机内写满 / 中途拔卡 / 超时；DISP 不拷；旧版卡（没标记）不拷
    s18b = []
    for tag, setup, code in (('写满', lambda: setattr(card, 'fail_write_at', getattr(card, 'writes', 0) + 10), 0xE2),
                             ('拔卡', lambda: setattr(card, 'pull_card_at', getattr(card, 'reads', 0) + 6), 0xE1),
                             ('超时', lambda: tick.__setitem__(0, 2000), 0xE3)):
        wipe_internal()
        fresh()
        press('OK')
        screen()                                         # 真机：按下到松开之间拷贝页画出来
        setup()
        press(0x35)
        c = dg(DG_COPY)
        good = same(fail_pg) and (c & 0xFF) == code and vf(V_CFAIL) == 1 and 'PAGES.V11' not in i_files()
        card.fail_write_at = card.pull_card_at = None
        card.card_present = True
        tick[0] = 0
        press('OK')                                      # 失败页 OK：照常从卡读
        good = good and same(film_exp()) and vf(V_SRC) == 0
        press('DISP')
        press('OK')                                      # 同一个菜单对象：不再自动重拷
        good = good and same(film_exp())
        press('DISP')
        s18b.append((tag, good, hex(c & 0xFF), (c >> 8) & 0x7F))
    wipe_internal()
    fresh()
    press('OK')
    disp = same(copy_pg)
    press('DISP')
    press(0x37)
    press('OK')
    s18b.append(('DISP 不拷、再开还是拷贝页', disp and same(copy_pg) and not i_files()))
    press('DISP')
    press(0x37)
    press('OK')                                          # 拷贝页还没画出来就松开：不拷（免得黑屏卡着）；再按 OK 才拷
    st_v = vf(V_COPY)
    press(0x35)
    early = st_v == 1 and not i_files() and vf(V_COPY) == 1
    press('OK')
    c = dg(DG_COPY)
    s18b.append(('没画出来松开不拷、按 OK 拷', early and 'PAGES.V11' in i_files() and same(film_exp())
                 and ((c & 0xFF), (c >> 15) & 1) == (0xA0, 0)))
    press('DISP')
    (folder / 'PAGES.V11').unlink()
    wipe_internal()
    fresh()
    press('OK')
    press(0x35)
    s18b.append(('旧版卡没标记：不拷、照常读卡', same(film_exp()) and not i_files() and vf(V_SRC) == 0))
    press('DISP')
    kinds = sorted({(a[3], a[2]) for a in e.asserts})    # 故障注入时原厂自己打的检查日志（非致命）：只应是写失败、读失败两种
    s18b.append(('原厂日志只有读 / 写失败', kinds == [('TryLoadBytes', 755), ('TrySave', 796)]))
    e.asserts.clear()
    report(all(x[1] for x in s18b) and live() == 0, f'18b. 拷贝失败与边界 {s18b}：')

    # 19 V10 取景遮幅（V11：纯黑不透明 0xFF010101、挂在根视图子表最后（AWWW 菜单之前）、没装 AWWW 胶片不画）
    MVT = syms['mask_vtable']

    def load_film(n):                                    # 直接写主记录：当前组（+0x1C0 = 0）装第 n 卷、色调标准
        b = bytearray(e.uc.mem_read(rec(), 0x10))
        b[5:8] = bytes([n, 0, 0])
        b[0xD] = 0xA7
        b[0xE] = n ^ 0x3C
        e.uc.mem_write(rec(), bytes(b))
        wbyte(0x1C0, 0)
        wbyte(0x1C2, 11)

    def mask_last():
        ks = [k for k in kids() if k != view()]
        return len(masks()) == 1 and ks[-1] == masks()[0]
    masks = lambda: [k for k in kids() if k and e.u32(k) == MVT]
    SND = 0x533AD2C8
    RECTS = [(0, 0, 720, 480), (40, 0, 640, 480), (120, 0, 480, 480), (0, 86, 720, 306), (0, 38, 720, 404),
             (168, 0, 384, 480), (154, 0, 410, 480), (0, 106, 720, 266)]

    def model_rect(a):                                   # tex_fx10.c active_rect 原样搬过来，核对固件里的表
        AR = [(3, 2), (4, 3), (1, 1), (47, 20), (16, 9), (4, 5), (6, 7), (65, 24)]
        x0 = y0 = 0
        aw, ah = W, H
        if a:
            rn, rd = AR[a]
            if W * rd > H * rn:
                nw = (H * rn * 2 + rd) // (2 * rd) & ~1
                if nw < W:
                    aw, x0 = nw, (W - nw) // 2 & ~1
            else:
                nh = (W * rd * 2 + rn) // (2 * rn) & ~1
                if nh < H:
                    ah, y0 = nh, (H - nh) // 2 & ~1
        return x0, y0, aw, ah

    def set_aspect(a):
        b = bytearray(e.uc.mem_read(rec(), 0x70))
        for o, v in zip(TEX_OFFS, (0, 0, 0, a, 0)):
            b[o] = v
        b[0x63] = 0x3E
        sm = 0x51
        for o in TEX_OFFS:
            sm ^= b[o]
        b[0x69] = sm
        e.uc.mem_write(rec(), bytes(b))

    def full():
        e.call(SND, root)
        return screen()

    def want_mask(a):
        x0, y0, aw, ah = RECTS[a]
        out = np.zeros((H, W, 4), np.uint8)
        if a:
            m = np.ones((H, W), bool)
            m[y0:y0 + ah, x0:x0 + aw] = False
            out[m] = (1, 1, 1, 0xFF)                     # V11：MASK_PIX 0xFF010101
        return out
    load_film(16)
    s19 = [('表 = active_rect', all(RECTS[a] == model_rect(a) for a in range(8)))]
    s19.append(('只有一个、在最后', mask_last()))
    rs = []
    for a in range(8):
        set_aspect(a)
        rs.append(np.array_equal(full(), want_mask(a)))
    s19.append(('八档整屏重画', all(rs)))
    set_aspect(3)
    wbyte(0x44, 1)
    s19.append(('录像不画', not full().any()))
    wbyte(0x44, 0)
    b63 = rbyte(0x63)
    wbyte(0x63, 0)
    s19.append(('质感记录无效不画', not full().any()))
    wbyte(0x63, b63)
    f114, f4c0 = rbyte(0x114), rbyte(0x4C0)
    wbyte(0x114, 3); wbyte(0x4C0, 2)                     # V11：RAW+JPEG → 不画遮幅
    s19.append(('RAW+JPEG 不画', not full().any()))
    wbyte(0x114, f114); wbyte(0x4C0, f4c0)
    wbyte(0x4C2, 3)                                      # V11：机内 1:1 → 不画遮幅
    s19.append(('机内 1:1 不画', not full().any()))
    wbyte(0x4C2, 0)
    s19.append(('改回 3:2 又画', np.array_equal(full(), want_mask(3))))
    load_film(0)                                         # V11：卸卷 = 原机，不画遮幅
    s19.append(('没装卷不画', not full().any()))
    wbyte(0x1C2, 17)                                     # 原厂菜单里切到正片（胶片号不是 1）：也不画
    s19.append(('原厂菜单直选的效果不画', not full().any()))
    load_film(16)
    s19.append(('装卷又画', np.array_equal(full(), want_mask(3))))
    # 局部重画：原厂图标（不透明像素）不动，原厂清出来的洞补上，中间不动，不整屏清
    full()
    px = lambda x, y: e.u32(pixels + 4 * (y * W + x))
    e.w32(pixels + 4 * (10 * W + 10), 0xFF332211)        # 遮幅区里一个原厂图标像素
    e.w32(pixels + 4 * (20 * W + 30), 0x40FFFFFF)        # 半透明的原厂像素（V11.1：压到黑底 → 0xFF404040）
    e.w32(pixels + 4 * (21 * W + 30), 0x80204080)        # 半透明 → 0xFF102040
    e.w32(pixels + 4 * (240 * W + 362), 0x40FFFFFF)      # 中间的半透明原厂像素：不动
    for y in range(50, 60):                              # 原厂清掉的一块（透明）
        for x in range(100, 140):
            e.w32(pixels + 4 * (y * W + x), 0)
    e.w32(pixels + 4 * (240 * W + 360), 0xFF00FF00)      # 中间的原厂像素
    mk = masks()[0]
    e.call(SND, mk)
    e.call(REDRAW, root)
    s19.append(('局部重画补洞、半透明压成不透明黑底、不碰不透明原厂像素', px(10, 10) == 0xFF332211 and px(30, 20) == 0xFF404040 and px(30, 21) == 0xFF102040 and px(362, 240) == 0x40FFFFFF and px(120, 55) == 0xFF010101
                and px(360, 240) == 0xFF00FF00 and px(0, 0) == 0xFF010101 and px(0, 479) == 0xFF010101 and px(5, 200) == 0))
    s19.append(('+0x40 一直是 0、脏标志清掉', bytes(e.uc.mem_read(mk + 0x40, 1))[0] == 0 and
                bytes(e.uc.mem_read(mk + 0xA0, 1))[0] == 0 and bytes(e.uc.mem_read(mk + 0xA1, 1))[0] == 0))
    # 菜单打开时画在菜单下面；菜单照常在最后；关菜单整屏重画后遮幅还在
    press('OK')
    s19.append(('菜单盖住遮幅', same(film_exp()) and kids()[-1] == view() and kids()[-2] == mk))
    # V11c：菜单开着时，下面的原厂视图自己更新（局部重画：清掉它那块再画它）不能在菜单上挖洞——菜单是叶子，每轮最后盖一遍
    s19.append(('V11c 菜单视图是叶子', bytes(e.uc.mem_read(view() + 0xA1, 1))[0] == 0))
    want_menu = film_exp()
    sv = e.alloc(0x100)                                  # 模拟菜单下面的一个原厂视图（例如水平仪），矩形 (100,100) 60x40
    e.call(GROUPVIEW_CTOR, sv, 100, 100, 60, stack_args=(40,))
    e.call(e.u32(e.u32(root) + 0x30), root, sv)
    for i, v in enumerate((100, 100, 60, 40)):          # +0x30 = 布局后的屏幕矩形（仿真里原厂布局不跑，手填；画时原厂把它抄到 +0x44 当"上次画的区域"）
        e.w32(sv + 0x30 + 4 * i, v)
    ks = kids()
    ks = [sv] + [k for k in ks if k != sv]               # 放在最前面（菜单下面）
    k0 = e.u32(root + 0xC)
    for i, k in enumerate(ks):
        e.w32(k0 + 4 * i, k)
    canvas = lambda: np.frombuffer(bytes(e.uc.mem_read(pixels, W * H * 4)), np.uint8).reshape(H, W, 4)

    def stock_rounds(leaf):
        e.uc.mem_write(view() + 0xA1, bytes([0 if leaf else 1]))
        e.call(SND, view())                              # 先让菜单完整画一遍
        e.call(REDRAW, root)
        start = int((canvas() != want_menu).any(axis=2).sum())
        out = []
        for rnd in range(3):
            e.uc.mem_write(sv + 0x40, b'\x01')           # 上次画过 → 这次脏了原厂先把它那块清成透明，再画它
            e.call(SND, sv)
            e.call(REDRAW, root)
            out.append(int((canvas() != want_menu).any(axis=2).sum()))
        return start, out
    old = stock_rounds(False)                            # 对照：菜单不是叶子（= V11 / V11b）
    new = stock_rounds(True)
    cnt = [0]
    hc = e.uc.hook_add(UC_HOOK_CODE, lambda uc, a_, s_, u_: cnt.__setitem__(0, cnt[0] + 1), None, 1, 0)
    e.uc.mem_write(sv + 0x40, b'\x01'); e.call(SND, sv); e.call(REDRAW, root)
    e.uc.hook_del(hc)
    print(f'    （V11c 菜单开着、下面一个原厂视图更新时一轮局部重画：{cnt[0]} 条指令，菜单 {film()} 号胶片页）')
    s19.append(('V11c 菜单下面的原厂视图更新三轮：菜单不缺一块（对照：非叶子时缺 60x40）',
                new == (0, [0, 0, 0]) and old == (0, [2400, 2400, 2400]), new, old))
    detach(sv)
    # V11c：菜单开着时遮幅这一遍不做（mask_fill 一次都不进）；关掉后照常
    nfill = [0]
    hk = e.uc.hook_add(UC_HOOK_CODE, lambda uc, a, sz, _: nfill.__setitem__(0, nfill[0] + 1), None, syms['mask_fill'], syms['mask_fill'])
    screen()
    open_fill = nfill[0]
    press('DISP')
    nfill[0] = 0
    s19.append(('关菜单后遮幅还在', np.array_equal(screen(), want_mask(3))))
    e.uc.hook_del(hk)
    s19.append(('V11c 菜单开着不画遮幅、关了照画', open_fill == 0 and nfill[0] > 0, open_fill, nfill[0]))
    # 根视图里丢了：按键时 / 取景控制器刷新时补挂；别的控制器刷新不挂
    detach(mk)
    other = e.alloc(0x200)
    e.call(0x5316D0F0, other)
    s19.append(('别的控制器刷新不挂', not masks()))
    e.call(0x5316D0F0, lvc)
    s19.append(('取景控制器刷新补挂', mask_last()))
    # V11：拍完回显（原厂 QuickViewController，虚表 0x53B41380）有自己的根视图：它刷新时也挂一个遮幅，画法同取景
    root2 = e.alloc(0x100)
    e.call(CANVAS_CTOR, root2, 0, 0, W, stack_args=(H,))
    pix2 = e.alloc(W * H * 4, 64)
    surf2 = e.alloc(0x28)
    e.uc.mem_write(surf2 + 2, b'\x05')
    e.w32(surf2 + 8, pix2)
    e.uc.mem_write(surf2 + 0x18, struct.pack('<6H', W, H, W, H, W, H))
    e.call(SET_SURFACE, root2, surf2)
    qv = e.alloc(0x6A0)
    e.w32(qv, 0x53B41380)
    e.w32(qv + 0x15C, root2)
    e.call(0x5316D0F0, qv)
    k2 = [e.u32(p_) for p_ in range(e.u32(root2 + 0xC), e.u32(root2 + 0x10), 4)]
    m2 = [k for k in k2 if k and e.u32(k) == MVT]
    e.call(0x5316D0F0, qv)                               # 再刷新一次：不重复挂
    k2b = [e.u32(p_) for p_ in range(e.u32(root2 + 0xC), e.u32(root2 + 0x10), 4)]
    e.uc.mem_write(pix2, b'\x55' * (W * H * 4))
    e.call(SND, root2)
    e.call(REDRAW, root2)
    shot2 = np.frombuffer(bytes(e.uc.mem_read(pix2, W * H * 4)), np.uint8).reshape(H, W, 4)
    s19.append(('回显控制器刷新挂上、画法同取景', len(m2) == 1 and k2 and k2[-1] == m2[0] and k2b == k2
                and np.array_equal(shot2, want_mask(3)) and mask_last()))
    detach(masks()[0])
    press('左')
    s19.append(('按键补挂', mask_last() and stock == [0x20]))
    # 卸卷后从"画过"到"不该画"：遮幅区擦回透明（V11 擦除路径），原厂像素不动
    full()
    e.w32(pixels + 4 * (10 * W + 10), 0xFF332211)
    load_film(0)
    e.call(SND, masks()[0])
    e.call(REDRAW, root)
    s19.append(('卸卷后擦掉遮幅、不碰原厂像素', px(0, 0) == 0 and px(0, 479) == 0 and px(10, 10) == 0xFF332211))
    set_aspect(0)
    report(all(x[1] for x in s19) and live() == 0, f'19. 取景遮幅 {s19}：')

    report(not e.asserts and live() == 0,
           f'17. 代码区只读全程没被写；追加 {len(blob)} 字节（{base:#x}..{end:#x}），出图调色在 {finfo["base"]:#x}；断言={e.asserts}，在用 {live()} 页：')
    return syms, finfo


# =====================================================================================================================
class TexRig:
    """质感出图：一台只跑 JPEG 编码前挂点的仿真机。"""

    def __init__(self):
        self.e = e = Emu(verbose=False, fast=True, cpu=A.UC_CPU_ARM_CORTEX_A7)
        self.base, self.blob, _, self.syms, _ = load_v8(e)
        self.tabs = TM.load_tables()
        self.flushes, self.news, self.dels = [], [], []
        self.fail_new = False
        self.time = (2026, 11, 27, 21, 7, 42, 315)
        self.clock = 100000
        self.ms = [self.clock, self.clock + 437]
        self.dir, self.film = 0, 0
        self.orient_calls = 0
        omodel = e.alloc(16)
        oobj = e.alloc(16)
        e.w32(oobj, omodel)

        def orient_obj(em):
            self.orient_calls += 1
            return oobj

        def orient_get(em):
            assert em.r(0) == omodel
            return self.dir
        e.stub(ORIENT_OBJ, orient_obj)
        e.stub(ORIENT_GET, orient_get)
        self.rec = e.alloc(REC)
        self.ud = e.alloc(0x40)
        e.w32(self.ud + 4, self.rec)
        self.has_rec = True
        e.stub(USERDATA_GET, lambda em: self.ud if self.has_rec else 0)
        dt = e.alloc(16)
        e.w32(dt + 4, 0xC10C)
        e.stub(DT_INST, lambda em: dt)

        def local_time(em):
            assert em.r(0) == 0xC10C
            y, mo, d, h, mi, s, ms = self.time
            em.uc.mem_write(em.r(1), struct.pack('<HBBBBBBH', y, mo, d, h, mi, s, 0, ms))
            return 0
        e.stub(LOCAL_TIME, local_time)
        self.ms_i = 0

        def now_ms(em):
            em.uc.mem_write(em.r(0), struct.pack('<Q', self.ms[min(self.ms_i, 1)]))
            self.ms_i += 1
            return None
        e.stub(NOW_MS, now_ms)
        inst = e.alloc(16)
        e.stub(DRAM_INST, lambda em: inst)

        def flush(em):
            assert em.r(0) == inst
            self.flushes.append((em.r(1), em.r(2)))
            return None
        e.stub(CACHE_FLUSH, flush)

        def new(em):
            if self.fail_new:
                self.news.append((em.r(0), 0))
                return 0
            a = em.alloc(em.r(0))
            self.news.append((em.r(0), a))
            return a
        e.stub(OP_NEW, new)
        e.stub(OP_DELETE, lambda em: self.dels.append(em.r(0)) or 0)
        # 根视图里挂一个我们的视图（诊断写在这里）
        self.view = e.alloc(0x160)
        e.w32(self.view, self.syms['awww_vtable'])
        root = e.alloc(0x40)
        kids = e.alloc(8)
        e.w32(kids, self.view)
        e.w32(root + 0xC, kids)
        e.w32(root + 0x10, kids + 4)
        lvc = e.alloc(0x200)
        e.w32(lvc + 0x15C, root)
        e.w32(LVC_SLOT, lvc)
        # 配置、拍摄属性、请求、输出结构
        self.cfg = e.alloc(0x60)
        self.prop = e.alloc(0xB50)
        self.req = e.alloc(0x20)
        self.out = e.alloc(0x20)
        e.uc.mem_write(self.req + 0xC, b'\1\5')
        e.uc.mem_write(self.out + 0x10, b'\1')
        e.w32(self.cfg + 0x34, self.prop)
        e.w32(self.cfg + 0x38, self.req)
        e.w32(self.cfg + 0x4C, self.out)
        self.set_levels((0, 0, 0, 0))
        self.set_film(16)                                # V11：没装 AWWW 胶片不出质感，默认装一卷拟合胶片
        self.mark = e.heap                               # 之后的图每轮从这里重新分配（仿真堆只有 128MB）

    def clear(self):
        self.e.heap = self.mark

    def set_levels(self, lv, movie=0, valid=True):
        e = self.e
        lv = tuple(lv) + (0,) * (5 - len(lv))             # V11：四项的写法 = 暗角关
        b = bytearray(e.uc.mem_read(self.rec, 0x70))
        s = 0x51
        for o, v in zip(TEX_OFFS, lv):
            b[o] = v
            s ^= v
        b[0x63] = 0x3E
        b[0x69] = s if valid else s ^ 1
        b[0x44] = movie
        e.uc.mem_write(self.rec, bytes(b))

    def set_film(self, n):
        """主记录里装第 n 卷（cur 槽 0、色调标准；0 = 不装）"""
        e = self.e
        self.film = n
        e.uc.mem_write(self.rec + 5, bytes([n, 0, 0]))
        e.uc.mem_write(self.rec + 0xD, bytes([0xA7 if n else 0, (n ^ 0x3C) & 0xFF]))
        e.uc.mem_write(self.rec + 0x1C0, bytes([0]))
        e.uc.mem_write(self.rec + 0x1C2, bytes([11, 0, 11, 0, 11, 0]))

    def dg(self, i):
        """AW_RAM 诊断字（魔数不对 = 0）"""
        if self.e.u32(AW_RAM + DG_MAGIC_OFF) != DG_MAGIC:
            return 0
        return self.e.u32(AW_RAM + DG_OFF + 4 * i)

    def res(self):
        return self.dg(DG_JRES) & 0xFFFF

    def image(self, w, h, fmt, stride=None, seed=0, kind='photo', off=0):
        """在仿真堆里放一张图：描述符 + Y + CbCr；行尾空白和两头填花样，用来查有没有写出界。
        off：V10，Y / CbCr 地址都比 16 对齐处多偏这么多字节（机内 1:1、裁切变焦时原厂从整幅中间切一块，地址不是 16 的倍数）"""
        e = self.e
        s = stride or w
        ch = h if fmt == 1 else h // 2
        rng = np.random.default_rng(seed)
        yy, xx = np.mgrid[0:h, 0:w]
        Y = (40 + 150 * (xx / w) * (0.5 + 0.5 * np.sin(yy / max(h, 1) * 6.3)) + rng.normal(0, 6, (h, w)))
        for _ in range(12):                              # 亮点，给 HDF
            cx, cy, r = rng.integers(0, w), rng.integers(0, h), rng.integers(4, max(6, w // 25))
            Y += 120 * np.exp(-((xx - cx) ** 2 + (yy - cy) ** 2) / (2.0 * r * r))
        Y = np.clip(Y, 0, 255).astype(np.uint8)
        C = np.clip(128 + rng.normal(0, 18, (ch, w)), 0, 255).astype(np.uint8)
        pad = 64
        ya = e.alloc(s * h + 2 * pad + off, 16) + pad + off
        ca = e.alloc(s * ch + 2 * pad + off, 16) + pad + off
        fill = bytes(rng.integers(0, 256, 4096, dtype=np.uint8))
        e.uc.mem_write(ya - pad, (fill * (1 + (s * h + 2 * pad) // 4096))[:s * h + 2 * pad])
        e.uc.mem_write(ca - pad, (fill * (1 + (s * ch + 2 * pad) // 4096))[:s * ch + 2 * pad])
        for r in range(h):
            e.uc.mem_write(ya + r * s, Y[r].tobytes())
        for r in range(ch):
            e.uc.mem_write(ca + r * s, C[r].tobytes())
        d = e.alloc(0x20)
        e.uc.mem_write(d, bytes([fmt]))
        e.w32(d + 4, ya)
        e.w32(d + 8, ca)
        e.uc.mem_write(d + 0x10, struct.pack('<3H', w, h, s))
        return dict(d=d, y=ya, c=ca, w=w, h=h, s=s, fmt=fmt, ch=ch, pad=pad,
                    Y=Y, C=C, rawY=self.raw(ya - pad, s * h + 2 * pad), rawC=self.raw(ca - pad, s * ch + 2 * pad))

    def raw(self, a, n):
        return bytes(self.e.uc.mem_read(a, n))

    def planes(self, im):
        """→ (Y, C, 行尾和两头是否原样)"""
        s, h, ch, w, pad = im['s'], im['h'], im['ch'], im['w'], im['pad']
        ry = np.frombuffer(self.raw(im['y'] - pad, s * h + 2 * pad), np.uint8)
        rc = np.frombuffer(self.raw(im['c'] - pad, s * ch + 2 * pad), np.uint8)
        oy = np.frombuffer(im['rawY'], np.uint8)
        oc = np.frombuffer(im['rawC'], np.uint8)
        Y = ry[pad:pad + s * h].reshape(h, s)
        C = rc[pad:pad + s * ch].reshape(ch, s)
        keep = (np.array_equal(ry[:pad], oy[:pad]) and np.array_equal(ry[pad + s * h:], oy[pad + s * h:])
                and np.array_equal(rc[:pad], oc[:pad]) and np.array_equal(rc[pad + s * ch:], oc[pad + s * ch:])
                and np.array_equal(Y[:, w:], oy[pad:pad + s * h].reshape(h, s)[:, w:])
                and np.array_equal(C[:, w:], oc[pad:pad + s * ch].reshape(ch, s)[:, w:]))
        return Y[:, :w].copy(), C[:, :w].copy(), keep

    def unchanged(self, im):
        return self.raw(im['y'] - im['pad'], len(im['rawY'])) == im['rawY'] and self.raw(im['c'] - im['pad'], len(im['rawC'])) == im['rawC']

    def model(self, im, lv, main_w, work_ok=True, src=None):
        Y, C = (src or im)['Y'].copy(), (src or im)['C'].copy()
        a = 256 if im['w'] == main_w else TM.a256_of(im['w'], main_w)
        lv = tuple(lv) + (0,) * (5 - len(lv))
        TM.process(Y, C, im['fmt'], lv, self.time, a, TM.seed_of(self.time), self.tabs, work_ok=work_ok,
                   film=self.film)
        return Y, C

    def run(self, imgs, limit=3_000_000_000, adv=10000):
        """adv：这次之后毫秒时钟往前走多少（默认 10 秒，超过 E6 的 2 秒窗口）"""
        self.ms = [self.clock, self.clock + 437]
        self.clock += adv
        """imgs = [主图, +0x40, +0x44, +0x48]（None = 0）；走挂点 jpeg_hook（r4 = 配置）。→ (寄存器前后, 标志前后)"""
        e = self.e
        for k, im in enumerate(imgs):
            e.w32(self.cfg + 0x3C + 4 * k, im['d'] if im else 0)
        self.flushes.clear()
        self.news.clear()
        self.dels.clear()
        self.ms_i = 0
        vals = {k: 0x10101010 * (k + 1) & 0xFFFFFFFF for k in range(13)}
        vals[4] = self.cfg
        for k, v in vals.items():
            if k > 3:
                e.uc.reg_write(getattr(A, f'UC_ARM_REG_R{k}'), v)
        cpsr = e.uc.reg_read(A.UC_ARM_REG_CPSR)
        e.uc.reg_write(A.UC_ARM_REG_CPSR, (cpsr & 0x0FFFFFFF) | 0xA0000000)
        flags_in = e.uc.reg_read(A.UC_ARM_REG_CPSR) >> 28
        e.call(self.syms['jpeg_hook'], vals[0], vals[1], vals[2], vals[3], limit=limit)
        got = {k: e.r(k) for k in range(13)}
        flags_out = e.uc.reg_read(A.UC_ARM_REG_CPSR) >> 28
        want = dict(vals)
        want[1] = (vals[1] + 0xF8) & 0xFFFFFFFF
        return got == want, (flags_in, flags_out)

    def vf(self, o):
        return self.e.u32(self.view + o)


def tex_checks(report, full=True):
    rig = TexRig()
    e = rig.e
    tabs = rig.tabs
    main = rig.image(960, 640, 1, stride=976, seed=1)
    sub = rig.image(480, 320, 1, seed=2)
    thumb = rig.image(320, 240, 1, seed=3)              # 4:3，和主图比例不同：不动
    imgs = [main, sub, thumb, None]

    # 18 + 19：全关
    regs_ok, flags = rig.run(imgs)
    untouched = all(rig.unchanged(i) for i in (main, sub, thumb))
    report(regs_ok and flags == (0xA, 0xA), f'18. 挂点寄存器原样（r1 + 0xF8）{regs_ok}，标志 {flags}：')
    s19 = [untouched and not rig.flushes and not rig.news and rig.dg(DG_JCNT) == 0]
    rig.set_levels((3, 3, 2, 3), movie=1)
    rig.run(imgs)
    s19.append(all(rig.unchanged(i) for i in (main, sub, thumb)) and not rig.flushes and not rig.news and rig.dg(DG_JCNT) == 0)
    rig.set_levels((3, 3, 2, 3))
    rig.has_rec = False
    rig.run(imgs)
    rig.has_rec = True
    s19.append(all(rig.unchanged(i) for i in (main, sub, thumb)) and not rig.flushes and not rig.news and rig.dg(DG_JCNT) == 0)
    rig.set_levels((3, 3, 2, 3), valid=False)          # 校验不对 = 全关
    rig.run(imgs)
    s19.append(all(rig.unchanged(i) for i in (main, sub, thumb)) and not rig.flushes and rig.dg(DG_JCNT) == 0)
    report(all(s19), f'19. 四项全关 / 录像 / 没有主记录 / 质感校验不对：一个字节都不动、不刷、不申请、不计数 {s19}：')

    # 20：各档组合
    combos = [(1, 0, 0, 0), (2, 0, 0, 0), (3, 0, 0, 0), (0, 1, 0, 0), (0, 2, 0, 0), (0, 3, 0, 0), (0, 0, 1, 0), (0, 0, 2, 0)]
    combos += [(0, 0, 0, a) for a in range(1, 8)]
    combos += [(3, 3, 2, 3), (2, 1, 1, 5), (1, 2, 2, 7), (3, 3, 2, 0), (2, 2, 1, 6)]
    combos += [(0, 0, 0, 0, 1), (0, 0, 0, 0, 2), (0, 0, 0, 0, 3), (3, 3, 2, 3, 3), (2, 1, 1, 5, 2), (1, 0, 2, 2, 1)]   # V11 暗角
    bad, cnt = [], 0
    t0 = time.time()
    for ci, lv in enumerate(combos):
        rig.clear()
        rig.set_levels(lv)
        rig.time = (2026, 1 + ci % 12, 1 + ci, ci % 24, (7 * ci) % 60, (13 * ci) % 60, (97 * ci) % 1000)
        main = rig.image(960, 640, 1, stride=976, seed=10 + ci)
        sub = rig.image(480, 320, 1, seed=100 + ci)
        thumb = rig.image(320, 240, 1, seed=200 + ci)
        regs_ok, flags = rig.run([main, sub, thumb, None])
        cnt += 1
        why = []
        for im in (main, sub):
            Y, C, keep = rig.planes(im)
            mY, mC = rig.model(im, lv, 960)
            if not (np.array_equal(Y, mY) and np.array_equal(C, mC)):
                why.append(f'{im["w"]} 和模型不同 Y {int((Y != mY).sum())} C {int((C != mC).sum())}')
            if not keep:
                why.append(f'{im["w"]} 写出界')
            if np.array_equal(mY, im['Y']) and np.array_equal(mC, im['C']):
                why.append(f'{im["w"]} 模型没变化')
        if not rig.unchanged(thumb):
            why.append('比例不同的小图被动了')
        fl = [(main['y'], main['s'] * 639 + 960), (main['c'], main['s'] * 639 + 960)] * 2
        fl += [(sub['y'], 480 * 319 + 480), (sub['c'], 480 * 319 + 480)] * 2
        if rig.flushes != fl:
            why.append(f'刷缓存 {rig.flushes}')
        wn = [(WORK_LEN, rig.news[0][1])] if rig.news else ['没申请']      # V11：任何一项开着都申请工作区
        if rig.news != wn or rig.dels != [a for _, a in wn]:
            why.append(f'工作区 {rig.news} {rig.dels}')
        res = 0xA1 | (2 << 8)                             # V11：有工作区 = A1
        dexp = rig.dir if lv[2] else 0xFF
        if rig.dg(DG_JCNT) != cnt or rig.dg(DG_JRES) != (res | 437 << 16) or rig.dg(DG_DIR) != dexp:
            why.append(f'诊断 {rig.dg(DG_JCNT)} {rig.dg(DG_JRES):#x} {rig.dg(DG_DIR)}')
        if not regs_ok or flags != (0xA, 0xA):
            why.append('寄存器 / 标志')
        if why:
            bad.append((lv, why))
    # 4:2:0 主图 + 4:2:0 预览图
    for ci, lv in enumerate([(3, 3, 2, 3), (2, 1, 1, 0), (0, 0, 2, 4)]):
        rig.clear()
        rig.set_levels(lv)
        main = rig.image(1024, 576, 2, stride=1024, seed=300 + ci)
        sub = rig.image(512, 288, 2, stride=528, seed=310 + ci)
        rig.run([main, None, sub, None])
        why = []
        for im in (main, sub):
            Y, C, keep = rig.planes(im)
            mY, mC = rig.model(im, lv, 1024)
            if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep):
                why.append(f'4:2:0 {im["w"]} 不同或出界')
        if rig.flushes != [(main['y'], 1024 * 575 + 1024), (main['c'], 1024 * 287 + 1024)] * 2 + \
                [(sub['y'], 528 * 287 + 512), (sub['c'], 528 * 143 + 512)] * 2:
            why.append(f'4:2:0 刷缓存 {rig.flushes}')
        if why:
            bad.append((lv, why))
    report(not bad, f'20. {len(combos)} 种档位组合（960x640 4:2:2 行宽 976 + 480x320 预览）+ 3 种 4:2:0：主图和预览图 = 模型、'
                    f'比例不同的不动、行尾不动、刷缓存 / 工作区 / 诊断都对（{time.time() - t0:.1f} 秒）{bad or ""}：')

    # 20v V11：没装 AWWW 胶片不出质感；V10 存的四项设置（+0x57 是 V7 漏光的旧值）照样有效、暗角当关
    s20v = []
    lv = (3, 3, 2, 3, 3)
    for name, film, tone in (('没装卷', 0, 11), ('原厂菜单直选正片', 0, 17), ('正片但胶片号不是 1', 5, 17)):
        rig.clear()
        rig.set_levels(lv)
        rig.set_film(film)
        rig.e.uc.mem_write(rig.rec + 0x1C2, bytes([tone]))
        m = rig.image(960, 640, 1, seed=800)
        rig.run([m, None, None, None])
        s20v.append((name, rig.unchanged(m) and not rig.news))
    rig.clear()
    rig.set_film(1)
    rig.e.uc.mem_write(rig.rec + 0x1C2, bytes([17]))     # AWWW 里装的理光正片（胶片号 1）：出质感
    rig.set_levels(lv)
    m = rig.image(960, 640, 1, seed=801)
    rig.run([m, None, None, None])
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, lv, 960)
    s20v.append(('AWWW 装的正片出质感', np.array_equal(Y, mY) and np.array_equal(C, mC) and keep))
    rig.clear()
    rig.set_film(16)
    rig.e.uc.mem_write(rig.rec + 0x1C2, bytes([11]))
    b = bytearray(rig.e.uc.mem_read(rig.rec, 0x70))       # V10 写法：四项校验，+0x57 = 2（V7 漏光留下）
    sm = 0x51
    for o, v in zip((0x55, 0x56, 0x61, 0x62), (2, 1, 1, 3)):
        b[o] = v
        sm ^= v
    b[0x57], b[0x63], b[0x69] = 2, 0x3E, sm
    rig.e.uc.mem_write(rig.rec, bytes(b))
    m = rig.image(960, 640, 1, seed=802)
    rig.run([m, None, None, None])
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, (2, 1, 1, 3, 0), 960)
    s20v.append(('V10 四项记录：照做、暗角关', np.array_equal(Y, mY) and np.array_equal(C, mC) and keep))
    for force, form in ((3, 1), (3, 2), (1, 0)):          # RAW / RAW+JPEG / 强制 RAW：不出质感
        rig.clear()
        rig.set_levels((2, 1, 1, 3, 2))
        rig.e.uc.mem_write(rig.rec + 0x114, bytes([force]))
        rig.e.uc.mem_write(rig.rec + 0x4C0, bytes([form]))
        m = rig.image(960, 640, 1, seed=804)
        rig.run([m, None, None, None])
        s20v.append((f'RAW {force}/{form} 不出', rig.unchanged(m) and not rig.news))
    rig.e.uc.mem_write(rig.rec + 0x114, bytes([3]))
    rig.e.uc.mem_write(rig.rec + 0x4C0, bytes([0]))
    rig.clear()                                          # 机内画幅 1:1（+0x4C2 = 3）：画幅当 3:2（不裁），其余照做
    rig.set_levels((2, 1, 1, 3, 2))
    rig.e.uc.mem_write(rig.rec + 0x4C2, bytes([3]))
    m = rig.image(960, 960, 1, seed=803)
    rig.run([m, None, None, None])
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, (2, 1, 1, 0, 2), 960)
    s20v.append(('机内 1:1：不裁、其余照做', np.array_equal(Y, mY) and np.array_equal(C, mC) and keep))
    rig.e.uc.mem_write(rig.rec + 0x4C2, bytes([0]))
    report(all(x[1] for x in s20v), f'20v. V11 出质感的条件和旧记录兼容 {s20v}：')

    # 21：安全检查
    lv = (3, 3, 2, 3)
    rig.set_levels(lv)
    s21 = []

    def fresh():
        rig.clear()
        return rig.image(960, 640, 1, seed=7), rig.image(480, 320, 1, seed=8)

    def expect_skip(tag, code, setup, undo, imgs_fn=None):
        m, s = fresh()
        imgs = imgs_fn(m, s) if imgs_fn else [m, s, None, None]
        setup(m, s)
        rig.run(imgs)
        ok = rig.unchanged(m) and rig.unchanged(s) and not rig.flushes and rig.res() == code
        ok &= rig.news == [(WORK_LEN, rig.news[0][1])] and rig.dels == [rig.news[0][1]]   # HDF 开着：申请了也要还
        undo(m, s)
        s21.append((tag, ok))
    p = rig.prop
    for off in (0xAD9, 0xAE4, 0xAEE, 0xB40):
        expect_skip(f'编辑 {off:#x}', 0xE3, lambda m, s, o=off: e.uc.mem_write(p + o, b'\1'),
                    lambda m, s, o=off: e.uc.mem_write(p + o, b'\0'))
    expect_skip('请求 +0xC = 0', 0xE5, lambda m, s: e.uc.mem_write(rig.req + 0xC, b'\0'), lambda m, s: e.uc.mem_write(rig.req + 0xC, b'\1'))
    expect_skip('输出 +0x10 = 2', 0xE5, lambda m, s: e.uc.mem_write(rig.out + 0x10, b'\2'), lambda m, s: e.uc.mem_write(rig.out + 0x10, b'\1'))
    expect_skip('请求在只读区', 0xE5, lambda m, s: e.w32(rig.cfg + 0x38, 0x54000000), lambda m, s: e.w32(rig.cfg + 0x38, rig.req))
    expect_skip('属性在只读区', 0xE2, lambda m, s: e.w32(rig.cfg + 0x34, 0x54000000), lambda m, s: e.w32(rig.cfg + 0x34, p))
    expect_skip('格式 3', 0xE4, lambda m, s: e.uc.mem_write(m['d'], b'\3'), lambda m, s: None)
    expect_skip('宽 600', 0xE4, lambda m, s: e.uc.mem_write(m['d'] + 0x10, struct.pack('<H', 600)), lambda m, s: None)
    expect_skip('行宽奇数', 0xE4, lambda m, s: e.uc.mem_write(m['d'] + 0x14, struct.pack('<H', 961)), lambda m, s: None)
    expect_skip('Y 地址奇数', 0xE4, lambda m, s: e.w32(m['d'] + 4, m['y'] + 1), lambda m, s: None)
    expect_skip('CbCr 地址奇数', 0xE4, lambda m, s: e.w32(m['d'] + 8, m['c'] + 1), lambda m, s: None)
    expect_skip('Y 在只读区', 0xE4, lambda m, s: e.w32(m['d'] + 4, 0x54000000), lambda m, s: None)
    expect_skip('C 和 Y 重叠', 0xE4, lambda m, s: e.w32(m['d'] + 8, m['y'] + 960 * 320), lambda m, s: None)
    expect_skip('主图描述符 0', 0xE4, lambda m, s: None, lambda m, s: None, lambda m, s: [None, s, None, None])
    # 预览图和主图重叠：只跳过预览图
    m, s = fresh()
    e.w32(s['d'] + 4, m['y'] + 960 * 100)
    rig.run([m, s, None, None])
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, lv, 960)
    s21.append(('预览图和主图重叠', np.array_equal(Y, mY) and np.array_equal(C, mC) and keep and rig.unchanged(s)
                and rig.res() == 0x1A1))
    # 工作区申请失败：HDF 跳过，别的照做，结果 A0
    m, s = fresh()
    rig.fail_new = True
    rig.run([m, s, None, None])
    rig.fail_new = False
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, lv, 960, work_ok=False)
    s21.append(('工作区申请失败', np.array_equal(Y, mY) and np.array_equal(C, mC) and keep and rig.dels == []
                and rig.res() == 0x2A0))
    report(all(ok for _, ok in s21), f'21. 安全检查（整张不动、结果码对）{s21}：')

    # 21b V10：机内 1:1 / 裁切变焦 —— 主图是从整幅里切出来的一块：地址只是偶数（不是 16 的倍数）、行宽比宽大。V9 一律 E4（真机诊断）
    s21b = []
    for fmt, off, stride in ((1, 200, 1280), (2, 1000, 1344), (1, 2, 962), (2, 6, 960)):
        rig.clear()
        m = rig.image(960, 640, fmt, stride=stride, seed=11 + off, off=off)
        sm = rig.image(480, 320, fmt, seed=12)
        rig.run([m, sm, None, None])
        Y, C, keep = rig.planes(m)
        mY, mC = rig.model(m, lv, 960)
        Ys, Cs, keep_s = rig.planes(sm)
        sY, sC = rig.model(sm, lv, 960)
        dgw = [rig.dg(i) for i in (DG_DFMT, DG_DY, DG_DWH)]
        want = [e.u32(m['d']), m['y'], 960 | 640 << 16]                      # V11：行宽那个诊断字改记加载页
        parts = dict(主图=np.array_equal(Y, mY) and np.array_equal(C, mC), 框外=keep,
                     预览=np.array_equal(Ys, sY) and np.array_equal(Cs, sC) and keep_s,
                     结果=(rig.res() & 0xFE) == 0xA0 and (rig.res() >> 8) == 2, 诊断=dgw == want)
        s21b.append((f'格式 {fmt} 偏 {off} 行宽 {stride}', all(parts.values()), hex(rig.res()), [k for k, v in parts.items() if not v]))
    report(all(x[1] for x in s21b), f'21b. 1:1 / 裁切（地址偶数、行宽大于宽）照常处理、和模型一致、框外不动、诊断记下描述符 {s21b}：')

    # 22：全尺寸
    if full:
        rig.clear()
        rig.set_levels((3, 3, 2, 0))
        rig.time = (2026, 11, 27, 9, 41, 5, 0)
        m = rig.image(6000, 4000, 1, seed=42)
        s = rig.image(1920, 1280, 1, seed=43)
        t0 = time.time()
        rig.run([m, s, None, None], limit=0)
        dt = time.time() - t0
        ok = True
        for im in (m, s):
            Y, C, keep = rig.planes(im)
            mY, mC = rig.model(im, (3, 3, 2, 0), 6000)
            ok &= np.array_equal(Y, mY) and np.array_equal(C, mC) and keep
        report(ok and rig.res() == 0x2A1,
               f'22. 全尺寸 6000x4000 + 1920x1280（颗粒强、HDF 强、日期时间）：和模型逐字节相同（仿真 {dt:.1f} 秒）：')
        rig.clear()
        rig.set_levels((0, 0, 0, 0))
        rig.set_film(10)
        m = rig.image(6000, 4000, 1, seed=44)
        t0 = time.time()
        rig.run([m, None, None, None], limit=0)
        dt = time.time() - t0
        Y, C, keep = rig.planes(m)
        mY, mC = rig.model(m, (0, 0, 0, 0), 6000)
        rig.set_film(16)                                 # V11：后面的检查要装着卷才出质感
        report(np.array_equal(Y, mY) and np.array_equal(C, mC) and keep and rig.res() == 0x1A1,
               f'22b. 全尺寸 6000x4000 只开 800T 红晕：和模型逐字节相同（仿真 {dt:.1f} 秒）：')
    v9_tex_checks(report, rig)


def v9_tex_checks(report, rig):
    e = rig.e
    # 26：E6
    lv = (3, 3, 2, 3)
    rig.set_levels(lv)
    rig.clear()
    m, s = rig.image(960, 640, 1, seed=500), rig.image(480, 320, 1, seed=501)
    s26 = []
    rig.run([m, s, None, None], adv=500)
    Y1, C1, _ = rig.planes(m)
    S1 = rig.planes(s)[:2]
    mY, mC = rig.model(m, lv, 960)
    s26.append(('第一次处理', rig.res() == 0x2A1 and np.array_equal(Y1, mY) and np.array_equal(C1, mC)))
    rig.run([m, s, None, None], adv=1000)               # 0.5 秒后同一块图再编码一次（RAW+JPEG）
    Y2, C2, keep = rig.planes(m)
    S2 = rig.planes(s)[:2]
    fl = [(m['y'], 976 * 0 + 960 * 639 + 960), (m['c'], 960 * 639 + 960)]
    s26.append(('0.5 秒内同一张：E6、不动', rig.res() == 0xE6 and np.array_equal(Y1, Y2) and np.array_equal(C1, C2) and keep
                and all(np.array_equal(a, b) for a, b in zip(S1, S2)) and rig.flushes == fl
                and rig.dels == [rig.news[0][1]]))
    rig.run([m, s, None, None], adv=500)                # 再 1.5 秒（距离记录 1.5 秒，仍在窗口里）
    s26.append(('1.5 秒：仍 E6', rig.res() == 0xE6))
    rig.run([m, s, None, None], adv=500)                # 距离记录 2.0 秒：窗口外
    s26.append(('2.0 秒：照常处理', rig.res() == 0x2A1))
    m2 = rig.image(960, 640, 1, seed=502)
    rig.run([m2, None, None, None], adv=100)
    s26.append(('内容不同：照常', rig.res() == 0x1A1))
    e.w32(AW_RAM + E6_OFF, e.u32(AW_RAM + E6_OFF) ^ 1)  # 记录校验坏了
    rig.run([m2, None, None, None], adv=100)
    s26.append(('记录被破坏：照常', rig.res() == 0x1A1))
    rig.run([m2, None, None, None], adv=100)
    s26.append(('重新记录后：E6', rig.res() == 0xE6))
    rig.set_levels((0, 0, 1, 0))                        # 只开时间戳（V11 也申请工作区）
    m3 = rig.image(960, 640, 2, seed=503)
    rig.run([m3, None, None, None], adv=100)
    r1 = rig.res()
    rig.run([m3, None, None, None], adv=100)
    s26.append(('4:2:0、只开时间戳也一样', r1 == 0x1A1 and rig.res() == 0xE6))
    report(all(ok for _, ok in s26), f'26. 同一张不重复处理（E6）{s26}：')

    # 27：方向
    bad = []
    for fmt in (1, 2):
        for d in range(6):
            for lv in ((0, 0, 2, 0), (2, 1, 1, 5)):
                rig.clear()
                rig.dir = d
                rig.set_levels(lv)
                m = rig.image(960, 640, fmt, seed=600 + d)
                rig.orient_calls = 0
                rig.run([m, None, None, None])
                Y, C, keep = rig.planes(m)
                mY, mC = rig.model(m, lv, 960)
                if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep):
                    bad.append((fmt, d, lv, '和模型不同', int((Y != mY).sum()), int((C != mC).sum())))
                if rig.dg(DG_DIR) != d or rig.orient_calls != 1:
                    bad.append((fmt, d, lv, '方向诊断', rig.dg(DG_DIR), rig.orient_calls))
    rig.dir = 0
    report(not bad, f'27. 时间戳（V11 不跟相机方向转：0..5 x 4:2:2 / 4:2:0 x 两种档位都 = 模型，方向照样记进诊断）{bad or ""}：')

    # 28：红晕
    bad = []
    for film, lv, fmt in ((10, (0, 0, 0, 0), 1), (36, (0, 0, 0, 0), 1), (10, (2, 2, 1, 4), 1), (36, (0, 3, 0, 0), 2),
                          (10, (0, 0, 0, 0), 2)):
        rig.clear()
        rig.set_levels(lv)
        rig.set_film(film)
        m = rig.image(960, 640, fmt, seed=700 + film)
        sb = rig.image(480, 320, fmt, seed=710 + film)
        jc = rig.dg(DG_JCNT)
        rig.run([m, sb, None, None])
        for im in (m, sb):
            Y, C, keep = rig.planes(im)
            mY, mC = rig.model(im, lv, 960)
            if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep):
                bad.append((film, lv, fmt, im['w'], '和模型不同', int((Y != mY).sum()), int((C != mC).sum())))
        hY, hC = m['Y'].copy(), m['C'].copy()
        rig.set_levels((0, 0, 0, 0))
        TM.halo(hY, hC, fmt, (0, 0, 960, 640), *rig.tabs[4:7])          # V11 表多了暗角 VG
        rig.set_levels(lv)
        dcr = hC[:, 1::2].astype(int) - m['C'][:, 1::2].astype(int)
        if dcr.max() < 8 or dcr.min() < 0:
            bad.append((film, fmt, '红晕不明显或方向不对', int(dcr.min()), int(dcr.max())))
        if rig.res() != 0x2A1 or rig.dg(DG_JCNT) != jc + 1 or len(rig.news) != 1 or rig.dels != [rig.news[0][1]]:
            bad.append((film, lv, '结果 / 工作区', hex(rig.res()), rig.news))
    rig.clear()
    rig.set_levels((0, 0, 0, 0))
    rig.set_film(5)
    m = rig.image(960, 640, 1, seed=720)
    jc = rig.dg(DG_JCNT)
    rig.run([m, None, None, None])
    if not rig.unchanged(m) or rig.news or rig.flushes or rig.dg(DG_JCNT) != jc:
        bad.append(('第 5 卷质感全关被动了',))
    rig.set_film(0)
    report(not bad, f'28. 800T / 400D 红晕（质感全关也做、和 HDF 同开、4:2:0、预览图）= 模型、Cr 升高；别的卷不动{bad or ""}：')


def tone_checks(report, finfo):
    p8, _ = build_patch(base=finfo['base'], icons=True, movie=True, all_films=FITTED8, icon_dir=ICON_DIR)
    pfull, _ = build_patch(movie=True, all_films=FITTED8, icon_dir=ICON_DIR)
    for live in (False, True):
        tag = '取景' if live else '拍照'
        bad = [t for t in range(25) if T.Tuning(live=live, rom_patch=p8).make(t) != T.Tuning(live=live).make(t)]
        report(not bad, f'{tag} 23. V8 补丁、没有主记录：原厂色调 0–24 逐字节相同{bad or ""}：')
        std = T.Tuning(live=live).make(11)
        bad = []
        for n in (3, 5, 13, 24, 35, 36, 44, 52):
            got = T.Tuning(live=live, rom_patch=p8).make(11, extra=user_record((n, 0, 0)))
            want = T.Tuning(live=live, rom_patch=pfull).make(11, extra=user_record((n, 0, 0)))
            if got != want or got == std:
                bad.append(n)
        report(not bad, f'{tag} 24. 第 3/5/13/24/35/36/44/52 卷 = 完整版同条件输出，且和标准不同{bad or ""}：')
        bad = []
        for n in (5, 40):
            mv = T.Tuning(live=live, rom_patch=p8).make(11, extra=user_record((n, 0, 0), movie=1))
            st = T.Tuning(live=live, rom_patch=p8).make(11, extra=user_record((n, 0, 0)))
            if mv != st or mv == std:
                bad.append(n)
        report(not bad, f'{tag} 25. 录像也用胶片色（第 5 / 40 卷，录像 = 拍照同条件，且和标准不同）{bad or ""}：')


def main():
    ok = [True]

    def report(cond, msg):
        print(msg, '通过' if cond else '失败', flush=True)
        ok[0] &= bool(cond)
    syms, finfo = ui_checks(report)
    if '--ui' not in sys.argv:
        tex_checks(report, full='--quick' not in sys.argv)
        tone_checks(report, finfo)
    print('全部通过' if ok[0] else '有失败')
    return ok[0]


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
