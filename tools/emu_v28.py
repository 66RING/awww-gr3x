"""V28 版（tools/emu_v27.py 复制来，那份不动）：包换 V28（tools/build_v28.py）；新加 34b：关机图导入 4:4:4 → 4:2:2（机主 8 张原图 + 自造 4:4:4 / 带重启间隔 / 4:2:0 / 转不下的；机内 GBss.JPG = tools/gb422_ref.py 逐字节、缩略图 = jd12 参考、选中后 GOODBYE.JPG = 转好的、内存全放掉；量一张的指令数）。
以下是 V27 的说明：V27 版（tools/emu_v26.py 复制来，只换包 build_v27）。以下是 V26 的说明：V26 版（tools/emu_v25.py 复制来，只换包 build_v26）。以下是 V25 的说明：V25 版（tools/emu_v24.py 复制来，那份不动）：包换 V25（tools/build_v25.py）；20b 回放录像画幅黑边。以下是 V24 的说明：V24 版（tools/emu_v23.py 复制来，那份不动）：包换 V24（tools/build_v24.py），不再走 jpeg_post，描述符裁完留着（下一张由模拟的原厂重填）。以下是 V23 的说明：V23 版（tools/emu_v22.py 复制来，那份不动）：包换 V23（tools/build_v23.py）；出图参考换 tools/tex_model23.py（主图按 16 对齐裁切框）。
（V23 的说明，V24 已改：）每次走 jpeg_hook 全程核对主图描述符：处理了而且画幅开着 → 编码时描述符 = 裁切框
（Y / CbCr 起点、宽高；行宽和其余字节不动），之后不改回（V24）；没处理 / 画幅 3:2 → 一个字节不动。
新加 29（Exif 宽高 exif_w / exif_h：裁了的 30 秒内原宽 / 原高换成裁后的，别的值、过期、下一张没裁、记录坏了都原样；寄存器原样跳原厂）、
22c（全尺寸 6000x4000 2.35:1 / 1:1 / 4:5：主图 = 模型、编码时描述符 = 6000x2560 / 4000x4000 / 3200x4000）。
以下是 V22 的说明：
V22 版（tools/emu_v21.py 复制来，那份不动）：包换 V22（tools/build_v22.py）；出图参考换 tools/tex_model22.py（800T 用自己的门槛表）；
28 的"Cr 升高"对 800T 用 800T 的门槛表；加 28c：白只到 232 的 800T 画面（模拟 800T 胶片曲线）V21 模型一点不动、V22 出红晕且 = 模型。
以下是 V21 的说明：V21 版（tools/emu_v20.py 复制来，那份不动）：包换 V21（tools/build_v21.py）；36 加一项：开机 Fn 快捷说明框（更新视图表槽 0x53B2FBA8 → fnlist_upd）没上卷照原厂、上着卷当"藏"。
以下是 V20 的说明：V20 版（tools/emu_v19.py 复制来，那份不动）：只把包换成 V20（tools/build_v20.py）；出图参考仍是 tools/tex_model19.py（V20 出图和 V19 逐字节相同），页面、标记照 V19。
以下是 V19 的说明：V19 版（tools/emu_v18.py 复制来，那份不动）：包换 V19、页面 work/awww_card_v19（PAGES.V19）、出图模型 tools/tex_model19.py（时间戳 = 胶片机日期背）、工作区 128000；关于 → 本机信息不再盖诊断数字（第 9 项照新页面核）。以下是 V18 的说明：V18 版（tools/emu_v17.py 复制来改，V17 那份不动）：页面 128 张、标记 PAGES.V19、片边 / 菜单素材换 V18；诊断字 2 / 3 / 4 / 9 / 12 让给作废记录（相关项跟着改）；
关开关 / 中途换卷改成作废确认；新加 36（作废删照片、Fn 指引、片边状态）。
以下是 V17 的说明：V16 版（tools/emu_v15.py 复制来改，V15 那份不动）：35 的 V15 快门项换成 V16：从原厂 0x536A4C28 真代码进 GetMessage 虚表格 → s2_msg，各状态按下 / 松开发没发、诊断计数。
以下是 V15 的说明：V15 版：35 加上快门底层判断 0x536A7074 → s12_chk（两处进、各状态、诊断计数）；诊断字 5 / 13 改成快门诊断（13、14b 跟着改）。
以下是 V14 的说明：V14 版：35 改成按键过滤挂在 OnOperationSwitchMessage 入口 0x5323B688、三个调用处都进；PLAY 没拍满任何界面都拦；U 档提示不看 DISP 档。
以下是 V13 的说明：V13 版（src/v13_film.s；tools/emu_v12.py 复制来改）：页面 125 张、标记 PAGES.V13；新加 35（实体键过滤、连拍定时改回、默认标签、胶片页位置、装卷确认）。
以下是 V12 的说明：V12 版（src/v13_film.s；tools/emu_v11c.py 复制来改，V11c 那份不动）。V12 这里跟着改的：页面换成 V12 那套（work/awww_card_v13，104 页，标记 PAGES.V12）；
16b 录像模式质感页 = 录像画幅页 S24<档位>，←→ 换画幅、↑↓ 不动；19 录像模式按录像框画遮幅。以下是 V11c 的说明：
V11 和 V10 不同、这里跟着改的地方：质感第 5 项暗角（+0x57，四档）、V10 存的四项设置照样有效（暗角当关）、
出图任何一项开着都申请 111616 字节工作区、出图参考模型换成 tools/tex_model11.py（不再用相机方向）。
页面换成 V11 那套（work/awww_card_v11，96 页，质感五行，标记 PAGES.V13）。以下是 V10 的说明：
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
from build_v28 import blob_and_patches, ICON_DIR, AW_RAM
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
import tex_model23 as TM
import tex_model19 as TM21                    # V21 出图（= V19 / V20），28c 对照用

ACT = {'Fn': 0x16, 'DISP': 0x36, 'OK': 0x32, '左': 0x20, '右': 0x23, '上': 0x1A, '下': 0x1D,
       'ADJ右': 0x10, 'ADJ按': 0x0E, 'ADJ左': 0x0B, 'MENU': 0x0A}
USERDATA, GUARD, APPLY_ALL, FIXUP, REC, SAVE_LEN = 0x55063F30, 0x55063ED0, 0x532750F8, 0x53246DF8, 0xB28, 0xB26
DIAG = [0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x37, 0x3D, 0x3E, 0x3F, 0x55, 0x56, 0x57, 0x61, 0x62, 0x63, 0x69, 0x6A, 0x6B, 0x75, 0x76, 0x77]
TEX_OFFS, TEX_LEVELS = (0x55, 0x56, 0x61, 0x62, 0x57), (4, 4, 3, 8, 4)   # V11：第 5 项暗角
V7_TEX_OFFS = (0x55, 0x56, 0x57, 0x61, 0x62)
FAV_BYTES = (0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x3E, 0x3F)
CARD_SRC = LAB / 'work/awww_card_v19/AWWW'
PAGE_COUNT = 128                                  # V13：+ 装卷确认 D01A/B、D02A/B；V12 定稿：tools/make_pages13.py（另有 52 个卷盒文件 KnnA.CAN）
CAN_COUNT = 52
OVBLOB = (LAB / 'src/awww19_overlay.bin').read_bytes()       # V19：标签「相机」+ 收藏空页徽章
OV_TAB_FAV, OV_STAR_ON, OV_STAR_OFF, OV_BADGE_ON, OV_BADGE_OFF, OV_FAV_EMPTY, OV_DIG, OV_HEX = 0, 1, 2, 3, 4, 5, 6, 46
HEX_W, DIAG_X, DIAG_Y, DIAG_DX, DIAG_DY = 10, 252, 328, 8 * 10 + 12, 20
# 视图字段（v9_film.s）
V_TAB, V_POS, V_ITEM, V_ABOUT = 0xF4, 0xF8, 0xFC, 0x100
V_CITEM, V_CAN, V_CANF, V_SITEM, V_SIDX, V_GBX, V_THM, V_THMS, V_SYNC = 0x11C, 0x120, 0x124, 0x128, 0x12C, 0x130, 0x134, 0x138, 0x13C   # V12 定稿（src/v13_menu.s）
# AW_RAM（v9_film.s）
ST_CHK, ST_FLAGS, ST_TOPEN, ST_MAGIC, DG_MAGIC_OFF, DG_MAGIC, DG_OFF = 0x00, 0x04, 0x08, 0x4157AA09, 0x0C, 0x41570D19, 0x10
HEAL_MS, HEAL_MAX = 6000, 4
(DG_OPEN, DG_ATTACH, DG_REATT, DG_RESHOW, DG_DFMT, DG_S2E, DG_DY, DG_DWH, DG_DS, DG_DRAW, DG_JCNT, DG_JRES, DG_DIR,
 DG_S2, DG_KEY, DG_COPY) = range(16)                 # V15：5 / 13 改成快门诊断（V14 是 DG_REFUSE / DG_ROOT）
SET_VISIBLE, ROUTE, ROUTE_CONT, NEEDS_DISPLAY = 0x533AD3C0, 0x5316F3B8, 0x5316F3BC, 0x533AD308
GROUPVIEW_CTOR = 0x53393CB4
# 出图那边的原厂函数（桩）
USERDATA_GET, DT_INST, LOCAL_TIME, NOW_MS = 0x5320B31C, 0x536BD838, 0x536B6510, 0x536AFBE4
DRAM_INST, CACHE_FLUSH, OP_NEW, OP_DELETE = 0x536BBC30, 0x536BBC3C, 0x536AF2A8, 0x536AF2E4
ORIENT_OBJ, ORIENT_GET = 0x53525D5C, 0x53547FF4
E6_OFF, E6_MAGIC = 0x50, 0x4157E609
WORK_LEN = 128000                      # V11：tex_fx11.c WORK_LEN（HDF 96KB + 暗角 / 颗粒的表）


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
    for d in (folder, CARD / 'AWWW_SHUTDOWN'):          # V12 定稿：关机图文件夹也从空开始（34 才放）
        if d.exists():
            shutil.rmtree(d)
    e = Emu(verbose=False, fast=True, cpu=A.UC_CPU_ARM_CORTEX_A7)   # V12 定稿：缩略图解码有 udiv（真机 Cortex-A7 有硬件除法；A9 模型不认）
    base, blob, pt, syms, finfo = load_v8(e)
    end = base + len(blob)
    fsyms = finfo['syms']

    card = FakeCard(e)
    internal = LAB / 'work/emu/internal'                 # V10：机内存储 I:（每次从空开始）
    if internal.exists():
        shutil.rmtree(internal)
    internal.mkdir(parents=True)
    card.internal = internal
    e.stub(0x535926E8, lambda em: 1 if card.card_present else 0)   # V18：写 C: 前原厂问卡能不能写（文件系统对象 +8 的盘表，假卡没有）→ 卡在 = 能写
    _mkdir0 = card.mkdir                                 # V18：写 C:\AWWW\ROLLID.DAT 前原厂先建目录（真机：已存在也算成功；不存在就建）

    def mkdir18(em):
        p, host = card.path(em.r(1))
        if p[:2].upper() == 'C:' and card.card_present:
            card.log.append(('建目录', p))
            host.mkdir(parents=True, exist_ok=True)
            return 1
        return _mkdir0(em)
    e.stub(e.u32(e.u32(card.fs) + 0x3C), mkdir18)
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

    def press(name_or_act, limit=None):
        stock.clear()
        applied.clear()
        a = ACT.get(name_or_act, name_or_act)
        r = e.call(syms['awww_on_action'], am, a, **({'limit': limit} if limit else {}))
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
        if k == 0 and False:                         # V19：本机信息不再盖诊断数字（页面原样）
            for i in range(16):
                val = dg(i)                              # V18：DG 9 让给拍摄文件信息诊断，重画不再加一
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
    for f in [*CARD_SRC.glob('*.AWP'), *CARD_SRC.glob('*.CAN')]:     # V12 定稿：卷盒文件也在卡上 AWWW\\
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
    s8.append(vf(V_ITEM) == 0 and same(page('S01C')))  # V12 定稿：质感回到五项（开关挪到 AWWW相机页），循环回颗粒（中）
    press('上')
    s8.append(vf(V_ITEM) == 4 and same(page('S05B')))
    press('上')
    s8.append(vf(V_ITEM) == 3 and same(page('S04B')))
    press('OK')
    s8.append(is_open() and idle(page('S04B')) and tex() == ((2, 3, 1, 1, 1), True) and vf(V_ITEM) == 3 and stock == [])
    report(star8 and all(s8), f'8. ↑ 加星 {star8}；质感页 五项 / 档位循环、记录、OK 不关 {s8}：')

    # 9（V12 定稿：六标签 AWWW相机 · 收藏 · 胶片 · 质感 · 关机 · 关于，ADJ 按这个顺序循环）
    press('ADJ右')
    s9 = [tab() == 5]                                    # 质感 → 关机
    press('ADJ右')
    s9.append(tab() == 3 and same(about_exp(0)))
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
    s9.append(tab() == 4)                                # 关于 → AWWW相机
    press('ADJ右')
    order_fav = [x for x in ORDER if x in (13, 24)]
    k13 = order_fav.index(13) + 1
    s9.append(tab() == 0 and film() == 13 and same(film_exp(fav=True, k=k13, m=2)))
    press('ADJ左')
    s9.append(tab() == 4)
    press('ADJ左')
    s9.append(tab() == 3 and same(about_exp(0)))
    press('ADJ按')
    s9.append(tab() == 4)
    press('ADJ按')
    s9.append(tab() == 0)
    report(all(s9), f'9. 质感 → 关机 → 关于；关于页 ↑↓ 循环、OK 不关、本机信息诊断数字、ADJ 右经 AWWW相机 到收藏页（页码 {k13:02d} / 02）、ADJ 左退回、ADJ 按 = 下一个：{s9}：')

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
    fp = vf(0x140)                                       # V13：回胶片页 = 离开胶片页时那一卷（V_FPOS），不是收藏页上最后那卷
    press('ADJ按')
    s10.append(tab() == 1 and fp and pos() == fp - 1 and same(film_exp()))
    for nn in (24, 13):                                  # 加回 24、13 的星，后面用
        while film() != nn:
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
    ref0 = dg(DG_S2E)                                    # V15：不再记没让藏的次数（字 5 给快门诊断）→ 不变
    dsc0 = [dg(i) for i in (DG_DFMT, DG_DY, DG_DWH)]
    clock[0] += 1000
    e.call(SET_VISIBLE, view(), 0)
    d13 = (dg(DG_S2E) - ref0, is_open())
    clock[0] += HEAL_MS                                  # 过了保护时间：照办
    e.uc.reg_write(A.UC_ARM_REG_R11, stk + 4)
    e.call(SET_VISIBLE, view(), 0)
    d13b = (is_open(),)
    press('OK')                                          # 重新打开（被别人关的，没有吞键标志）
    press('DISP')                                        # 自己关：不记
    press(0x37)
    d13c = (dg(DG_S2E) - ref0, st()[0], [dg(i) for i in (DG_DFMT, DG_DY, DG_DWH)] == dsc0)
    press('OK')
    report(d13 == (0, True) and d13b == (False,) and d13c == (0, 0, True) and is_open(),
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
    s14b.append(('丢了→挂回', view() not in (0, old) and is_open() and dg(DG_REATT) - re0 == 0 and dg(DG_ATTACH) - att0 == 1
                 and dg(DG_S2) == 0 and same(film_exp()) and st()[0] == 0x101))   # V15：根视图不再记（字 13 = 快门诊断，这里还是 0）
    e.call(syms['set_page'], old, 0)                     # 孤儿的页面（真机上会漏掉；这里手动还回去，后面好数页数）
    v = view()
    e.uc.mem_write(v + 0x9E, b'\0')                      # 模拟别的途径把可见标志清了
    clock[0] += 500
    rs0 = dg(DG_RESHOW)
    route()
    s14b.append(('被藏→重显', view() == v and is_open() and dg(DG_RESHOW) - rs0 == 0 and same(film_exp()) and st()[0] == 0x201))
    e.call(e.u32(vt_root + 0x30), root, (lambda o: (e.call(GROUPVIEW_CTOR, o, 0, 0, 16, stack_args=(16,)), o)[1])(e.alloc(0x100)))
    route()
    s14b.append(('不在最上层→挪上去', kids()[-1] == v and st()[0] == 0x201))
    k0 = kids()
    route()
    s14b.append(('正常时不动', kids() == k0 and dg(DG_RESHOW) - rs0 == 0))
    for k in range(2):                                   # 还能补救 2 次（上限 HEAL_MAX = 4）
        e.uc.mem_write(v + 0x9E, b'\0')
        route()
    s14b.append(('第 3、4 次', is_open() and st()[0] == 0x401))
    e.uc.mem_write(v + 0x9E, b'\0')
    route()
    s14b.append(('满了不再补救', not is_open() and dg(DG_RESHOW) - rs0 == 0 and st()[0] == 0x401))   # V18：字 2 / 3 是作废待写入格，补救不再记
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
    a0 = t0[0][3]
    mvpg = lambda a: page(f'S24{chr(65 + a)}')
    s16b = [same(mvpg(a0))]
    for k in ('上', '下', 'OK'):
        press(k)
    s16b += [tex() == t0, idle(mvpg(a0)), is_open()]
    press('右')                                          # V12：录像模式 ←→ 换画幅
    t1 = tex()
    s16b += [t1[0][3] == (a0 + 1) % 8 and t1[0][:3] == t0[0][:3] and t1[0][4] == t0[0][4], same(mvpg((a0 + 1) % 8))]
    press('左')
    s16b += [tex() == t0, same(mvpg(a0))]
    press('ADJ右')
    s16b.append(tab() == 5)                              # V12 定稿：质感后面是关机
    press('ADJ左')
    s16b.append(same(mvpg(a0)))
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
    report(all(s16b) and live() == 0, f'16b. V12 录像模式质感页 = 录像画幅页、←→ 只换画幅、↑↓ OK 不动、ADJ 照常、回拍照恢复 {s16b}：')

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
    for _ in range(6):                                   # V12 定稿：六个标签走一圈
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
    mark = (CARD_SRC / 'PAGES.V19').read_bytes()
    all_names = sorted(p.name for p in CARD_SRC.glob('*.AWP'))
    can_names = sorted(p.name for p in CARD_SRC.glob('*.CAN'))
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
    (folder / 'PAGES.V19').write_bytes(mark)             # 卡上是完整的 V11 文件夹（带标记），机内是空的
    wipe_internal()
    fresh()
    card.max_live = 1                                    # 拷贝时内存里也只有一块
    a0 = len(card.log)
    press('OK')
    s18 = [('打开先显示拷贝页', same(copy_pg) and vf(V_COPY) == 2 and not i_files())]
    press(0x35)                                          # 松开 OK：拷贝页已经画过 → 开始拷
    ok_files = i_files() == sorted(all_names + can_names + ['PAGES.V19']) and len(can_names) == CAN_COUNT and all(
        (internal / 'AWWW' / n).read_bytes() == (CARD_SRC / n).read_bytes() for n in all_names + can_names) and \
        (internal / 'AWWW/PAGES.V19').read_bytes() == mark
    c = dg(DG_COPY)
    s18.append((f'拷完 {PAGE_COUNT} 张 + {CAN_COUNT} 个卷盒 + 标记，逐字节相同；V12 定稿：不再拷关机图（没有 GOODBYE.JPG）', ok_files))
    s18.append((f'诊断 A0 / {PAGE_COUNT} 张 / 先画过', (c & 0xFF, (c >> 8) & 0x7F, (c >> 15) & 1) == (0xA0, min(PAGE_COUNT, 127), 1)))   # V18：128 页，诊断里张数封顶 127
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
    press('ADJ右')                                       # V12 定稿：质感 → 关机 → 关于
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
        good = same(fail_pg) and (c & 0xFF) == code and vf(V_CFAIL) == 1 and 'PAGES.V19' not in i_files()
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
    s18b.append(('没画出来松开不拷、按 OK 拷', early and 'PAGES.V19' in i_files() and same(film_exp())
                 and ((c & 0xFF), (c >> 15) & 1) == (0xA0, 0)))
    press('DISP')
    (folder / 'PAGES.V19').unlink()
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

    MOVR = {1: (90, 0, 540, 480), 2: (158, 0, 404, 480), 3: (0, 86, 720, 306), 5: (198, 0, 324, 480), 6: (186, 0, 346, 480),
            7: (0, 106, 720, 266)}                       # V12 录像框：1920x1080 裁切尺寸换算到屏上 720 宽的 16:9

    def want_movie(a):
        out = np.zeros((H, W, 4), np.uint8)
        if a in MOVR:
            x0, y0, aw, ah = MOVR[a]
            m = np.ones((H, W), bool)
            m[y0:y0 + ah, x0:x0 + aw] = False
            out[m] = (1, 1, 1, 0xFF)
        return out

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
    wbyte(0x44, 1)                                       # V12：录像模式按录像框画（3:2、16:9 不画）
    rs = []
    for a in range(8):
        set_aspect(a)
        rs.append(np.array_equal(full(), want_movie(a)))
    s19.append(('录像八档整屏重画 = 录像框', all(rs)))
    load_film(0)
    s19.append(('录像没装卷不画', not full().any()))
    load_film(16)
    set_aspect(3)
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

    # V12 回放胶片图标：回放单张控制器（虚表 0x53B31A20）刷新时挂图标视图；回放数据模型里这张的胶片格 → 右边中间 64x64 图标
    import make_pb_icons12 as PBI
    PB_GUARD, PB_VALUE, PB_MARK = 0x550643B8, 0x55064DC8 + 0x18C + 0x85 * 4, 0x41575700
    icons = np.frombuffer(PBI.build(write=False)[0], '<u2').reshape(PBI.PB_FILMS, 64, 64)
    PBX, PBY = 720 - 64 - 16, (480 - 64) // 2
    s20 = []
    root3 = e.alloc(0x100)
    e.call(CANVAS_CTOR, root3, 0, 0, W, stack_args=(H,))
    pix3 = e.alloc(W * H * 4, 64)
    surf3 = e.alloc(0x28)
    e.uc.mem_write(surf3 + 2, b'\x05')
    e.w32(surf3 + 8, pix3)
    e.uc.mem_write(surf3 + 0x18, struct.pack('<6H', W, H, W, H, W, H))
    e.call(SET_SURFACE, root3, surf3)
    pbc = e.alloc(0x6A0)
    e.w32(pbc, 0x53B31A20)
    e.w32(pbc + 0x15C, root3)
    pbvt = syms['pb_vtable']
    kids3 = lambda: [e.u32(p_) for p_ in range(e.u32(root3 + 0xC), e.u32(root3 + 0x10), 4)]
    pbv = lambda: [k for k in kids3() if k and e.u32(k) == pbvt]

    def pb_shot(film_val, guard=1, prefill=None):
        e.w32(PB_GUARD, guard)
        e.w32(PB_VALUE, film_val)
        if prefill is not None:
            e.uc.mem_write(pix3, prefill)
        e.call(0x5316D0F0, pbc)
        e.call(SND, root3)
        e.call(REDRAW, root3)
        return np.frombuffer(bytes(e.uc.mem_read(pix3, W * H * 4)), '<u4').reshape(H, W).copy()

    def want(pbase, film):
        out = pbase.copy()
        ic = PBI.expand(icons[film - 1])
        ic = np.where(ic != 0, (ic & 0xFF00FF00) | ((ic >> 16) & 0xFF) | ((ic & 0xFF) << 16), 0).astype(np.uint32)   # V13：R 在低位
        reg = out[PBY:PBY + 64, PBX:PBX + 64]
        reg[ic != 0] = ic[ic != 0]
        return out

    e.w32(PB_GUARD, 0)
    blank = pb_shot(0, guard=0, prefill=bytes(W * H * 4))
    s20.append(('挂上一个、在最后', len(pbv()) == 1 and kids3()[-1] == pbv()[0]))
    pbase = blank.copy()
    sh = pb_shot(PB_MARK | 5)
    s20.append(('第 5 卷图标', np.array_equal(sh, want(pbase, 5)) and np.count_nonzero(sh != pbase) > 3000))
    pb_shot(PB_MARK | 5)
    s20.append(('再刷新不重复挂', len(pbv()) == 1))
    sh = pb_shot(PB_MARK | 52)
    s20.append(('换第 52 卷', np.array_equal(sh, want(pbase, 52))))
    sh = pb_shot(PB_MARK | 1)
    s20.append(('换第 1 卷', np.array_equal(sh, want(pbase, 1))))
    e.uc.mem_write(pix3 + 4 * (PBY * W + PBX - 3), struct.pack('<I', 0xFF112233))   # 原厂像素（图标框外）
    e.uc.mem_write(pix3 + 4 * (PBY * W + PBX + 32), struct.pack('<I', 0xFF445566))  # 原厂像素（图标框内、盖在图标上）
    e.w32(PB_VALUE, 0)                                   # 局部重画（只标脏图标视图）：原厂不先清整屏，靠我们擦
    e.call(SND, pbv()[0])
    e.call(REDRAW, root3)
    sh = np.frombuffer(bytes(e.uc.mem_read(pix3, W * H * 4)), '<u4').reshape(H, W).copy()
    keep = sh[PBY, PBX + 32] == 0xFF445566
    sh[PBY, PBX + 32] = pbase[PBY, PBX + 32]
    s20.append(('换成没胶片的照片：擦掉、原厂像素不动', np.array_equal(sh[PBY:PBY + 64, PBX:PBX + 64], pbase[PBY:PBY + 64, PBX:PBX + 64])
                and sh[PBY, PBX - 3] == 0xFF112233 and keep))
    for name, val, g in (('原厂照片（全 0）', 0, 1), ('标记不对', 0x41575800 | 5, 1), ('胶片号 53', PB_MARK | 53, 1),
                         ('胶片号 0', PB_MARK, 1), ('数据模型没构造', PB_MARK | 5, 0)):
        sh = pb_shot(val, guard=g)
        s20.append((name, np.array_equal(sh[PBY:PBY + 64, PBX:PBX + 64], pbase[PBY:PBY + 64, PBX:PBX + 64])))
    other3 = e.alloc(0x6A0)
    e.w32(other3, 0x53B31A7C)
    e.w32(other3 + 0x15C, root3)
    n0 = len(pbv())
    e.call(0x5316D0F0, other3)
    s20.append(('别的虚表不挂', len(pbv()) == n0))
    e.w32(PB_GUARD, 0)
    e.w32(PB_VALUE, 0)
    report(all(x[1] for x in s20), f'20. 回放胶片图标 {s20}：')

    # 20b V25 回放录像画幅黑边：回放录像控制器（虚表 0x53B31F50）和回放单张控制器都挂 pb 视图；格子 = 录像标记 | 画幅 →
    #     按 mask_rects 第 8+画幅 项框外：透明像素填纯黑、半透明压黑底、不透明原厂像素不动；换画幅 / 换成照片先擦上次的；录像不画胶片图标
    PB_MMARK, MPIX = 0x41575600, 0xFF010101
    RECTS = {1: (90, 0, 540, 480), 2: (158, 0, 404, 480), 3: (0, 86, 720, 306), 5: (198, 0, 324, 480), 6: (186, 0, 346, 480), 7: (0, 106, 720, 266)}
    mr = syms['mask_rects']
    rtab = {a: struct.unpack('<4H', bytes(e.uc.mem_read(mr + 8 * (8 + a), 8))) for a in RECTS}
    s20b = [('mask_rects 第 8+画幅 项 = 对照图的框', rtab == RECTS)]
    root4 = e.alloc(0x100)
    e.call(CANVAS_CTOR, root4, 0, 0, W, stack_args=(H,))
    pix4 = e.alloc(W * H * 4, 64)
    surf4 = e.alloc(0x28)
    e.uc.mem_write(surf4 + 2, b'\x05')
    e.w32(surf4 + 8, pix4)
    e.uc.mem_write(surf4 + 0x18, struct.pack('<6H', W, H, W, H, W, H))
    e.call(SET_SURFACE, root4, surf4)
    pbm = e.alloc(0x6A0)
    e.w32(pbm, 0x53B31F50)
    e.w32(pbm + 0x15C, root4)
    kids4 = lambda: [e.u32(p_) for p_ in range(e.u32(root4 + 0xC), e.u32(root4 + 0x10), 4)]
    pbv4 = lambda: [k for k in kids4() if k and e.u32(k) == pbvt]
    mrng = np.random.default_rng(25)
    base4 = np.zeros((H, W), np.uint32)                  # 原厂录像回放的界面：大部分透明，有不透明 / 半透明的条和图标
    base4[0:30, :] = 0x80202020                          # 顶部半透明信息条
    base4[440:480, 100:620] = 0x60101010                 # 底部半透明进度条底
    base4[450:452, 120:400] = 0xFFFFFFFF                 # 不透明进度
    base4[10:40, 640:700] = 0xFF3366CC                   # 不透明图标（右上）
    for y, x in mrng.integers(0, [H, W], (300, 2)):
        base4[y, x] = int(mrng.integers(1, 0xFFFFFFFF)) | 0xFF000000
    base4[200, 300] = MPIX                               # 框里正好是纯黑 1,1,1 的原厂像素：框里不擦

    def m_fill(img, a):
        x0, y0, w, h = RECTS[a]
        out = img.copy()
        outside = np.ones((H, W), bool)
        outside[y0:y0 + h, x0:x0 + w] = False
        al = out >> 24
        t = outside & (al == 0)
        semi = outside & (al != 0) & (al != 255)
        sv = out[semi]
        sa = (sv >> 24).astype(np.uint64)
        def ch(sh):
            c_ = ((sv >> sh) & 0xFF).astype(np.uint64) * sa + 128
            return ((c_ + (c_ >> 8)) >> 8).astype(np.uint32)
        out[semi] = 0xFF000000 | ch(0) | (ch(8) << 8) | (ch(16) << 16)
        out[t] = MPIX
        return out

    def m_unfill(img, a):
        x0, y0, w, h = RECTS[a]
        out = img.copy()
        outside = np.ones((H, W), bool)
        outside[y0:y0 + h, x0:x0 + w] = False
        out[outside & (out == MPIX)] = 0
        return out

    def pbm_shot(val, ctl=pbm, guard=1):
        e.w32(PB_GUARD, guard)
        e.w32(PB_VALUE, val)
        e.call(0x5316D0F0, ctl)
        e.call(SND, pbv4()[0])                           # 局部重画（只标脏我们的视图）：原厂界面像素留在画布上
        e.call(REDRAW, root4)
        return np.frombuffer(bytes(e.uc.mem_read(pix4, W * H * 4)), '<u4').reshape(H, W).copy()

    e.w32(PB_GUARD, 1)
    e.w32(PB_VALUE, 0)
    e.call(0x5316D0F0, pbm)                              # 第一次：挂上、整屏重画（根视图先清成透明）
    s20b.append(('回放录像控制器刷新挂上一个、在最后', len(pbv4()) == 1 and kids4()[-1] == pbv4()[0]))
    e.call(SND, root4)
    e.call(REDRAW, root4)
    e.uc.mem_write(pix4, base4.tobytes())                # 原厂画好的界面
    sh = pbm_shot(PB_MMARK | 6)
    mexp = m_fill(base4, 6)
    s20b.append(('6:7：框外黑、框里不动、不透明原厂像素不动、半透明压黑底、没有胶片图标', np.array_equal(sh, mexp) and sh[200, 300] == MPIX
                 and sh[20, 650] == 0xFF3366CC and sh[240, 100] == MPIX and sh[240, 400] == 0 and sh[5, 400] == 0x80202020
                 and sh[5, 100] == 0xFF101010))
    pbm_shot(PB_MMARK | 6)
    s20b.append(('再刷新不重复挂、画面不变', len(pbv4()) == 1 and np.array_equal(pbm_shot(PB_MMARK | 6), mexp)))
    mcur = mexp
    for a_old, a_new in ((6, 3), (3, 7), (7, 1), (1, 2), (2, 5), (5, 6)):
        sh = pbm_shot(PB_MMARK | a_new)
        mcur = m_fill(m_unfill(mcur, a_old), a_new)
        s20b.append((f'换画幅 {a_old}→{a_new}', np.array_equal(sh, mcur)))
    sh = pbm_shot(0)                                     # 换成原厂录像（没标记）：擦掉（半透明的已压黑，原厂下一次重画）
    mcur = m_unfill(mcur, 6)
    s20b.append(('换成旧录像：擦掉', np.array_equal(sh, mcur) and np.count_nonzero(sh == MPIX) == np.count_nonzero(base4 == MPIX)))
    clean = mcur.copy()
    for name, val, g in (('画幅 0', PB_MMARK, 1), ('画幅 4', PB_MMARK | 4, 1), ('画幅 8', PB_MMARK | 8, 1), ('画幅 255', PB_MMARK | 0xFF, 1),
                         ('标记不对', 0x41575500 | 6, 1), ('数据模型没构造', PB_MMARK | 6, 0)):
        sh = pbm_shot(val, guard=g)
        s20b.append((name, np.array_equal(sh, clean)))
    pbm_shot(PB_MMARK | 3)
    sh = pbm_shot(PB_MARK | 5)                           # 录像 → 带胶片的照片：擦黑边、画胶片图标
    s20b.append(('录像 → 照片：擦黑边、画图标', np.array_equal(sh, want(m_unfill(m_fill(clean, 3), 3), 5))))
    sh = pbm_shot(PB_MMARK | 3)
    icon5 = want(np.zeros((H, W), np.uint32), 5) != 0     # 擦图标：画布上图标像素写回 0（图标盖住的原厂像素原厂会重画）
    mcur = m_fill(np.where(icon5, 0, m_unfill(m_fill(clean, 3), 3)).astype(np.uint32), 3)
    s20b.append(('照片 → 录像：擦图标、画黑边', np.array_equal(sh, mcur)))
    # 回放单张控制器（停在录像首帧）也画，用的是同一个视图
    pbs = e.alloc(0x6A0)
    e.w32(pbs, 0x53B31A20)
    e.w32(pbs + 0x15C, root4)
    e.uc.mem_write(pix4, base4.tobytes())
    sh = pbm_shot(PB_MMARK | 5, ctl=pbs)
    s20b.append(('回放单张控制器：同一个视图、4:5 黑边', len(pbv4()) == 1 and np.array_equal(sh, m_fill(m_unfill(base4, 3), 5))))
    e.w32(PB_GUARD, 0)
    e.w32(PB_VALUE, 0)
    report(all(x[1] for x in s20b), f'20b. 回放录像画幅黑边 {s20b}：')

    # 29 V12 一卷 36 张（src/v13_roll.s）：质感页开关、上卷、DISP 切换、片边（和 tools/make_roll13.py compose_ref 逐像素比）、
    #    拍一张计一张（roll_shot 用桩，它自己的判断在 30）、过片、拦键、换卷提示、关开关确认、主记录被覆盖按镜像 / 文件恢复、开机续拍提示
    import make_roll18 as RL
    RART = (LAB / 'src/roll18_art.bin').read_bytes()
    RVT, MVT2 = syms['roll_vtable'], syms['mask_vtable']
    SW, LD, WAIT, DSAVED, DPEND, FDIRTY = 1, 2, 4, 8, 0x40, 0x80
    RL_MIR, RL_MCHK, RL_MMAGIC, RLF_MAGIC = 0x74, 0x78, 0x4157364C, 0x36334C52
    s29 = []
    shot_ok = [1]
    e.stub(syms['roll_shot'], lambda em: shot_ok[0])
    rolls = lambda: [k for k in kids() if k and e.u32(k) == RVT]
    rfile = internal / 'AWWW' / 'ROLL.DAT'

    def rstate():
        b = bytes(e.uc.mem_read(rec(), 0x90))
        ok = b[0x8E] == 0xC6 and (b[0x8F] ^ b[0x85] ^ b[0x86] ^ b[0x87] ^ b[0x8B]) == 0x5D
        return b[0x85], b[0x86], b[0x87], b[0x8B], ok

    def mirror():
        m = e.u32(AW_RAM + RL_MIR)
        return m, e.u32(AW_RAM + RL_MCHK) == m ^ RL_MMAGIC

    def disp(v=None):
        if v is not None:
            wbyte(0x912, v)
        return rbyte(0x912)

    import menu13_ref as MR                              # V18：作废三页上的张数 = 卡上页面 + src/menu18.c menu_void（电脑上编的同一份）
    MR.SRC = LAB / 'src/menu18.c'
    MR.art = lambda: (LAB / 'src/menu18_art.bin').read_bytes()
    V_MSG18 = 0x118

    def vexp(name, kind, n):
        px = np.ascontiguousarray(page(name)).view('<u4').reshape(H, W).copy()
        a = MR.art()
        MR.lib().menu_void(MR.ptr(px), W, a, len(a), kind, n)
        return px.view(np.uint8).reshape(H, W, 4)

    def rst():                                           # V18：片边视图里固件读到的状态小图 4 字节（参考照它画；读得对不对 36 单独核）
        r = rolls()
        return bytes(e.uc.mem_read(r[0] + 0x134, 4)) if r else None

    def roll_screen(film, count, state, toast=False):
        want = RL.compose_ref(RART, film, count, state, toast, st=rst())
        got = full().view('<u4').reshape(H, W)
        if not np.array_equal(got, want):
            ys, xs = np.nonzero(got != want)
            print('    片边不一致：', film, count, state, toast, '行', ys.min(), ys.max(), '列', xs.min(), xs.max(),
                  '和不带提示的参考比', int((got != RL.compose_ref(RART, film, count, state, False, st=rst())).sum()))
        return np.array_equal(got, want), int((got != want).sum())

    def encode(n=1):
        for _ in range(n):
            e.call(syms['roll_on_encode'], 0x55100000)

    def open_cam_item(i):                                # V12 定稿：相机开关在 AWWW相机页第 1 项（质感回到五项）
        if not is_open():
            press('OK')
        while tab() != 4:
            press('ADJ右')
        while vf(V_CITEM) != i:
            press('下')

    tick[0] = 0
    load_film(0)
    set_aspect(0)
    disp(0)
    # 开开关
    open_cam_item(0)
    s29.append(('AWWW相机页 相机开关 = 关（C01A）', np.array_equal(screen(), page('C01A'))))
    press('右')
    f, fl, cnt, seq, ok = rstate()
    s29.append(('右 = 开开关（C01B）、主记录带校验、镜像、文件', np.array_equal(screen(), page('C01B')) and f == SW and ok
                and mirror() == ((seq << 24) | f, True) and rfile.exists() and struct.unpack('<2I', rfile.read_bytes()) == ((seq << 24) | f, ((seq << 24) | f) ^ RLF_MAGIC),
                f, seq, ok, mirror()))
    pg = []
    for k in range(4):
        press('下')
        pg.append(vf(V_CITEM))
    s29.append(('AWWW相机页 ↓ 四项循环；开关开着：怎么拍 / 拍摄规则是 B 版、当前胶卷没上卷 = C02A', pg == [1, 2, 3, 0], pg))
    # 胶片页 OK = 上卷
    while tab() != 1:
        press('ADJ右')
    n1 = film()
    press('OK')
    press('OK')                                          # V13：确认页上「装」
    f, fl, cnt, seq, ok = rstate()
    s29.append(('胶片页 OK = 上卷（选这卷、张数 0、要切 DISP）', f == SW | LD | DPEND and fl == n1 and cnt == 0 and ok and cur() == n1, hex(f), fl, n1, cur()))
    press('OK')
    s29.append(('同一卷再 OK 不卸卷', cur() == n1 and rstate()[0] & LD))
    press('DISP')
    f, fl, cnt, seq, ok = rstate()
    s29.append(('关菜单 → 存 DISP 档 0、设前一档 1、按一次原厂 DISP', stock == [0x36, 0x37] and disp() == 1 and f == SW | LD | DSAVED and not is_open(),
                [hex(x) for x in stock], disp(), hex(f)))
    disp(2)                                              # 原厂随后把档切到 2（冷启动仿真实测）
    e.call(0x5316D0F0, lvc)
    ks = [k for k in kids()]
    s29.append(('片边视图挂上、在遮幅前面', len(rolls()) == 1 and masks() and ks.index(rolls()[0]) < ks.index(masks()[0])))
    s29.append(('片边：待拍摄第 1 张', *roll_screen(n1, 0, RL.ST_READY)))
    # 曝光读数（计划 22.9）：exp_hook = 原厂"拍摄信息更新"（桩）+ exp_update；三个原厂格式化函数用桩（按 s0 写字），原厂真跑见第 31 项
    EXPD, upd, fmt = 0x55066B18, [0], [0]
    rv = rolls()[0]

    def fs0(em):
        return struct.unpack('<f', struct.pack('<I', em.uc.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF))[0]

    def fmt_out(em, text):
        fmt[0] += 1
        em.uc.mem_write(em.r(1), text.encode() + b'\0')

    EXPO_STUBS = (0x5317681C, 0x5320AD88, 0x5320B67C, 0x532AAE20, 0x532AB0DC, 0x532AB430)
    old_stubs = {a: e.stubs.get(a) for a in EXPO_STUBS}
    e.stub(0x5317681C, lambda em: (upd.__setitem__(0, upd[0] + 1), 0x1234)[1])
    e.stub(0x5320AD88, lambda em: 0)
    e.stub(0x5320B67C, lambda em: 0x77)
    e.stub(0x532AAE20, lambda em: fmt_out(em, f'1/{int(fs0(em))}'))
    e.stub(0x532AB0DC, lambda em: fmt_out(em, '' if em.r(2) else f'F{fs0(em):.1f}'))
    e.stub(0x532AB430, lambda em: fmt_out(em, '' if em.r(2) else 'AUTO' if em.r(3) and e.u32(em.r(13)) & 1 else str(int(fs0(em)))))

    def expo_set(tv, av, iso, hide=0, a=0, b=1, mode=None):
        """b = 原厂 EXP +0xCE8：非 0 = 自动 ISO（V13：V12 判反了，真机反馈 22.12）；mode = 主记录 +0x142 原值（None = 不改）"""
        e.uc.mem_write(EXPD + 0x4EC, struct.pack('<3f', tv, av, iso))
        e.uc.mem_write(EXPD + 0x940, bytes([hide]))
        e.uc.mem_write(EXPD + 0x10E, bytes([a]))
        e.uc.mem_write(EXPD + 0xCE8, bytes([b]))
        if mode is not None:
            e.uc.mem_write(rec() + 0x142, bytes([mode]))

    def blk():
        bb = bytes(e.uc.mem_read(rv + 0x100, RL.EXPO_LEN))
        txt = tuple(bb[8 * k:8 * k + 8].split(b'\0')[0].decode() for k in range(3))
        return txt + (bb[24], bb[25])

    def expo_run(ctl=None):
        e.uc.mem_write(rv + 0xA0, b'\0')
        f0 = fmt[0]
        r = e.call(syms['exp_hook'], lvc if ctl is None else ctl)
        return r, blk(), e.uc.mem_read(rv + 0xA0, 1)[0], fmt[0] - f0

    def expo_screen():
        want = RL.compose_ref(RART, n1, 0, RL.ST_READY, expo=bytes(e.uc.mem_read(rv + 0x100, RL.EXPO_LEN)), st=rst())
        got = full().view('<u4').reshape(H, W)
        return np.array_equal(got, want), int((got != want).sum())

    s29.append(('曝光读数：视图刚建 = 三栏空、档位码 0xFF', blk() == ('', '', '', 0xFF, 0), blk()))
    e.w32(lvc + 0x4E8, EXPD)
    expo_set(250, 2.8, 400, mode=2)
    r = expo_run()
    s29.append(('第一次更新 → 原厂先跑、三栏 + Av 档、标脏', r == (0x1234, ('1/250', 'F2.8', '400', 2, 1), 1, 3) and upd[0] == 1, r))
    s29.append(('画面：顶部片边五栏（Av / 1/250 / F2.8 / ISO 400 / 待拍摄）', *expo_screen()))
    r = expo_run()
    s29.append(('值没变：不格式化、不重画', r[2:] == (0, 0), r))
    expo_set(250.00002, 2.8, 400)
    r = expo_run()
    s29.append(('值变了但字一样：不重画', r[1:] == (('1/250', 'F2.8', '400', 2, 1), 0, 3), r))
    expo_set(1000, 5.6, 3200, mode=5)
    r = expo_run()
    s29.append(('值变了 + 转到 M：换字、档位码 3、重画', r[1:3] == (('1/1000', 'F5.6', '3200', 3, 1), 1), r))
    s29.append(('M 档画面（自动 ISO：ISO / AUTO 两行标签 + 数字）', *expo_screen()))
    expo_set(1000, 5.6, 1600, b=0, mode=0)
    r = expo_run()
    s29.append(('手动 ISO（B = 0）：数字、自动标志 0、P 档', r[1:3] == (('1/1000', 'F5.6', '1600', 0, 0), 1), r))
    s29.append(('手动 ISO 画面', *expo_screen()))
    expo_set(1000, 5.6, 1600, b=0, mode=1)
    r = expo_run()
    s29.append(('只换档位（Tv）：也重画', r[1:3] == (('1/1000', 'F5.6', '1600', 1, 0), 1), r))
    expo_set(1000, 5.6, 3200, a=1, b=1)
    r = expo_run()
    s29.append(('原厂给 AUTO 字（A 且 B）：ISO 栏 = AUTO', r[1] == ('1/1000', 'F5.6', 'AUTO', 1, 1), r))
    s29.append(('AUTO 框画面', *expo_screen()))
    expo_set(1000, 5.6, 3200, mode=4)
    r = expo_run()
    s29.append(('不认识的档位原值（4）：不画档位标', r[1][3] == 0xFF, r))
    expo_set(1000, 5.6, 3200, hide=1, mode=2)
    r = expo_run()
    s29.append(('原厂隐藏标志：光圈 / ISO 空、只剩快门', r[1:3] == (('1/1000', '', '', 2, 1), 1), r))
    s29.append(('只有快门的画面', *expo_screen()))
    expo_set(60, 8, 100)
    r = expo_run(ctl=lvc + 0x40)
    s29.append(('别的控制器：原厂照跑、不读', r[0] == 0x1234 and r[1:] == (('1/1000', '', '', 2, 1), 0, 0), r))
    e.w32(lvc + 0x4E8, EXPD + 0x100)
    r = expo_run()
    s29.append(('[控制器 +0x4E8] 不是取景模型：不读', r[1:] == (('1/1000', '', '', 2, 1), 0, 0), r))
    e.w32(lvc + 0x4E8, EXPD)
    r = expo_run()
    s29.append(('恢复后照常更新', r[1:3] == (('1/60', 'F8.0', '100', 2, 1), 1), r))
    for st in (RL.ST_WIND, RL.ST_FULL):         # 待过片提示 / 已拍满状态的位置：参考合成里不越过固件清的上段
        lay = RL.compose_ref(RART, n1, 5, st, expo=bytes(e.uc.mem_read(rv + 0x100, RL.EXPO_LEN)), st=rst())
        rows = np.nonzero(lay[:376].any(axis=1))[0]
        s29.append((f'状态 {st}：上段内容都在 0..TOP_Y1', rows.max() < RL.TOP_Y1, int(rows.max())))
    e.uc.mem_write(rv + 0x100, bytes(24) + b'\xff\0')          # 回到「没读数」（后面的画面对照用默认空读数）
    for a, f in old_stubs.items():
        if f is None:
            e.stubs.pop(a, None)
        else:
            e.stubs[a] = f
    full()
    disp(0)
    s29.append(('DISP 档不是 2：片边让开', not full().any()))
    disp(2)
    for name, a, swallow in (('全按', 0x07, False), ('MENU', 0x39, True), ('PLAY', 0x3A, True), ('PLAY 0x3D', 0x3D, True), ('ADJ右', 0x10, False)):
        r = press(a)
        s29.append((f'待拍摄 {name} {"拦" if swallow else "交给原厂"}', r == 1 and stock == ([] if swallow else [a])))
    encode()
    f, fl, cnt, seq, ok = rstate()
    s29.append(('拍一张 → 1 张、待过片', cnt == 1 and f & WAIT and f & FDIRTY and ok))
    s29.append(('片边：待过片第 1 张', *roll_screen(n1, 1, RL.ST_WIND)))
    r = press('全按' if '全按' in ACT else 0x07)
    s29.append(('待过片全按拦住', r == 1 and stock == []))
    press('OK')
    r = press(0x07)
    s29.append(('菜单开着时待过片全按：关菜单、拦住', r == 1 and stock == [] and not is_open()))
    wbyte(0x44, 1)
    r = press(0x07)
    s29.append(('录像模式全按不拦', stock == [0x07]))
    wbyte(0x44, 0)
    press('ADJ右')
    f, fl, cnt, seq, ok = rstate()
    s29.append(('右拨 ADJ 过片：吞掉、待拍摄、写文件', stock == [] and not f & WAIT and not f & FDIRTY and cnt == 1
                and struct.unpack('<I', rfile.read_bytes()[:4])[0] == (f | fl << 8 | cnt << 16 | seq << 24)))
    r11, r12 = press(0x11), press(0x12)
    s29.append(('随后的 0x11 / 0x12 吞掉', stock == []))
    press('ADJ右')
    s29.append(('再右拨交给原厂（不是待过片）', stock == [0x10]))
    s29.append(('片边：待拍摄第 2 张', *roll_screen(n1, 1, RL.ST_READY)))
    # 换卷提示
    press('OK')
    while tab() != 1:
        press('ADJ右')
    press('右')
    n2 = film()
    press('OK')
    s29.append(('V18 拍了一半换别的卷 → 作废确认 C01C（这 1 张）、没换', same(vexp('C01C', 0, 1)) and vf(V_MSG18) == 4 and cur() == n1 and rstate()[1] == n1))
    press(0x35)
    s29.append(('确认页上松开 OK 不管', idle(vexp('C01C', 0, 1))))
    press('上')
    s29.append(('V18 确认页上别的键吃掉、不作废、不重画', idle(vexp('C01C', 0, 1)) and cur() == n1 and rstate()[2] == 1))
    press('DISP')
    s29.append(('V18 DISP = 继续拍：关菜单、卷还在', not is_open() and rstate()[1] == n1 and rstate()[2] == 1 and live() == 0))
    # 主记录被覆盖（U1–U3）→ 按镜像写回
    good = rstate()
    e.uc.mem_write(rec() + 0x85, bytes(11))
    s29.append(('主记录被整块覆盖 → 按镜像写回', (press(0x20), rstate())[1] == good))
    # 开机（镜像无效）+ 主记录是旧的 → 按文件（序号新）恢复
    e.uc.mem_write(AW_RAM + RL_MIR, bytes(8))
    e.uc.mem_write(rec() + 0x85, bytes([SW | LD, n1, 0, 0, 0, 0, 0, 0, 0, 0xC6, 0x5D ^ (SW | LD) ^ n1]))
    press(0x20)
    s29.append(('开机镜像无效、主记录旧 → 按文件恢复', rstate()[:4] == good[:4], rstate(), good))
    # 拍满
    for k in range(34):
        encode()
        press('ADJ右')
    f, fl, cnt, seq, ok = rstate()
    s29.append(('第 35 张过片后 = 待拍摄第 36 张', cnt == 35 and not f & WAIT, cnt))
    encode()
    f, fl, cnt, seq, ok = rstate()
    s29.append(('第 36 张 → 拍满（不再待过片）', cnt == 36 and not f & WAIT and ok))
    s29.append(('片边：拍满', *roll_screen(n1, 36, RL.ST_FULL)))
    encode()
    s29.append(('拍满后不再计数', rstate()[2] == 36))
    for name, a, swallow in (('全按', 0x07, True), ('MENU', 0x39, False), ('PLAY', 0x3A, False)):
        r = press(a)
        s29.append((f'拍满 {name} {"拦" if swallow else "交给原厂"}', r == 1 and stock == ([] if swallow else [a])))
    press('OK')
    while tab() != 1:
        press('ADJ右')
    press('OK')                                          # 拍满后在胶片页 OK = 上下一卷（V13：确认页再 OK）
    press('OK')
    f, fl, cnt, seq, ok = rstate()
    s29.append(('拍满后 OK = 新一卷', fl == film() and cnt == 0 and f & LD and f & DPEND and cur() == film()))
    press('DISP')
    s29.append(('DISP 已是 2：不再按', stock == [] and disp() == 2 and not rstate()[0] & DPEND))
    # 关开关：拍了一半要确认
    encode()
    press('ADJ右')
    open_cam_item(0)
    press('左')
    s29.append(('V18 卷拍了一半关开关 → 作废确认 C01C（这 1 张）', same(vexp('C01C', 0, 1)) and vf(V_MSG18) == 4 and rstate()[0] & SW))
    press('上')
    s29.append(('V18 确认页上别的键吃掉、不重画', idle(vexp('C01C', 0, 1)) and rstate()[0] & SW))
    press('OK')
    f, fl, cnt, seq, ok = rstate()
    s29.append(('V18 OK = 作废：卸卷、关开关；清单里没有 → 「已删除 0 张」C01E', same(vexp('C01E', 2, 0)) and vf(V_MSG18) == 6
                and not f & (SW | LD) and f & DPEND))
    press('OK')
    s29.append(('V18 删完页 OK → AWWW相机页（开关关 C01A）', same(page('C01A')) and vf(V_MSG18) == 0))
    press('DISP')
    s29.append(('关菜单 → 恢复成存的档 0（设前一档 3、按一次 DISP）', stock == [0x36, 0x37] and disp() == 3 and not rstate()[0] & (DSAVED | DPEND)))
    disp(0)
    s29.append(('没上卷：片边擦掉', not full().any()))
    for a in (0x39, 0x3A, 0x07):
        press(a)
        s29.append((f'没上卷 {a:#x} 交给原厂', stock == [a]))
    # 开机续拍提示：开机 20 秒内建片边视图、上着卷 → 第一次画显示「继续拍摄」约 1.5 秒
    open_cam_item(0)
    press('右')
    while tab() != 1:
        press('ADJ右')
    press('OK')
    press('OK')                                          # V13：确认页上「装」
    press('DISP')
    disp(2)
    encode()
    press('ADJ右')
    for v in rolls():
        detach(v)
    c0 = clock[0]
    clock[0] = 9000
    e.call(0x5316D0F0, lvc)
    s29.append(('开机续拍提示', *roll_screen(film(), 1, RL.ST_READY, toast=True)))
    clock[0] = 9000 + 1600
    s29.append(('1.5 秒后提示消失', *roll_screen(film(), 1, RL.ST_READY)))
    clock[0] = c0
    # 收尾：关开关、DISP 档复原
    open_cam_item(0)
    press('左')
    if is_open() and vf(V_MSG18) == 4:                   # V18：作废确认 → OK 作废 → 删完页 OK
        press('OK')
        press('OK')
    press('DISP')
    disp(0)
    for v in rolls():
        detach(v)
    report(all(x[1] for x in s29) and live() == 0, f'29. 一卷 36 张 {s29}：')

    # 33 / 34 V12 定稿（reports/v11-plan.md 22.11.1，src/v13_menu.s）：画面 = 卡上页面 + src/menu12.c 的叠加（电脑上编的同一份代码画参考）
    import ctypes
    import io
    import menu13_ref as MR
    import jd12_ref as JR
    from PIL import Image as PImage
    MR.SRC = LAB / 'src/menu18.c'                    # V18：menu12.c 那套 + menu_void（前 203 块素材一样）
    MR.art = lambda: (LAB / 'src/menu18_art.bin').read_bytes()
    ML, MART = MR.lib(), MR.art()

    def canvas_of(name):
        return np.ascontiguousarray(page(name)).view('<u4').reshape(H, W).copy()

    def as_rgba(px):
        return px.view(np.uint8).reshape(H, W, 4)

    def cam_exp(name, film=0, count=0, wait=0):
        px = canvas_of(name)
        if film:
            c = (CARD_SRC / f'K{film:02d}A.CAN').read_bytes()
            ML.menu_blocks(MR.ptr(px), W, c, len(c))
        if name == 'C02B':
            ML.menu_cam(MR.ptr(px), W, MART, len(MART), count, wait)
        return as_rgba(px)

    def sd_exp(name, conf, sel, idx=0, total=1, nm=b'', thm=None):
        px = canvas_of(name)
        ML.menu_sd_left(MR.ptr(px), W, MART, len(MART), conf, sel)
        if name.startswith('G01'):
            ML.menu_sd(MR.ptr(px), W, MART, len(MART), idx, total, conf, nm, len(nm), thm, len(thm) if thm else 0)
        return as_rgba(px)

    # 30 AWWW相机页
    s30 = []
    load_film(0)
    disp(0)
    open_cam_item(0)
    s30.append(('开关关：四项 C01A / C02D / C03A / C04A', [same(page('C01A'))] + [(press('下'), same(page(n)))[1] for n in ('C02D', 'C03A', 'C04A')]
                == [True] * 4))
    press('下')
    press('右')
    press('下')
    s30.append(('开开关 → 当前胶卷没上卷 C02A', rstate()[0] & SW and same(page('C02A'))))
    press('OK')
    s30.append(('C02A 按 OK → 胶片页（去上卷）', tab() == 1 and same(film_exp())))
    n30 = film()
    press('OK')
    press('OK')                                          # V13：确认页上「装」→ 直接跳 AWWW相机「当前胶卷」
    while tab() != 4:
        press('ADJ左')
    s30.append(('上着卷 → C02B + 卷盒 + 第 0 张、待拍摄', tab() == 4 and vf(V_CITEM) == 1 and vf(V_CANF) == n30
                and same(cam_exp('C02B', n30, 0, 0)) and live() == 1))
    press('DISP')
    disp(2)
    for _ in range(3):
        encode()
        press('ADJ右')                                   # 关着菜单右拨 = 过片
    encode()                                             # 第 4 张拍了、待过片
    press('OK')
    while tab() != 4:
        press('ADJ右')
    s30.append(('拍了 4 张待过片：张数 4、片条第 4 格红框', vf(V_CITEM) == 1 and same(cam_exp('C02B', n30, 4, 1))))
    press('OK')
    s30.append(('C02B 按 OK 不动', tab() == 4 and idle(cam_exp('C02B', n30, 4, 1))))
    press('DISP')
    press('ADJ右')
    for _ in range(31):
        encode()
        press('ADJ右')
    encode()
    press('OK')
    while tab() != 4:
        press('ADJ右')
    s30.append(('拍满：C02C + 卷盒', rstate()[2] == 36 and same(cam_exp('C02C', n30))))
    press('OK')
    s30.append(('C02C 按 OK → 胶片页', tab() == 1))
    press('DISP')
    s30.append(('关菜单放掉卷盒缓冲', vf(V_CAN) == 0 and vf(V_CANF) == 0 and live() == 0))
    open_cam_item(0)                                     # 收尾：关开关（拍满不用确认）
    press('左')
    press('DISP')
    disp(0)
    load_film(0)
    for v in rolls():
        detach(v)
    report(all(x[1] for x in s30) and live() == 0 and not rstate()[0] & SW, f'33. V12 定稿 AWWW相机页 {s30}：')

    # 35 V13（reports/v11-plan.md 22.12 / 22.13）：实体键过滤（0x5323B918 的 bl → sw_hook）、连拍 / 定时改回、
    #    菜单：打开默认 AWWW相机「当前胶卷」、胶片页位置不被收藏页带走、装卷确认页（装 / 不装 / DISP）
    s35 = []
    SW_SITE, SW_ORIG, SW_CALL = 0x5323B918, 0xEBFFFF5A, 0x5323B688
    SW_CONT = SW_CALL + 4                                # V14：入口第一条 mov ip, sp 换成 b sw_hook；放行 = 补上它、跳回这里
    UI_SUBF, UI_TOPF, UI_ROOTF = 0x5320AEFC, 0x53228C4C, 0x5320AD88
    DRIVE_SETF, TIMER_SETF, REC_DRIVE, REC_TIMER = 0x5327B744, 0x53273278, 0x472, 0x484
    FORM_SETF, FORCE_SETF, REC_FORM, REC_FORCE = 0x53252454, 0x532524C4, 0x4C0, 0x114   # V18：上卷后 RAW → JPEG
    V_MSG, V_FPOS, V_DLG = 0x118, 0x140, 0x144
    def btarget(a):
        w = e.u32(a)
        imm = w & 0xFFFFFF
        return w >> 24, a + 8 + ((imm - (1 << 24) if imm & 0x800000 else imm) << 2)
    s35.append(('V14：0x5323B688 入口 = b sw_hook；0x5323B918 恢复原厂 bl；三个调用处（扫描 bl / 消息 b / 方向 b）都到入口',
                btarget(SW_CALL) == (0xEA, syms['sw_hook']) and e.u32(SW_SITE) == SW_ORIG
                and [btarget(a) for a in (SW_SITE, 0x5323B9D4, 0x5323C440)] == [(0xEB, SW_CALL), (0xEA, SW_CALL), (0xEA, SW_CALL)],
                hex(e.u32(SW_CALL)), hex(e.u32(SW_SITE))))
    old35 = {a: e.stubs.get(a) for a in (SW_CONT, UI_SUBF, UI_TOPF, UI_ROOTF, DRIVE_SETF, TIMER_SETF, FORM_SETF, FORCE_SETF)}
    passed, ui, setters = [], [0x08000000], []
    e.stub(SW_CONT, lambda em: passed.append((em.r(0), em.r(1), em.r(2), em.r(3), em.r(12) == em.r(13))) or 0)   # 原厂往下走：参数原样、ip = sp
    e.stub(UI_ROOTF, lambda em: 0x7000)
    e.stub(UI_SUBF, lambda em: 0x7100 if em.r(0) == 0x7000 else 0)
    e.stub(UI_TOPF, lambda em: ui[0] if em.r(0) == 0x7100 else 0)

    def setter(kind, off):
        def f(em):
            setters.append((kind, em.r(0), em.r(1)))
            wbyte(off, em.r(1))
            return 0
        return f
    e.stub(DRIVE_SETF, setter('drive', REC_DRIVE))
    e.stub(TIMER_SETF, setter('timer', REC_TIMER))
    e.stub(FORM_SETF, setter('form', REC_FORM))
    e.stub(FORCE_SETF, setter('force', REC_FORCE))
    ud = e.call(USERDATA_GET)
    ubyte = e.alloc(4)
    e.w32(ud, ubyte)                                     # [对象 +0] → 当前用户档字节（0 = 模式盘 P/Av/Tv/M）

    def sw(i, st=1, flag=0):                             # 从原厂入口进（真机按键那条尾调第 4 个参数是 0）
        passed.clear()
        e.call(SW_CALL, 0x4D0DE1, i, st, flag)
        return passed == [(0x4D0DE1, i, st, flag, True)]

    def tap(i):                                          # 按下 + 松开：(按下放没放, 松开放没放)
        return sw(i, 1), sw(i, 0)
    S1, S2, DISP_, MENU_, INFO, OK_, UP, DOWN, LEFT, RIGHT, STLMOV, RC, FUNC, ADJR, ADJP, ADJL, PLAY = \
        2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 20, 25, 27, 29, 30, 31, 32
    DIALS = (34, 38, 40, 45)
    NOKEY = (23, 24, 26, 28)
    ALL = (S1, S2, DISP_, MENU_, INFO, OK_, UP, DOWN, LEFT, RIGHT, STLMOV, RC, FUNC, ADJR, ADJP, ADJL, PLAY) + DIALS + NOKEY

    def table():
        return {i: sw(i, 1) and sw(i, 0) for i in ALL}

    def expect(blocked):
        t = table()
        bad = [i for i in ALL if t[i] == (i in blocked)]
        return not bad, bad

    # V16：S1/S2 开关类 GetMessage 虚表格 0x53D5BF2C → s2_msg。从原厂 0x536A4C28（开关变了 → GetMessage 填消息 → 0x5382D26C 发出去）的真代码进
    S2_SLOT, S2_SEND, S2_CALLER, S1C, S2C = 0x53D5BF2C, 0x5382D26C, 0x536A4C28, 0x21600202, 0x21600203
    old35[S2_SEND] = e.stubs.get(S2_SEND)
    sent = []
    e.stub(S2_SEND, lambda em: sent.append((em.u32(em.r(1)), em.u32(em.r(1) + 4))) or 0)
    s2mgr, s2q = e.alloc(0x100), e.alloc(16)
    e.w32(s2mgr + 0xBC, s2q)
    s2obj = {}
    for k, code in enumerate((S1C, S2C)):
        o = e.alloc(0x60)
        e.w32(o, 0x53D5BF18)                             # 原厂 DspIoS1S2Switch 虚表
        e.w32(o + 0xC, code)
        e.w32(o + 8, 2)
        e.w32(s2mgr + 0x5C + 4 * k, o)
        s2obj[code] = (k, o)

    def sw2(code=S2C, st=1):                             # 这个开关变成 st：发出去的消息 (码, 状态)，没发 = None
        k, o = s2obj[code]
        e.w32(o + 0x2C, st)                              # 原厂 GetMessage：+0x30 == 0 且 +0x2C == 1 → 状态 1
        sent.clear()
        e.call(S2_CALLER, s2mgr, k, 0x1C5)
        assert len(sent) <= 1
        return sent[0] if sent else None

    def tap2(code=S2C):
        return sw2(code, 1), sw2(code, 0)
    PASS2 = ((S2C, 1), (S2C, 0))

    def dgb(w, k):
        return (dg(w) >> (8 * k)) & 0xFF

    def s2_delta(f):                                     # f() 前后：(底层全按消息, 吃掉的按下, 吃掉的松开, 照发的按下, APP 3 号)
        a = [dgb(DG_S2, 0), dgb(DG_S2E, 1), dgb(DG_S2E, 2), dgb(DG_S2E, 3), dgb(DG_S2, 3)]
        f()
        b = [dgb(DG_S2, 0), dgb(DG_S2E, 1), dgb(DG_S2E, 2), dgb(DG_S2E, 3), dgb(DG_S2, 3)]
        return tuple(y - x for x, y in zip(a, b))

    load_film(0)
    disp(0)
    ui[0] = 0x08000000
    s35.append(('开关关着：所有键、拨盘照常交给原厂（参数原样）', *expect(())))
    s35.append(('V16：0x53D5BF2C = s2_msg；0x536A7074 恢复原厂（V15 挂点撤掉）；同虚表别的格原样',
                e.u32(S2_SLOT) == syms['s2_msg'] and e.u32(0x536A7074) == 0xE5D00008 and e.u32(0x53D5BF24) == 0x536A7520
                and e.u32(0x53D5BF20) == 0x536A7814, hex(e.u32(S2_SLOT)), hex(e.u32(0x536A7074))))
    s35.append(('V16 开关关着：全按、半按按下 / 松开都照发（码、状态原样）',
                tap2() == PASS2 and tap2(S1C) == ((S1C, 1), (S1C, 0))))
    s35.append(('V16 诊断：全按按下 + 松开 → 消息 +2、照发 +1；半按不计', s2_delta(tap2) == (2, 0, 0, 1, 0) and s2_delta(lambda: tap2(S1C)) == (0, 0, 0, 0, 0)))
    buf2 = e.alloc(16)
    e.call(syms['s2_msg'], s2obj[S2C][1], buf2)
    s35.append(('V16 不是从 0x536A4C28 调来：照原厂填消息、正常返回', (e.u32(buf2), e.u32(buf2 + 4)) == (S2C, 0)))
    s35.append(('开机扫描那条（第 4 个参数 1）也照常', all(sw(i, 1, 1) and sw(i, 0, 1) for i in (S2, PLAY, 34))))
    open_cam_item(0)
    press('右')                                          # 开开关
    press('DISP')
    s35.append(('开关开着、没上卷：都不拦', *expect(())))
    press('OK')
    s35.append(('开关开着打开菜单 → AWWW相机「当前胶卷」', tab() == 4 and vf(V_CITEM) == 1 and same(page('C02A'))))
    # 胶片页位置：先到胶片页某一卷，去收藏页再回来
    press('ADJ右')
    press('ADJ右')
    star0 = set(starred())
    if not star0:
        press('上')                                      # 收藏页要有一卷：给这卷加星（收尾去掉）
    for _ in range(7):
        press('右')
    p_film = pos()
    fav_pos = [k for k in range(FILMS) if ORDER[k] in starred()]
    press('ADJ左')
    at_fav = tab() == 0 and pos() != p_film
    press('ADJ右')
    s35.append(('胶片页 → 收藏页 → 回胶片页：还在原来那卷（V_FPOS）', tab() == 1 and pos() == p_film and at_fav and same(film_exp()),
                p_film, pos(), fav_pos[:3]))
    # 装卷确认
    n35 = film()
    press('OK')
    s35.append(('胶片页 OK → 确认页 D01A（装）+ 这卷卷盒、还没上卷', vf(V_MSG) == 3 and vf(V_DLG) == n35 and same(cam_exp('D01A', n35))
                and not rstate()[0] & LD))
    press('右')
    s35.append(('→ 选不装 D01B', vf(V_DLG) == n35 | 0x100 and same(cam_exp('D01B', n35))))
    press('左')
    s35.append(('← 回到装 D01A', vf(V_DLG) == n35 and same(cam_exp('D01A', n35))))
    press('DISP')
    s35.append(('DISP = 不装：回胶片页、菜单开着、没上卷', is_open() and vf(V_MSG) == 0 and tab() == 1 and pos() == p_film
                and same(film_exp()) and not rstate()[0] & LD))
    press('OK')
    press('右')
    press('OK')
    s35.append(('选不装 OK：回胶片页、没上卷', is_open() and vf(V_MSG) == 0 and tab() == 1 and same(film_exp()) and not rstate()[0] & LD))
    press('OK')
    press('下')
    s35.append(('↓ = 不装', vf(V_MSG) == 0 and tab() == 1 and not rstate()[0] & LD))
    press('OK')
    press('OK')
    f, fl, cnt, seq, ok = rstate()
    s35.append(('装 OK：上卷（这一卷、第 0 张）、跳 AWWW相机「当前胶卷」C02B', f & LD and fl == n35 and cnt == 0 and ok and cur() == n35
                and tab() == 4 and vf(V_CITEM) == 1 and vf(V_MSG) == 0 and same(cam_exp('C02B', n35, 0, 0)), hex(f), fl))
    press('ADJ右')
    press('ADJ右')
    s35.append(('再回胶片页：位置 = 刚装的那卷', tab() == 1 and film() == n35))
    press('DISP')
    press('OK')
    s35.append(('上着卷（没拍）打开菜单仍是当前胶卷', tab() == 4 and vf(V_CITEM) == 1))
    while tab() != 0:
        press('ADJ右')
    press('OK')                                          # 收藏页确认页（卷没拍：可以换）
    s35.append(('收藏页 OK → 确认页 D02A', vf(V_MSG) == 3 and same(cam_exp('D02A', vf(V_DLG) & 0xFF))))
    press('DISP')
    s35.append(('收藏页确认页 DISP：回收藏页、还是原来那卷', vf(V_MSG) == 0 and tab() == 0 and cur() == n35))
    press('DISP')
    # 待拍摄
    ui[0] = 0x08000002
    s35.append(('待拍摄（取景、菜单关）：拦 DISP / MENU / INFO / 拍照录像键 / ADJ 按 / PLAY；快门、半按、方向键、Fn、ADJ 左右、拨盘放行',
                *expect((DISP_, MENU_, INFO, STLMOV, ADJP, PLAY))))
    s35.append(('V16 待拍摄：底层全按 / 半按照发；APP 3 号按下记一次、松开不记',
                tap2() == PASS2 and tap2(S1C) == ((S1C, 1), (S1C, 0)) and s2_delta(lambda: (sw(S2, 1), sw(S2, 0))) == (0, 0, 0, 0, 1)))
    pr = sw(PLAY, 1)
    pass_ok = sw(OK_, 1)
    rel = (sw(PLAY, 0), sw(OK_, 0))
    s35.append(('拦下的按下，它的松开也拦；放过的按下，松开照常', not pr and pass_ok and rel == (False, True)))
    press('OK')                                          # 菜单开着：别的键不归过滤管（菜单自己处理）
    s35.append(('AWWW 菜单开着：DISP 放行（菜单自己处理）；V14 PLAY 照样拦（菜单本来也吞 PLAY）', sw(DISP_) and not sw(PLAY)))
    press('DISP')
    ui[0] = 0x0A000000
    s35.append(('V14 不在取景（原厂设置界面等）：待拍摄时 PLAY 照样拦；DISP、快门放行', not sw(PLAY) and sw(PLAY, 0) is False and sw(DISP_) and sw(S2)))
    ui[0] = 0x08000000
    # 录像 / 连拍 / 定时 / U 档
    def note_screen(note):                               # 片边下方的提示（2 U 档 / 4 录像），参考 = make_roll13.compose_ref
        want = RL.compose_ref(RART, n35, 0, RL.ST_READY, False, note=note, st=rst())
        got = full().view('<u4').reshape(H, W)
        return np.array_equal(got, want), int((got != want).sum())
    if not rolls():
        e.call(0x5316D0F0, lvc)                          # 取景刷新：挂片边视图
    disp(2)
    s35.append(('片边：待拍摄、没提示', *note_screen(0)))
    wbyte(0x44, 1)
    disp(0)
    s35.append(('录像模式：快门、遥控拦；PLAY、DISP 放行', not sw(S2) and not sw(RC) and sw(PLAY) and sw(DISP_)))
    s35.append(('V16 录像模式：底层全按按下、松开都不发；半按照发', tap2() == (None, None) and tap2(S1C) == ((S1C, 1), (S1C, 0))))
    s35.append(('录像模式片边 + 「不能录像」提示（不看 DISP 档）', *note_screen(4)))
    wbyte(0x44, 0)
    disp(2)
    for kind, off, v in (('drive', REC_DRIVE, 1), ('timer', REC_TIMER, 3)):
        wbyte(off, v)
        blk = not sw(S2) and tap2() == (None, None)                     # V16 底层也不发
        setters.clear()
        e.call(syms['drive_fix'])
        s35.append((f'{kind} = {v}：快门拦；drive_fix 用原厂设值改回 0', blk and setters == [(kind, ud, 0)] and rbyte(off) == 0 and sw(S2), setters[:]))
    wbyte(REC_FORCE, 3)
    for v in (1, 2):                                                    # V18：上卷后 RAW / RAW+JPEG → 原厂设值改回 JPEG
        wbyte(REC_FORM, v); setters.clear()
        e.call(syms['drive_fix'])
        s35.append((f'V18 文件格式 = {v}：drive_fix 用原厂设值改回 JPEG', setters == [('form', ud, 0)] and rbyte(REC_FORM) == 0, setters[:]))
    for v in (1, 2):                                                    # 一键 RAW：强制格式 → 3（不强制）
        wbyte(REC_FORCE, v); setters.clear()
        e.call(syms['drive_fix'])
        s35.append((f'V18 一键 RAW 强制 = {v}：设回不强制 3', setters == [('force', ud, 3)] and rbyte(REC_FORCE) == 3, setters[:]))
    for v in (0, 3):
        wbyte(REC_FORCE, v); setters.clear()
        e.call(syms['drive_fix'])
        s35.append((f'V18 强制格式 = {v}（0 强制 JPEG / 3 不强制）：不动', setters == [] and rbyte(REC_FORCE) == v, setters[:]))
    wbyte(REC_FORM, 2); wbyte(0x44, 1); setters.clear()
    e.call(syms['drive_fix'])
    s35.append(('V18 录像模式：文件格式不动', setters == []))
    wbyte(0x44, 0); wbyte(REC_FORM, 0)
    setters.clear()
    e.call(syms['drive_fix'])
    s35.append(('都对的时候 drive_fix 不调设值', setters == []))
    e.uc.mem_write(ubyte, b'\x02')
    s35.append(('U2 档：快门、遥控拦（任何界面）', not sw(S2) and not sw(RC) and sw(S1)))
    s35.append(('V16 U2 档：底层全按不发，半按照发', tap2() == (None, None) and tap2(S1C) == ((S1C, 1), (S1C, 0))))
    s35.append(('U2 档片边 + 「U 档不能拍」提示', *note_screen(2)))
    disp(0)
    s35.append(('V14 U2 档、DISP 档不是 2（U 档设置换掉了）：片边 + 提示照样出', *note_screen(2)))
    disp(2)
    ui[0] = 0x0A000000
    s35.append(('U2 档、不在取景：快门照样拦', not sw(S2)))
    ui[0] = 0x08000000
    e.uc.mem_write(ubyte, b'\x00')
    # 待过片
    s35.append(('V16 待拍摄时按下放行（按着）', sw2(S2C, 1) == (S2C, 1)))
    s35.append(('V18 待拍摄时半按按下放行（按着）', sw2(S1C, 1) == (S1C, 1)))
    encode()
    s35.append(('V18 按着半按进了待过片：放行过的按下，松开照发（不卡键）', sw2(S1C, 0) == (S1C, 0)))
    s35.append(('V16 按着时进了待过片：放行过的按下，松开照发（不卡键）', sw2(S2C, 0) == (S2C, 0)))
    s35.append(('待过片：只放 OK、ADJ 右拨、拨盘（快门、半按、PLAY、方向键、Fn… 都拦）',
                rstate()[0] & WAIT and expect(tuple(i for i in ALL if i not in (OK_, ADJR) + DIALS + NOKEY))[0]))
    ui[0] = 0x0A000000
    s35.append(('待过片、不在取景：快门、PLAY 照样拦', not sw(S2) and not sw(PLAY)))
    d_p = s2_delta(lambda: s35.append(('V16 待过片：全按按下不发', sw2(S2C, 1) is None)))
    d_r = s2_delta(lambda: s35.append(('V16 待过片：被吃掉的按下，它的松开也不发', sw2(S2C, 0) is None)))
    s35.append(('V18 待过片：半按按下、松开都不发（不对焦）；诊断计数不动', s2_delta(lambda: s35.append(('V18 待过片半按', tap2(S1C) == (None, None)))) == (0, 0, 0, 0, 0)))
    s35.append(('V18 半按吃掉标志（位 1）用完清掉、不碰全按位', dgb(DG_S2E, 0) == 0))
    s35.append(('V18 待过片：半按按下被吃 + 全按按下被吃 → 两个松开都不发，标志都清', sw2(S1C, 1) is None and dgb(DG_S2E, 0) == 2 and sw2(S2C, 1) is None
                and dgb(DG_S2E, 0) == 3 and sw2(S2C, 0) is None and dgb(DG_S2E, 0) == 2 and sw2(S1C, 0) is None and dgb(DG_S2E, 0) == 0))
    s35.append(('V16 待过片诊断：按下 消息 +1 吃掉 +1；松开 消息 +1 吃掉松开 +1；吃掉标志清了', (d_p, d_r) == ((1, 1, 0, 0, 0), (1, 0, 1, 0, 0))
                and dgb(DG_S2E, 0) == 0, d_p, d_r))
    e.call(syms['s2_msg'], s2obj[S2C][1], buf2)
    s35.append(('V16 待过片、不是从 0x536A4C28 调来：照原厂、正常返回', (e.u32(buf2), e.u32(buf2 + 4)) == (S2C, 0)))
    ui[0] = 0x08000000
    press('ADJ右')
    s35.append(('过片后回到待拍摄：快门放行', not rstate()[0] & WAIT and sw(S2)))
    s35.append(('V16 过片后：底层全按照发', tap2() == PASS2))
    s35.append(('V18 过片后：半按照发', tap2(S1C) == ((S1C, 1), (S1C, 0))))
    # 拍满
    for _ in range(35):
        encode()
        press('ADJ右')
    s35.append(('拍满：只放 OK、PLAY、拨盘', rstate()[2] == 36 and expect(tuple(i for i in ALL if i not in (OK_, PLAY) + DIALS + NOKEY))[0]))
    ui[0] = 0x0A000000
    s35.append(('拍满、不在取景：PLAY 放行（回看）', sw(PLAY)))
    s35.append(('V16 拍满：底层全按按下、松开都不发；V18 半按也不发', tap2() == (None, None) and tap2(S1C) == (None, None)))
    ui[0] = 0x08000000
    press('OK')
    s35.append(('拍满按 OK → AWWW相机「当前胶卷」C02C', tab() == 4 and vf(V_CITEM) == 1 and same(cam_exp('C02C', n35))))
    press('DISP')
    # 位掩码：拦下后关开关，松开仍拦（不卡键）、之后都放
    sw(MENU_, 1)
    open_cam_item(0)
    press('左')
    press('DISP')
    s35.append(('拦下 MENU 后关开关：MENU 松开仍拦掉一次，之后都放', not sw(MENU_, 0) and expect(())[0]))
    s35.append(('V16 关开关后（卷还在、拍满）：底层全按 / 半按都照发', tap2() == PASS2 and tap2(S1C) == ((S1C, 1), (S1C, 0))))
    disp(0)
    load_film(0)
    if not star0:
        press('OK')
        while tab() != 1:
            press('ADJ右')
        for nn in starred():
            while film() != nn:
                press('右')
            press('上')
        press('DISP')
    for v in rolls():
        detach(v)
    for a, f in old35.items():
        if f is None:
            e.stubs.pop(a, None)
        else:
            e.stubs[a] = f
    report(all(x[1] for x in s35) and live() == 0 and not rstate()[0] & SW, f'35. V14 实体键过滤（原厂入口）+ V16 快门底层发送前拦 + 菜单 {s35}：')

    # 31 关机页：卡上 AWWW_SHUTDOWN\ 对账、导入、选、配置；卡上删了 → 机内跟着删；没有文件夹 → 机内不动
    s31 = []
    sdir = CARD / 'AWWW_SHUTDOWN'
    if sdir.exists():
        shutil.rmtree(sdir)
    sdir.mkdir()

    def jpg(seed, size=(720, 480), q=88, sub=2):
        rnd = np.random.default_rng(seed)
        a = np.zeros((size[1], size[0], 3), np.uint8)
        a[..., 0] = np.linspace(0, 255, size[0])[None, :]
        a[..., 1] = np.linspace(255, 0, size[1])[:, None]
        a[..., 2] = rnd.integers(0, 256)
        a[100:200, 100:300] = rnd.integers(0, 256, 3)
        b = io.BytesIO()
        PImage.fromarray(a).save(b, 'JPEG', quality=q, subsampling=sub)
        return b.getvalue()
    j1, j2, jbig = jpg(1), jpg(2, sub=1), jpg(3, (1000, 800))
    (sdir / 'A1.JPG').write_bytes(j1)
    (sdir / 'Holiday photo.jpg').write_bytes(j2)
    (sdir / 'big.jpg').write_bytes(jbig)                 # 不是 720x480、也没有内嵌预览：导入了但不认识（不显示）
    (sdir / 'note.txt').write_bytes(b'hi')
    (sdir / '._A1.JPG').write_bytes(b'\0' * 4096)
    IAW = internal / 'AWWW'
    GBX = 1212

    def idx():
        b = (IAW / 'GB.IDX').read_bytes() if (IAW / 'GB.IDX').exists() else b''
        if len(b) != GBX:
            return None
        n, conf = struct.unpack_from('<2I', b, 4)
        ents = [(b[12 + 60 * i:12 + 60 * i + 52].split(b'\0')[0].decode(), struct.unpack_from('<I', b, 12 + 60 * i + 52)[0],
                 b[12 + 60 * i + 56], b[12 + 60 * i + 57]) for i in range(n)]
        return conf, ents

    def thm_file(jp):
        rgb = JR.thumb(jp, 300, 200)
        return b'AWC1' + struct.pack('<4H', 312, 140, 300, 200) + rgb + bytes(8)
    press('OK', limit=2_000_000_000)
    x = idx()
    s31.append(('打开就对账：表 = 3 项按短名排、槽 1..3、ok 1/0/1、原厂', x == (0, [('A1.JPG', len(j1), 1, 1), ('BIG.JPG', len(jbig), 2, 0),
                                                                 ('HOLIDA~1.JPG', len(j2), 3, 1)]), x))
    s31.append(('导入：GB01/GB03.JPG = 原图，缩略图 = jd12 参考，不认识的不写',
                (IAW / 'GB01.JPG').read_bytes() == j1 and (IAW / 'GB03.JPG').read_bytes() == j2 and not (IAW / 'GB02.JPG').exists()
                and (IAW / 'GB01.THM').read_bytes() == thm_file(j1) and (IAW / 'GB03.THM').read_bytes() == thm_file(j2)))
    s31.append(('对账诊断', vf(V_SYNC) >> 16 == 4 and vf(V_SYNC) & 0xFF == 3, hex(vf(V_SYNC))))
    while tab() != 5:
        press('ADJ右')
    s31.append(('关机页：选择画面看原厂（已配置）G01B、2 张', same(sd_exp('G01B', 0, 1, 0, 3)) and live() == 1))
    press('右')
    s31.append(('→ 第 1 张 A1.JPG：G01A + 缩略图', vf(V_SIDX) == 1 and vf(V_THMS) == 1
                and same(sd_exp('G01A', 0, 1, 1, 3, b'A1.JPG', thm_file(j1))) and live() == 1))
    press('OK', limit=200_000_000)
    s31.append(('OK 配置：GOODBYE.JPG = GB01.JPG、表 conf = 1、页变 G01B', (IAW / 'GOODBYE.JPG').read_bytes() == j1 and idx()[0] == 1
                and same(sd_exp('G01B', 1, 1, 1, 3, b'A1.JPG', thm_file(j1)))))
    w0 = getattr(card, 'writes', 0)
    press('OK')
    s31.append(('已配置那张再 OK 不重写', getattr(card, 'writes', 0) == w0))
    press('右')
    s31.append(('→ 第 2 张 HOLIDA~1.JPG', vf(V_SIDX) == 2 and same(sd_exp('G01A', 1, 1, 2, 3, b'HOLIDA~1.JPG', thm_file(j2)))))
    press('右')
    s31.append(('→ 循环回原厂（未配置 G01A）', vf(V_SIDX) == 0 and same(sd_exp('G01A', 1, 1, 0, 3))))
    press('左')
    s31.append(('← 回第 2 张', vf(V_SIDX) == 2))
    press('下')
    s31.append(('↓ 怎么导入 G02A（左栏小字 第 1 张）', same(sd_exp('G02A', 1, 0))))
    press('下')
    s31.append(('↓ 注意事项 G03A', same(sd_exp('G03A', 1, 0))))
    press('下')
    s31.append(('↓ 循环回选择画面', vf(V_SITEM) == 0))
    press('DISP')
    s31.append(('关菜单放掉缓冲', vf(V_GBX) == 0 and vf(V_THM) == 0 and live() == 0))
    press('OK', limit=2_000_000_000)
    s31.append(('再开：表一样不写', vf(V_SYNC) >> 16 == 3 and idx()[0] == 1))
    press('DISP')
    (sdir / 'A1.JPG').unlink()
    press('OK', limit=2_000_000_000)
    x = idx()
    s31.append(('卡上删了已配置那张：配置回原厂、GOODBYE.JPG = NONE、GB01 两个文件 = NONE',
                x == (0, [('BIG.JPG', len(jbig), 2, 0), ('HOLIDA~1.JPG', len(j2), 3, 1)]) and (IAW / 'GOODBYE.JPG').read_bytes() == b'NONE'
                and (IAW / 'GB01.JPG').read_bytes() == b'NONE' and (IAW / 'GB01.THM').read_bytes() == b'NONE', x))
    press('DISP')
    (sdir / 'New One.jpg').write_bytes(j1)
    press('OK', limit=2_000_000_000)
    x = idx()
    s31.append(('新加一张：分空出来的槽 1', x[1][2] == ('NEWONE~1.JPG', len(j1), 1, 1) and (IAW / 'GB01.JPG').read_bytes() == j1, x))
    press('DISP')
    before = (IAW / 'GB.IDX').read_bytes()
    shutil.rmtree(sdir)
    press('OK', limit=2_000_000_000)
    s31.append(('卡上没有文件夹：机内不动', (IAW / 'GB.IDX').read_bytes() == before and vf(V_SYNC) >> 16 == 1))
    while tab() != 5:
        press('ADJ右')
    s31.append(('照样能选机内的', same(sd_exp('G01B', 0, 1, 0, 3))))
    press('DISP')
    report(all(x[1] for x in s31) and live() == 0, f'34. V12 定稿 关机页 {s31}：')

    # 34b V28：卡上 4:4:4 的 720x480 → 导入时转 4:2:2（原厂关机解码器不认 4:4:4）；别的采样原样；转不下 → 原样
    import gb422_ref as GR
    s34b = []
    sdir.mkdir()
    own = LAB / 'work/v27/关机图_422转码_勿外传/原图备份'
    srcs = {}
    if own.exists():
        for k in range(2, 10):
            srcs[f'AWWW{k}.JPG'] = (own / f'AWWW{k}.jpg').read_bytes()
    else:
        print('    （34b 跳过机主原图：没有这个文件夹）')
    srcs['P444.JPG'] = jpg(4, sub=0)
    srcs['P420.JPG'] = jpg(5, sub=2)
    b = io.BytesIO()
    PImage.fromarray(np.asarray(PImage.open(io.BytesIO(jpg(6, sub=0))).convert('RGB'))).save(b, 'JPEG', quality=90, subsampling=0, restart_marker_blocks=6)
    srcs['P444RST.JPG'] = b.getvalue()
    rnd = np.random.default_rng(11)
    noise = PImage.fromarray(rnd.integers(0, 256, (480, 720, 3), dtype=np.uint8))
    for q in range(40, 80, 2):                           # 原图放得下（≤ GB_MAX）、转出来放不下 → 原样写
        b = io.BytesIO()
        noise.save(b, 'JPEG', quality=q, subsampling=0)
        if len(b.getvalue()) <= 400000 and GR.run(b.getvalue()) is None:
            srcs['FAIL444.JPG'] = b.getvalue()
            break
    want = {}
    for nm, src in srcs.items():
        (sdir / nm).write_bytes(src)
        conv = GR.run(src) if GR.need(src) else None
        want[nm] = conv if conv is not None else src
    s34b.append(('样张齐：4:4:4 要转 / 4:2:0 不转 / 转不下的有', GR.need(srcs['P444.JPG']) == 1 and GR.need(srcs['P420.JPG']) == 0
                 and GR.need(srcs['P444RST.JPG']) == 1 and 'FAIL444.JPG' in srcs, sorted(srcs)))
    press('OK', limit=6_000_000_000)
    x = idx()
    names = sorted(srcs)
    s34b.append(('对账：表 = 卡上这几张、全部 ok', x is not None and [t[0] for t in x[1]] == names and all(t[3] == 1 for t in x[1]), x))
    nconv = 0
    for nm0, size, slot, okf in (x[1] if x else []):
        got = (IAW / f'GB{slot:02d}.JPG').read_bytes()
        thm = (IAW / f'GB{slot:02d}.THM').read_bytes()
        conv = want[nm0] != srcs[nm0]
        nconv += conv
        smp, _ = GR.sampling(got)
        s34b.append((f'{nm0} → GB{slot:02d}：{"转 4:2:2" if conv else "原样"}、= 电脑参考逐字节、缩略图 = jd12 参考',
                     got == want[nm0] and thm == thm_file(want[nm0]) and (smp == [(2, 1), (1, 1), (1, 1)] if conv else got == srcs[nm0]), len(srcs[nm0]), len(got), smp))
    s34b.append(('转了的张数', nconv == len(srcs) - 2, nconv))
    while tab() != 5:
        press('ADJ右')
    press('右')
    first = x[1][0] if x else ('', 0, 0, 0)
    press('OK', limit=200_000_000)
    gbj = (IAW / 'GOODBYE.JPG').read_bytes()
    s34b.append((f'选第 1 张 {first[0]} OK：GOODBYE.JPG = 转好的 4:2:2', gbj == want[first[0]] and GR.sampling(gbj)[0] == [(2, 1), (1, 1), (1, 1)]))
    press('DISP')
    s34b.append(('关菜单：缓冲、转码的内存都放掉了', vf(V_GBX) == 0 and vf(V_THM) == 0 and live() == 0, live()))
    # 量计算量：机里那份 gb422_run 直接跑一张（最大那张），逐条计指令；对照 jd_thumb（V27 起每张导入都要做的缩略图）
    big = max((n for n in srcs if n.startswith('AWWW')), key=lambda n: len(srcs[n]), default='P444.JPG')
    src = srcs[big]
    ia, oa, wa = e.alloc(len(src)), e.alloc(400000), e.alloc(e.call(syms['gb422_work_bytes']))
    e.uc.mem_write(ia, src)

    def counted(fn):
        c = [0]
        h = e.uc.hook_add(UC_HOOK_CODE, lambda uc, a_, sz, u_: c.__setitem__(0, c[0] + 1), None, 1, 0)
        r = fn()
        e.uc.hook_del(h)
        return r, c[0]
    n, cr = counted(lambda: e.call(syms['gb422_run'], ia, len(src), oa, 400000, stack_args=(wa,), limit=2_000_000_000))
    out = bytes(e.uc.mem_read(oa, n))
    conv = want[big]
    ta, tw = e.alloc(300 * 200 * 4 + 64), e.alloc(e.call(syms['jd_work_bytes']))
    ca = e.alloc(len(conv))
    e.uc.mem_write(ca, conv)
    _, ct = counted(lambda: e.call(syms['jd_thumb'], ca, len(conv), ta, 300, stack_args=(200, tw), limit=2_000_000_000))
    _, cn = counted(lambda: e.call(syms['gb422_need'], ia, len(src)))
    s34b.append((f'机里直接跑 {big}：= 电脑参考', out == conv))
    print(f'    （V28 转码一张 {big}：gb422_run {cr} 条指令、gb422_need {cn} 条；对照同一张做缩略图 jd_thumb {ct} 条。只在插卡打开菜单导入新图时跑一次）')
    shutil.rmtree(sdir)
    report(all(t[1] for t in s34b) and live() == 0, f'34b. V28 关机图 4:4:4 → 4:2:2 {s34b}：')

    # 36 V18（reports/v11-plan.md 22.18）：没拍满作废 = 删这一卷记下的照片（请求和原厂 RequestDeleteSingle 一字不差）；
    #    拍摄文件信息配对；清单 / 删除队列；换过卡不删；关菜单后接着删；Fn 指引；片边状态小图（电池 / 白平衡 / 裁切 / 微距）
    s36 = []
    D_E0, D_E1, D_SFI, D_SFID, D_PEND = 2, 3, 4, 9, 12
    SFI_F, MM_VT, H_DEF = 0x534E2FB8, 0x53B4E2B0, 0x5316C3F4
    BAT_OBJ, BAT_ON, BAT_LVL, BAT_EXT = 0x53525D5C, 0x53548748, 0x53548814, 0x535487D0
    STUB36 = (0x5320AD88, 0x5320B0DC, 0x5320AEFC, 0x53228C4C, 0x5322E8A8, 0x532286DC, SFI_F, 0x5320B97C, 0x532B3384,
              0x532B33CC, 0x532B3414, BAT_OBJ, BAT_ON, BAT_LVL, BAT_EXT, 0x53393D28)
    old36 = {a: e.stubs.get(a) for a in STUB36}
    froot, svc, cont, mm = e.alloc(0x40), e.alloc(0x40), e.alloc(0x40), e.alloc(0x40)
    e.w32(mm, MM_VT)
    cur_item = [2, 100, 1]                               # 原厂"当前内容"（比原厂删除用）：存储、文件夹、文件
    e.stub(0x5320AD88, lambda em: froot)
    e.stub(0x5320B0DC, lambda em: mm if em.r(0) == froot else 0)
    e.stub(0x5320AEFC, lambda em: svc if em.r(0) == froot else 0)
    e.stub(0x53228C4C, lambda em: 0x08000000)             # 当前界面 = 取景
    e.stub(0x5320B97C, lambda em: cont)
    e.stub(0x532B3384, lambda em: cur_item[0])
    e.stub(0x532B33CC, lambda em: cur_item[1])
    e.stub(0x532B3414, lambda em: cur_item[2])
    buf_ok = [True]
    e.stub(0x5322E8A8, lambda em: em.alloc(0x20) if buf_ok[0] else 0)
    IAW36 = internal / 'AWWW'
    rid_card = CARD / 'AWWW' / 'ROLLID.DAT'

    def recf(name):
        p = IAW36 / name
        return struct.unpack('<42I', p.read_bytes()) if p.exists() and p.stat().st_size == 168 else None
    # 句柄对象：虚表 +4 / +8 / +0xC（桩），引用数 [+4]
    e.map(0x7FFD0000, 0x1000)
    hcalls = []
    for k in (4, 8, 0xC):
        e.stub(0x7FFD0000 + k, (lambda kk: lambda em: hcalls.append((kk, em.r(0))) or 0)(k))
    hmode = [(1, H_DEF)]                                  # (引用数, 虚表 +0xC)

    def hmake():
        if hmode[0] is None:
            return 0
        rc, c = hmode[0]
        vt, h = e.alloc(0x10), e.alloc(0x20)
        e.w32(vt + 4, 0x7FFD0004)
        e.w32(vt + 8, 0x7FFD0008)
        e.w32(vt + 0xC, c)
        e.w32(h, vt)
        e.w32(h + 4, rc)
        return h
    sent = []

    def send(em):
        sp = em.uc.reg_read(A.UC_ARM_REG_SP)
        pair = em.u32(sp)
        sent.append(dict(svc=em.r(0), msg=em.r(1), buf=bytes(em.uc.mem_read(em.r(2), 0x20)), r3=em.r(3),
                         pair=bytes(em.uc.mem_read(pair, 8)), vd=recf('VOID.DAT'), mm=bytes(em.uc.mem_read(mm + 4, 3))))
        h = hmake()
        em.w32(pair + 4, h)
        sent[-1]['h'] = h
        return 1
    e.stub(0x532286DC, send)
    sfi_calls = []
    e.stub(SFI_F, lambda em: sfi_calls.append((em.r(0), em.r(1), em.r(2), em.r(3))) or 0x5A)
    ent = lambda stg, d, f: stg << 24 | d << 14 | f

    def want_buf(stg, d, f):
        return bytes([0, 0, stg, 0]) + struct.pack('<II', d, f) + bytes(0x14)

    # 36a 删除请求：和原厂 0x5322FA48 一字不差（请求缓冲、消息号、服务对象、句柄对、MediaModel 标志、放句柄）
    def run_del(stock, w=None):
        e.uc.mem_write(mm + 4, bytes(3))
        sent.clear(); hcalls.clear()
        r = e.call(0x5322FA48, mm, 0) if stock else e.call(syms['del_one'], w)
        return r, [dict((k, v) for k, v in x.items() if k not in ('vd', 'h')) for x in sent], bytes(e.uc.mem_read(mm + 4, 3)), \
            [k for k, _ in hcalls], (e.u32(sent[0]['h'] + 4) if sent and sent[0]['h'] else None)
    cmp_ok = []
    for stg, d, f in ((2, 100, 1), (0, 999, 9999), (2, 123, 4567)):
        cur_item[:] = [stg, d, f]
        for hm in ((1, H_DEF), (1, 0x7FFD000C), (2, H_DEF), None):
            hmode[0] = hm
            a, b = run_del(True), run_del(False, ent(stg, d, f))
            cmp_ok.append(a == b and a[0] == 1 and b[1][0]['buf'] == want_buf(stg, d, f) and b[1][0]['msg'] == 0x45411004
                          and b[1][0]['svc'] == svc and b[1][0]['pair'] == bytes(8) and b[2] == b'\x01\x01\x00')
    hmode[0] = (1, H_DEF)
    s36.append(('删除请求和原厂 RequestDeleteSingle 一字不差（三组编号 × 四种句柄：放到 0 两种析构 / 还有引用 / 没句柄）', all(cmp_ok), cmp_ok.count(True)))
    hmode[0] = (1, H_DEF)
    r, _, m3, hc, _ = run_del(False, ent(2, 100, 7))
    s36.append(('放句柄：引用到 0 → +8 再 +4（+0xC = 原厂默认）', hc == [8, 4]))
    e.uc.mem_write(mm + 4, b'\x01')
    sent.clear()
    s36.append(('原厂在忙（[+4] ≠ 0）：不发', e.call(syms['del_one'], ent(2, 100, 7)) == 0 and not sent))
    buf_ok[0] = False
    e.uc.mem_write(mm + 4, bytes(3))
    r = e.call(syms['del_one'], ent(2, 100, 7))
    s36.append(('拿不到请求缓冲：不发、MediaModel 恢复空闲', r == 0 and not sent and e.uc.mem_read(mm + 4, 1) == b'\0'))
    buf_ok[0] = True
    e.w32(mm, 0x53B4E2B4)
    s36.append(('MediaModel 虚表不对：不发', e.call(syms['del_one'], ent(2, 100, 7)) == 0 and not sent))
    e.w32(mm, MM_VT)

    # 36b 拍摄文件信息：0x534E1864 = bl sfi_hook；先照原厂跑；配对
    def sfi(stg, d, f, valid=1, null=False):
        info = e.alloc(8)
        e.uc.mem_write(info + 4, struct.pack('<HH', d, f))
        sfi_calls.clear()
        r = e.call(syms['sfi_hook'], 0x5A5A0000, stg, valid, 0 if null else info)
        return r == 0x5A and sfi_calls == [(0x5A5A0000, stg, valid, 0 if null else info)]
    w0 = e.u32(0x534E1864)
    s36.append(('0x534E1864 = bl sfi_hook，后面 b 0x534E17E4 原样', btarget(0x534E1864) == (0xEB, syms['sfi_hook'])
                and btarget(0x534E1868) == (0xEA, 0x534E17E4)))
    e.call(syms['roll_off'])
    e.call(syms['pend_clear'], 1)
    open_cam_item(0)
    if not rstate()[0] & SW:
        press('右')
    press('DISP')

    def load36(step=1):
        open_cam_item(0)
        if not rstate()[0] & SW:
            press('右')
        while tab() != 1:
            press('ADJ右')
        for _ in range(step):
            press('右')
        n = film()
        press('OK')
        press('OK')                                      # 确认页「装」
        press('DISP')
        disp(2)
        return n
    sfi_ok = [sfi(2, 100, 20)]                           # 上卷前最近一张 = 下限
    n36 = load36()
    sh, rid = recf('SHOTS.DAT'), struct.unpack('<2I', rid_card.read_bytes()) if rid_card.exists() else None
    s36.append(('上卷：机内清单 SH18、n = 0、下限 = 上卷前最近一张；卡上 ROLLID = 卷序号（^ 0x524F4C4C 校验）',
                sh is not None and sh[0] == 0x38314853 and sh[2] == 0 and sh[3] == ent(2, 100, 20) and rid is not None
                and rid[0] == sh[1] and rid[1] == rid[0] ^ 0x524F4C4C and sh[1] != 0 and rstate()[1] == n36, sh and sh[:5], rid))
    serial1 = sh[1] if sh else None
    e.call(syms['pend_clear'], 1)
    encode()
    sfi_ok.append(sfi(2, 100, 21))
    s36.append(('拍完再来信息（拍完存好再发）：配上这一张', dg(D_E0) == ent(2, 100, 21) and dg(D_E1) == 0 and (dg(D_SFID) >> 24) >= 1))
    sfi_ok.append(sfi(2, 100, 22))
    s36.append(('没拍又来一条（回放编辑等）：不配', dg(D_E1) == 0))
    e.call(syms['pend_clear'], 1)
    sfi_ok.append(sfi(2, 100, 23))
    encode()
    s36.append(('信息先到、后拍（另一种时机）：这一条不配', dg(D_E0) == 0))
    sfi_ok.append(sfi(2, 100, 24))
    s36.append(('…下一条配上（还是这一卷的）', dg(D_E0) == ent(2, 100, 24)))
    e.call(syms['pend_clear'], 1)
    encode()
    wbyte(0x44, 1)
    sfi_ok.append(sfi(2, 100, 25))
    wbyte(0x44, 0)
    s36.append(('录像模式：不配', dg(D_E0) == 0))
    encode()
    clock[0] += 10_100
    sfi_ok.append(sfi(2, 100, 26))
    s36.append(('过了 10 秒：不配', dg(D_E0) == 0))
    for bad in ((2, 99, 5, 1, False), (2, 100, 0, 1, False), (2, 1000, 5, 1, False), (2, 100, 10000, 1, False), (2, 100, 5, 0, False), (2, 100, 5, 1, True)):
        encode()
        sfi_ok.append(sfi(*bad))
        if dg(D_E0) != 0 or dg(D_SFI) & 0x3FFFFFF:
            s36.append(('编号不合格：记 0、不配', False, bad))
    s36.append(('编号不合格（文件夹 99 / 1000、文件 0 / 10000、无效、空指针）：记 0、不配', dg(D_E0) == 0))
    for f in (27, 28, 29):
        encode()
        sfi_ok.append(sfi(2, 100, f))
    s36.append(('两格满了：第三张丢掉（只会少删）', (dg(D_E0), dg(D_E1)) == (ent(2, 100, 27), ent(2, 100, 28))))
    s36.append(('sfi_hook 参数原样给原厂、返回原厂的值', all(sfi_ok)))
    e.call(syms['pend_clear'], 1)
    e.w32(AW_RAM + DG_OFF + 4 * D_E0, ent(2, 100, 19))  # 不比下限新
    e.w32(AW_RAM + DG_OFF + 4 * D_E1, ent(2, 100, 30))
    press(0x20)                                          # 菜单关着按非快门键 → 写清单
    sh = recf('SHOTS.DAT')
    s36.append(('写清单：只收比下限新的；两格清空', sh[2] == 1 and sh[5] == ent(2, 100, 30) and dg(D_E0) == 0 and dg(D_E1) == 0, sh[:6]))
    e.w32(AW_RAM + DG_OFF + 4 * D_E0, ent(2, 100, 30))  # 重复
    press(0x20)
    s36.append(('重复的不收', recf('SHOTS.DAT')[2] == 1))
    # 空闲时（路由）写：拍完、最近一次信息都过了 3 秒才写
    encode()
    sfi(2, 100, 31)
    route()
    early = recf('SHOTS.DAT')[2] == 1 and dg(D_E0) == ent(2, 100, 31)
    clock[0] += 3100
    route()
    s36.append(('路由里：3 秒内不写，过了 3 秒写', early and recf('SHOTS.DAT')[2] == 2 and dg(D_E0) == 0))
    e.call(syms['roll_off'])
    e.w32(AW_RAM + DG_OFF + 4 * D_E0, ent(2, 100, 40))
    e.w32(AW_RAM + DG_OFF + 4 * D_PEND, 0x80000000)
    e.call(syms['roll_off'])
    s36.append(('卸卷：待配对、两格都清', dg(D_E0) == 0 and dg(D_PEND) == 0))

    # 36c 关开关作废：12 张（两位数）、确认页 → 删除中 → 一张张删 → 删完
    e.call(syms['pend_clear'], 1)
    sfi(2, 101, 99)
    n36 = load36()
    files36 = list(range(100, 112))
    for f in files36:
        encode()
        sfi(2, 101, f)
        clock[0] += 300
        press('ADJ右')                                    # 过片（按键时写清单）
    sh = recf('SHOTS.DAT')
    s36.append(('拍 12 张：清单 12 个编号、张数 12', sh[2] == 12 and list(sh[5:17]) == [ent(2, 101, f) for f in files36] and rstate()[2] == 12, sh[:4]))
    open_cam_item(0)
    press('左')
    s36.append(('关开关 → 作废确认「这 12 张」', same(vexp('C01C', 0, 12)) and vf(V_MSG18) == 4))
    ser = recf('SHOTS.DAT')[1]
    sent.clear()
    press('OK')
    vd = recf('VOID.DAT')
    f, fl, cnt, seq, ok = rstate()
    s36.append(('OK：卸卷关开关、队列 VD18（k = 0、要装 0）、页「正在删除 12 张」、还没发', same(vexp('C01D', 1, 12)) and vf(V_MSG18) == 5
                and vd is not None and vd[0] == 0x38314456 and vd[1] == ser
                and vd[2] == 12 and vd[3] == 0 and vd[4] == 0 and not f & (SW | LD) and not sent, vd and vd[:5]))
    for a in ('上', 'ADJ右', 'DISP', 'OK', 0x39):
        press(a)
    s36.append(('删除中：键都吃掉（DISP、OK、MENU 也是）', is_open() and vf(V_MSG18) == 5 and not sent))
    order, persist = [], []
    for k in range(12):
        route()
        if len(sent) != k + 1:
            break
        persist.append(sent[-1]['vd'][4] == k + 1)
        order.append(sent[-1]['buf'])
        busy_wait = (route(), len(sent))[1] == k + 1     # 原厂在忙：不发下一条
        e.uc.mem_write(mm + 4, b'\0')
        if not busy_wait:
            break
    s36.append(('一张张删：编号顺序对、每条请求和原厂格式一样', order == [want_buf(2, 101, f) for f in files36], len(order)))
    s36.append(('发之前先把"下一张"写回 VOID.DAT（断电最多少删一张、不重删）', len(persist) == 12 and all(persist)))
    route()
    vd = recf('VOID.DAT')
    s36.append(('删完：页「已删除 12 张」、队列标成做完、放掉队列缓冲', same(vexp('C01E', 2, 12)) and vf(V_MSG18) == 6 and vd[4] == vd[2] == 12
                and vf(0x14C) == 0 and len(sent) == 12))
    press('OK')
    s36.append(('删完页 OK → AWWW相机（开关关 C01A）', same(page('C01A')) and vf(V_MSG18) == 0))
    press('DISP')

    # 36d 换过卡：卡上 ROLLID 对不上 / 没有 → 一张不删（C01F），卷照样作废
    for how in ('换卡', '没标记'):
        e.call(syms['pend_clear'], 1)
        sfi(2, 102, 1)
        load36()
        for f in (2, 3):
            encode()
            sfi(2, 102, f)
            press('ADJ右')
        if how == '换卡':
            rid_card.write_bytes(struct.pack('<2I', 0x1234, 0x1234 ^ 0x524F4C4C))
        else:
            rid_card.unlink()
        vd0 = (IAW36 / 'VOID.DAT').read_bytes()
        open_cam_item(0)
        press('左')
        sent.clear()
        press('OK')
        for _ in range(3):
            route()
        s36.append((f'{how}：一张不删、页 C01F（不画张数）、卷卸了、队列文件不动', same(page('C01F')) and vf(V_MSG18) == 6 and not sent
                    and not rstate()[0] & (SW | LD) and (IAW36 / 'VOID.DAT').read_bytes() == vd0))
        press('OK')
        press('DISP')

    # 36e 中途换卷 + 关菜单后接着删 + 删完装新卷
    e.call(syms['pend_clear'], 1)
    sfi(2, 103, 9)
    n1 = load36()
    for f in (10, 11, 12):
        encode()
        sfi(2, 103, f)
        press('ADJ右')
    press('OK')
    while tab() != 1:
        press('ADJ右')
    press('右')
    n2 = film()
    press('OK')
    s36.append(('换别的卷 → 作废确认「这 3 张」、还没换', same(vexp('C01C', 0, 3)) and cur() == n1 and n2 != n1))
    sent.clear()
    press('OK')
    route()
    e.uc.mem_write(mm + 4, b'\0')
    press(0x05)                                          # 半按：关菜单（队列留在文件里）
    route()
    vd = recf('VOID.DAT')
    s36.append(('删了 1 张时半按关菜单：放掉队列、文件里 k = 1、菜单关着不删', not is_open() and len(sent) == 1 and vd[4] == 1 and vd[3] == n2
                and not rstate()[0] & LD))
    press('OK')
    s36.append(('再打开：接着删（「正在删除 2 张」）', same(vexp('C01D', 1, 2)) and vf(V_MSG18) == 5))
    for _ in range(2):
        route()
        e.uc.mem_write(mm + 4, b'\0')
    route()
    f, fl, cnt, seq, ok = rstate()
    sh = recf('SHOTS.DAT')
    s36.append(('删完：一共 3 条、编号对；装上新卷（第 0 张）、新卷序号', [x['buf'] for x in sent] == [want_buf(2, 103, f) for f in (10, 11, 12)]
                and same(vexp('C01E', 2, 2)) and fl == n2 and cur() == n2 and f & LD and cnt == 0 and sh[2] == 0 and sh[1] != vd[1]))
    press('OK')
    s36.append(('删完页 OK → AWWW相机「当前胶卷」', tab() == 4 and vf(V_CITEM) == 1 and vf(V_MSG18) == 0))
    press('DISP')
    # 接着删之前核对卡上标记：对不上 → 队列标成做完、不删、正常打开
    for f in (13, 14):
        encode()
        sfi(2, 103, f)
        press('ADJ右')
    open_cam_item(0)
    press('左')
    sent.clear()
    press('OK')
    route()
    press(0x05)
    rid_card.write_bytes(struct.pack('<2I', 0x4321, 0x4321 ^ 0x524F4C4C))
    press('OK')
    route()
    vd = recf('VOID.DAT')
    s36.append(('关菜单后换了卡再打开：不接着删、队列标成做完、正常页', len(sent) == 1 and vd[4] == vd[2] and vf(V_MSG18) == 0 and is_open()))
    press('DISP')
    # 原厂一直不回：20 秒停
    e.uc.mem_write(mm + 4, b'\0')                       # 上一段删的那一条：原厂办完
    e.call(syms['pend_clear'], 1)
    sfi(2, 104, 1)
    load36()
    for f in (2, 3):
        encode()
        sfi(2, 104, f)
        press('ADJ右')
    open_cam_item(0)
    press('左')
    sent.clear()
    press('OK')
    route()
    clock[0] += 19_000
    route()
    mid = len(sent) == 1 and vf(V_MSG18) == 5
    clock[0] += 1_100
    route()
    s36.append(('一条删除 20 秒还没办完：停、「已删除 1 张」', mid and len(sent) == 1 and same(vexp('C01E', 2, 1)), mid, len(sent), vf(V_MSG18), vf(0x148)))
    e.uc.mem_write(mm + 4, b'\0')
    press('OK')
    press('DISP')
    # 0 张：不问
    load36()
    open_cam_item(0)
    press('左')
    s36.append(('0 张关开关：不问、直接关', same(page('C01A')) and not rstate()[0] & (SW | LD) and vf(V_MSG18) == 0))
    press('DISP')

    # 36f Fn 指引：虚表 0x53C0AA1C → guide_draw；上着卷不画（清自己的标志），没上卷照原厂
    gcalls = []
    e.stub(0x53393D28, lambda em: gcalls.append(em.r(0)) or 0)
    gv = e.alloc(0x100)
    e.uc.mem_write(gv + 0x40, b'\x01'); e.uc.mem_write(gv + 0xA0, b'\x01\x01\x01')
    live0 = rstate()[0] & LD
    e.call(e.u32(0x53C0AA1C), gv, 0x1234)
    off_ok = gcalls == [gv] and live0 == 0
    # 36g V21 开机 Fn 快捷说明框：更新视图表第 45 项 → fnlist_upd；没上卷照原厂（显示 / 藏原样传）
    fcalls = []
    e.stub(0x53172280, lambda em: fcalls.append((em.r(0), em.r(1), em.r(2))) or 0)
    fctl = e.alloc(0x400)
    e.call(e.u32(0x53B2FBA8), fctl, 45, 1)
    e.call(e.u32(0x53B2FBA8), fctl, 45, 0)
    f_off = fcalls == [(fctl, 45, 1), (fctl, 45, 0)]
    load36()
    fcalls.clear()
    fcnt = [0]
    hf = e.uc.hook_add(UC_HOOK_CODE, lambda uc, a_, s_, u_: fcnt.__setitem__(0, fcnt[0] + 1), None, 1, 0)
    e.call(e.u32(0x53B2FBA8), fctl, 45, 1)
    n_show = fcnt[0]; fcnt[0] = 0
    e.call(e.u32(0x53B2FBA8), fctl, 45, 0)
    e.uc.hook_del(hf)
    print(f'    （V21 Fn 快捷说明框拦截：原厂要显示时一次 {n_show} 条指令（含桩），要藏时 {fcnt[0]} 条；只在原厂刷新取景时各调一次）')
    f_on = fcalls == [(fctl, 45, 0), (fctl, 45, 0)]
    e.stubs.pop(0x53172280, None)
    s36.append(('V21 开机 Fn 快捷说明框：没上卷照原厂（显示照显示）；上着卷一律当藏', f_off and f_on and e.u32(0x53B2FBA8) == syms['fnlist_upd']
                and e.u32(0x53B2FBAC) == 0, fcalls))
    gcalls.clear()
    e.call(e.u32(0x53C0AA1C), gv, 0x1234)
    s36.append(('Fn 指引：没上卷照原厂画；上着卷不画、清掉 +0x40 / +0xA0 / +0xA2', off_ok and gcalls == [] and e.u32(0x53C0AA1C) == syms['guide_draw']
                and bytes(e.uc.mem_read(gv + 0x40, 1)) == b'\0' and bytes(e.uc.mem_read(gv + 0xA0, 3)) == b'\0\x01\0'))
    e.stubs.pop(0x53393D28, None)

    # 36g 片边状态：读法（电池三个原厂取值、白平衡码、裁切浮点、微距）、500 毫秒读一次、变了重画、画面 = make_roll18 参考
    bat = dict(obj=True, on=1, lvl=4, ext=0)
    bholder, bobj = e.alloc(8), e.alloc(0x20)
    e.stub(BAT_OBJ, lambda em: (e.w32(bholder, bobj if bat['obj'] else 0), bholder)[1])
    e.stub(BAT_ON, lambda em: bat['on'] if em.r(0) == bobj else 0xDEAD)
    e.stub(BAT_LVL, lambda em: bat['lvl'] if em.r(0) == bobj else 0xDEAD)
    e.stub(BAT_EXT, lambda em: bat['ext'] if em.r(0) == bobj else 0xDEAD)
    bt = []
    for on, lvl, ext, want in ((1, 0, 0, 0), (1, 1, 0, 0), (1, 2, 0, 1), (1, 3, 0, 2), (1, 4, 0, 3), (1, 5, 0, 0xFF),
                               (0, 0, 0, 4), (0, 0, 1, 4), (0, 0, 2, 4), (0, 0, 3, 0xFF), (2, 4, 0, 4)):
        bat.update(on=on, lvl=lvl, ext=ext)
        bt.append(e.call(syms['st_read']) & 0xFF == want)
    bat['obj'] = False
    bt.append(e.call(syms['st_read']) & 0xFF == 0xFF)
    bat.update(obj=True, on=1, lvl=3)
    s36.append(('电池：用电池 0/1 → 0 格、2/3/4 → 1/2/3 格；外接电 → 4；不认识 / 没对象 → 不画', all(bt), bt))
    ct = []
    for val, want in ((1.0, 0), (1.1, 1), (1.25, 1), (1.4, 1), (1.5, 2), (1.78, 2), (2.9, 2), (3.0, 0), (-1.25, 0), (0.0, 0)):
        e.uc.mem_write(rec() + 0x4C4, struct.pack('<f', val))
        ct.append((e.call(syms['st_read']) >> 16) & 0xFF == want)
    s36.append(('裁切：约 1.25 = 50mm、约 1.78 = 71mm、1.0 / 3.0 以上 / 负数 = 不画', all(ct), ct))
    wbyte(0x178, 0x0B); wbyte(0x110, 1)
    e.uc.mem_write(rec() + 0x4C4, struct.pack('<f', 1.25))
    e.uc.mem_write(rec() + 0x20, struct.pack('<f', 0.0))
    s36.append(('白平衡码、微距原样打包（补偿 0 → 码 16）', e.call(syms['st_read']) == 2 | 0x0B << 8 | 1 << 16 | 1 << 24 | 16 << 25))
    # 曝光补偿：主记录 +0x20 浮点 EV → 1/3 档就近取整、夹到 ±15、+16；和 make_roll18.ev_code 同算法
    et = []
    for val in (0.0, 1 / 3, 0.3, 0.7, -0.7, 1.0, -1.0, 1.7, -2.3, 3.0, -3.0, 3.3, 4.0, -5.0, 5.0, 7.5, -9.0, float('nan'), float('inf'), float('-inf'), -0.0):
        e.uc.mem_write(rec() + 0x20, struct.pack('<f', val))
        got = e.call(syms['st_read'])
        et.append((val, (got >> 25) == RL.ev_code(val) and (got >> 24) & 1 == 1 and got & 0xFFFFFF == 2 | 0x0B << 8 | 1 << 16))
    s36.append(('曝光补偿码 = 参考（1/3 档取整、超出夹住、NaN = 0 档）、不碰微距位', all(x[1] for x in et), [x for x in et if not x[1]]))
    e.uc.mem_write(rec() + 0x20, struct.pack('<f', 0.0))
    for v in rolls():
        detach(v)
    clock[0] += 1000
    e.call(0x5316D0F0, lvc)                              # 取景刷新：建片边视图（状态先都不画）、读状态
    st1 = rst()
    s36.append(('取景刷新：片边视图读到状态（3 格→2、手动白平衡、50mm、微距、补偿 0）', st1 == bytes([2, 0x0B, 1, 1 | 16 << 1]), st1))
    ok1, d1 = roll_screen(rstate()[1], 0, RL.ST_READY)
    noicon = int((full().view('<u4').reshape(H, W) != RL.compose_ref(RART, rstate()[1], 0, RL.ST_READY, False, st=None)).sum())
    s36.append(('片边画面 = make_roll18 参考（带状态小图）、和不带小图的不同', ok1 and noicon > 0, d1, noicon))
    wbyte(0x110, 0)
    clock[0] += 200
    e.call(0x5316D0F0, lvc)
    early = rst() == st1
    clock[0] += 400
    e.call(0x5316D0F0, lvc)
    s36.append(('500 毫秒内不重读；过了重读、变了更新', early and rst() == bytes([2, 0x0B, 1, 16 << 1])))
    for val in (-0.7, 1.7, 3.0, 4.0, -5.0):                # 补偿变了 → 重读、重画；画面（刻度尺 + 尖头 / 超出箭头）= 参考
        e.uc.mem_write(rec() + 0x20, struct.pack('<f', val))
        clock[0] += 600
        e.call(0x5316D0F0, lvc)
        ok3, d3 = roll_screen(rstate()[1], 0, RL.ST_READY)
        s36.append((f'补偿 {val:+.1f}：读到码 {RL.ev_code(val)}、画面 = 参考', ok3 and rst()[3] >> 1 == RL.ev_code(val), d3))
    e.uc.mem_write(rec() + 0x20, struct.pack('<f', 0.0))
    for wbc, show in ((0xFF, True), (0x11, True), (0x80, False), (0x0A, False)):
        wbyte(0x178, wbc)
        clock[0] += 600
        e.call(0x5316D0F0, lvc)
        ok2, d2 = roll_screen(rstate()[1], 0, RL.ST_READY)
        s36.append((f'白平衡码 {wbc:#x}：画面 = 参考（{"有" if show else "不画"}白平衡标）', ok2 and (RL.WB_CODES.get(wbc, 255) != 255) == show, d2))
    wbyte(0x178, 0)
    e.uc.mem_write(rec() + 0x4C4, struct.pack('<f', 1.0))
    e.call(syms['roll_off'])
    for v in rolls():
        detach(v)
    for a, fn in old36.items():
        if fn is None:
            e.stubs.pop(a, None)
        else:
            e.stubs[a] = fn
    report(all(x[1] for x in s36) and live() == 0, f'36. V18 作废删照片 / Fn 指引 / 片边状态 {s36}：')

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
        self.last_main = None                            # V23
        self.desc_bad = []
        self.jcnt0 = 0
        self.e6_expect = False
        self.crop_now = None

    def clear(self):
        self.e.heap = self.mark

    def set_levels(self, lv, movie=0, valid=True):
        e = self.e
        self.lv = tuple(lv) + (0,) * (5 - len(lv)) if valid and not movie else (0, 0, 0, 0, 0)   # V23：描述符核对用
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

    def image(self, w, h, fmt, stride=None, seed=0, kind='photo', off=0, ycap=None):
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
        Y = np.clip(Y, 0, ycap if ycap is not None else 255).astype(np.uint8)   # V22：ycap 模拟胶片曲线把白压低（800T 白 ≈ 232）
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
                   film=self.film, crop=im is self.last_main)   # V23：主图按裁切框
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
        m0 = imgs[0]
        self.last_main = m0
        d0 = self.raw(m0['d'], 0x18) if m0 else None
        e.call(self.syms['jpeg_hook'], vals[0], vals[1], vals[2], vals[3], limit=limit)
        got = {k: e.r(k) for k in range(13)}
        flags_out = e.uc.reg_read(A.UC_ARM_REG_CPSR) >> 28
        want = dict(vals)
        want[1] = (vals[1] + 0xF8) & 0xFFFFFFFF
        # V23：编码时的描述符
        self.crop_now = None
        if m0:
            d1 = self.raw(m0['d'], 0x18)
            asp = self.lv[3] if len(self.lv) > 3 else 0
            if self.e.uc.mem_read(self.rec + 0x4C2, 1)[0]:   # 机内画幅不是 3:2：画幅当 3:2（不裁）
                asp = 0
            r = TM.crop_rect(m0['w'], m0['h'], asp)
            done = (self.res() & 0xF0) == 0xA0 and self.dg(DG_JCNT) != self.jcnt0
            if done and r and not self.e6_expect:
                x0, y0, aw, ah = r
                exp = bytearray(d0)
                struct.pack_into('<II', exp, 4, m0['y'] + y0 * m0['s'] + x0,
                                 m0['c'] + (y0 if m0['fmt'] == 1 else y0 // 2) * m0['s'] + x0)
                struct.pack_into('<HH', exp, 0x10, aw, ah)
                self.crop_now = r
            else:
                exp = d0
            if d1 != bytes(exp):
                self.desc_bad.append(('编码时', m0['w'], m0['h'], asp, hex(self.res()), d0.hex(), d1.hex(), bytes(exp).hex()))
        # V24：不再挂 Execute 结尾（编码器异步读描述符，裁切框要留着）。Execute 之后描述符仍 = 编码时那样；
        # 下一张原厂会按机内画幅重新填描述符 → 这里把描述符写回原样，模拟下一张。
        if m0:
            if self.raw(m0['d'], 0x18) != d1:
                self.desc_bad.append(('Execute 之后描述符又变了', self.raw(m0['d'], 0x18).hex(), d1.hex()))
            self.e.uc.mem_write(m0['d'], bytes(d0))
        self.jcnt0 = self.dg(DG_JCNT)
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
        dexp = 0                                          # V18：方向诊断字（12）让给作废待配对，出图不再写（无卷 = 一直 0）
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
        mask0 = [rig.dg(i) for i in (DG_DFMT, DG_DY, DG_DWH)]      # V13：DY / DWH 借给按键过滤；V18：DFMT（4）让给拍摄文件信息字，出图都不再写
        rig.run([m, sm, None, None])
        Y, C, keep = rig.planes(m)
        mY, mC = rig.model(m, lv, 960)
        Ys, Cs, keep_s = rig.planes(sm)
        sY, sC = rig.model(sm, lv, 960)
        dgw = [rig.dg(i) for i in (DG_DFMT, DG_DY, DG_DWH)]
        want = mask0                                                         # V18：三个字都不动
        parts = dict(主图=np.array_equal(Y, mY) and np.array_equal(C, mC), 框外=keep,
                     预览=np.array_equal(Ys, sY) and np.array_equal(Cs, sC) and keep_s,
                     结果=(rig.res() & 0xFE) == 0xA0 and (rig.res() >> 8) == 2, 诊断=dgw == want)
        s21b.append((f'格式 {fmt} 偏 {off} 行宽 {stride}', all(parts.values()), hex(rig.res()), [k for k, v in parts.items() if not v]))
    report(all(x[1] for x in s21b), f'21b. 1:1 / 裁切（地址偶数、行宽大于宽）照常处理、和模型一致、框外不动、诊断记下描述符（V13：按键过滤借的两个字不动）{s21b}：')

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
    crop_checks(report, rig, full)
    v9_tex_checks(report, rig)
    roll_shot_checks(report, rig)
    report(not rig.desc_bad, f'29a. V24 全程（上面所有出图）主图描述符：编码时 = 裁切框 / 不裁就不动，Execute 之后仍是裁切框（不改回）'
                             f'{rig.desc_bad[:4] or ""}：')


EXIF_SET = 0x535D02E0


def crop_checks(report, rig, full):
    """V23：22c 全尺寸真裁切；29 Exif 宽高。"""
    e = rig.e
    if full:
        bad = []
        for lv, want in (((3, 3, 2, 3, 2), (6000, 2560)), ((2, 0, 1, 2, 0), (4000, 4000)), ((0, 0, 0, 5, 0), (3200, 4000))):
            rig.clear()
            rig.set_levels(lv)
            rig.time = (2026, 12, 4, 20, 15, 33, 0)
            m = rig.image(6000, 4000, 1, stride=6016, seed=50 + lv[3])
            pv = rig.image(720, 480, 1, seed=60 + lv[3])
            t0 = time.time()
            nb = len(rig.desc_bad)
            rig.run([m, pv, None, None], limit=0)
            dt = time.time() - t0
            for im in (m, pv):
                Y, C, keep = rig.planes(im)
                mY, mC = rig.model(im, lv, 6000)
                if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep):
                    bad.append((lv, im['w'], '和模型不同', int((Y != mY).sum()), int((C != mC).sum())))
            r = rig.crop_now
            if not r or (r[2], r[3]) != want or len(rig.desc_bad) != nb:
                bad.append((lv, '描述符', r, rig.desc_bad[nb:]))
            print(f'    （22c 画幅 {TM.ASPECT[lv[3]]}：编码时主图 {r}，仿真 {dt:.1f} 秒）')
        report(not bad, f'22c. V23 全尺寸 6000x4000（行宽 6016）2.35:1 / 1:1 / 4:5：主图按裁切框 = 模型、720x480 预览照旧黑边 = 模型、'
                        f'编码时描述符 = 6000x2560 / 4000x4000 / 3200x4000、之后不改回（V24）{bad or ""}：')

    # 29：Exif 宽高
    seen = []

    def exif_set(em):
        seen.append((em.r(0), em.r(1), em.r(2), em.r(3), em.uc.reg_read(A.UC_ARM_REG_LR)))
        return None
    e.stub(EXIF_SET, exif_set)

    def ex(which, v, now):
        rig.ms = [now, now]
        rig.ms_i = 0
        seen.clear()
        e.call(rig.syms['exif_h' if which else 'exif_w'], 0x11110000, 0x2222, v, 0x3333)
        assert len(seen) == 1, seen
        r0, r1, r2, r3, lr = seen[0]
        return r2 if (r0, r1, r3) == (0x11110000, 0x2222, 0x3333) else ('寄存器', hex(r0), hex(r1), hex(r3))

    s29 = []
    rig.clear()
    rig.set_levels((0, 0, 0, 3))                          # 2.35:1
    m = rig.image(960, 640, 1, stride=976, seed=901)
    rig.run([m, None, None, None])
    t = rig.clock - 10000 + 437                           # run 里的"现在"
    cw, ch = TM.crop_rect(960, 640, 3)[2:]
    s29.append(('裁了：宽不变、高换', (ex(0, 960, t + 1000), ex(1, 640, t + 1000)) == (960, ch)))
    s29.append(('别的值原样', (ex(0, 6000, t + 1000), ex(1, 4000, t + 1000), ex(1, 416, t)) == (6000, 4000, 416)))
    s29.append(('29 秒内还换', ex(1, 640, t + 29000) == ch))
    s29.append(('31 秒后不换', ex(1, 640, t + 31000) == 640))
    rig.clear()
    rig.set_levels((0, 0, 0, 5))                          # 4:5 竖
    m = rig.image(960, 640, 1, stride=976, seed=902)
    rig.run([m, None, None, None])
    t = rig.clock - 10000 + 437
    cw5 = TM.crop_rect(960, 640, 5)[2]
    s29.append(('4:5：宽换、高不变', (ex(0, 960, t), ex(1, 640, t)) == (cw5, 640)))
    rig.clear()
    rig.set_levels((1, 0, 0, 0))                          # 下一张画幅 3:2：记录清掉
    m = rig.image(960, 640, 1, stride=976, seed=903)
    rig.run([m, None, None, None])
    t = rig.clock - 10000 + 437
    s29.append(('下一张不裁：都不换', (ex(0, 960, t), ex(1, 640, t)) == (960, 640)))
    rig.clear()
    rig.set_levels((0, 0, 0, 3))
    m = rig.image(960, 640, 1, stride=976, seed=904)
    rig.run([m, None, None, None])
    t = rig.clock - 10000 + 437
    e.w32(AW_RAM + DG_OFF + 14 * 4, e.u32(AW_RAM + DG_OFF + 14 * 4) ^ 1)   # 记录校验坏了
    s29.append(('记录坏了：不换', ex(1, 640, t) == 640))
    rig.clear()
    rig.set_levels((0, 0, 0, 3), movie=1)                 # 录像模式（jpeg_tex 不出质感，但先清记录）
    m = rig.image(960, 640, 1, stride=976, seed=905)
    rig.set_levels((0, 0, 0, 3))
    rig.run([m, None, None, None])
    rig.set_levels((0, 0, 0, 3), movie=1)
    rig.run([rig.image(960, 640, 1, seed=906), None, None, None])
    t = rig.clock - 10000 + 437
    s29.append(('之后又编了一张没裁的：不换', ex(1, 640, t) == 640))
    rig.set_levels((0, 0, 0, 0))
    e.stubs.pop(EXIF_SET, None)
    report(all(x[1] for x in s29), f'29. V23 Exif 宽高（exif_w / exif_h）：{s29}：')


def roll_shot_checks(report, rig):
    """30. V12 一卷 36 张计数（jpeg_hook 真走一遍，roll_shot 真代码）：主记录里上着卷（第 16 卷），镜像无效"""
    e = rig.e
    SW, LD, WAIT = 1, 2, 4

    def setroll(flags, film=16, cnt=0, seq=3):
        b = bytes([flags, film, cnt, 0, 0, 0, seq, 0, 0, 0xC6, 0x5D ^ flags ^ film ^ cnt ^ seq])
        e.uc.mem_write(rig.rec + 0x85, b)
        e.uc.mem_write(AW_RAM + 0x74, bytes(12))         # 镜像无效、去重字清零

    def rs():
        b = bytes(e.uc.mem_read(rig.rec + 0x85, 11))
        return b[0], b[2], b[0] ^ b[1] ^ b[2] ^ b[6] ^ b[10] == 0x5D and b[9] == 0xC6
    s30 = []
    rig.clear()
    rig.set_levels((0, 0, 0, 0))
    rig.set_film(16)
    big = rig.image(2000, 1200, 1, seed=1)
    big2 = rig.image(2000, 1200, 1, seed=2)
    setroll(SW | LD)
    rig.run([big, None, None], adv=500)
    s30.append(('拍一张：1 张、待过片', rs()[:2] == (SW | LD | WAIT | 0x80, 1) and rs()[2], rs()))
    rig.run([big, None, None, None], adv=500)
    s30.append(('2 秒内同一张再编一次不算（RAW+JPEG）', rs()[1] == 1))
    rig.run([big2, None, None, None], adv=500)
    s30.append(('换一张算', rs()[1] == 2))
    rig.run([big2, None, None, None], adv=3000)
    rig.run([big2, None, None, None], adv=500)
    s30.append(('同一张过了 2 秒算（连拍同一画面）', rs()[1] == 3, rs()))
    e.uc.mem_write(rig.prop + 0xAD9, b'\1')
    rig.run([big, None, None, None])
    e.uc.mem_write(rig.prop + 0xAD9, b'\0')
    e.uc.mem_write(rig.prop + 0xAE7, b'\1')
    rig.run([big2, None, None, None])
    e.uc.mem_write(rig.prop + 0xAE7, b'\0')
    s30.append(('回放编辑（+0xAD9 / +0xAE7）不算', rs()[1] == 3))
    small = rig.image(1600, 1066, 1, seed=3)
    rig.run([small, None, None, None])
    s30.append(('小于 200 万像素不算', rs()[1] == 3))
    e.uc.mem_write(rig.out + 0x10, b'\0')
    rig.run([big, None, None, None])
    e.uc.mem_write(rig.out + 0x10, b'\1')
    s30.append(('输出 +0x10 ≠ 1 不算', rs()[1] == 3))
    e.uc.mem_write(rig.rec + 0x4C0, b'\2')
    rig.run([big, None, None, None])
    e.uc.mem_write(rig.rec + 0x4C0, b'\0')
    s30.append(('RAW+JPEG 算（质感不做）', rs()[1] == 4))
    rig.set_levels((0, 0, 0, 0), movie=1)
    rig.run([big2, None, None, None])
    rig.set_levels((0, 0, 0, 0))
    s30.append(('录像不算', rs()[1] == 4))
    setroll(SW | LD, cnt=10)
    rig.set_levels((1, 0, 0, 0))
    rig.run([big, None, None], adv=500)
    s30.append(('出质感的一张：算', rs()[1] == 11 and rig.res() & 0xF0 == 0xA0, hex(rig.res())))
    rig.run([big, None, None, None], adv=500)
    s30.append(('出过质感后同一块图再编一次（像素已变）不算', rs()[1] == 11, hex(rig.res())))
    rig.set_levels((0, 0, 0, 0))
    setroll(SW | LD, cnt=35)
    rig.run([big2, None, None, None])
    s30.append(('第 36 张 = 拍满（不待过片）', rs()[:2] == (SW | LD | 0x80, 36)))
    rig.run([big, None, None, None])
    s30.append(('拍满后不再计数', rs()[1] == 36))
    setroll(SW, cnt=5)
    rig.run([big, None, None, None])
    s30.append(('没上卷不计数', rs()[:2] == (SW, 5)))
    setroll(SW | LD, cnt=5)
    e.uc.mem_write(rig.rec + 0x8F, b'\0')
    rig.run([big2, None, None, None])
    s30.append(('校验不对 = 没上卷、不计数', rs()[1] == 5))
    e.uc.mem_write(rig.rec + 0x85, bytes(11))
    e.uc.mem_write(AW_RAM + 0x74, bytes(12))
    rig.clear()
    report(all(x[1] for x in s30), f'30. 一卷 36 张计数 {s30}：')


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
                if rig.dg(DG_DIR) != 0 or rig.orient_calls != 1:          # V18：方向不再记进诊断字
                    bad.append((fmt, d, lv, '方向诊断', rig.dg(DG_DIR), rig.orient_calls))
    rig.dir = 0
    report(not bad, f'27. 时间戳（V11 不跟相机方向转：0..5 x 4:2:2 / 4:2:0 x 两种档位都 = 模型，方向照样记进诊断）{bad or ""}：')

    # 27b V19：胶片机日期背——彩色 / 黑白卷、个位 / 两位日期、日期 / 日期 + 时间、4:2:2 / 4:2:0、大图、没有工作区，都 = 模型，且真的画了
    bad, n27 = [], 0
    film0, time0 = rig.film, rig.time
    cases = [(f, t, lv, fmt, w) for f in (5, 18, 31) for t in ((2026, 12, 1, 9, 5, 0, 0), (2026, 12, 31, 23, 59, 0, 0))
             for lv in ((0, 0, 1, 0), (0, 0, 2, 0)) for fmt in (1, 2) for w in (960,)]
    cases += [(5, (2027, 1, 5, 0, 0, 0, 0), (2, 1, 2, 0, 2), 1, 1920), (18, (2026, 10, 10, 10, 10, 0, 0), (0, 0, 1, 1), 2, 1920)]
    for f, t, lv, fmt, w in cases:
        rig.clear()
        rig.set_film(f)
        if f == 31:                                      # 高反差黑白 = 原厂色调 16（cur_film 要色调对上才算 AWWW 装的）
            rig.e.uc.mem_write(rig.rec + 0x1C2, bytes([16]))
        rig.time = t
        rig.set_levels(lv)
        m = rig.image(w, w * 2 // 3, fmt, seed=700 + n27)
        rig.run([m, None, None, None])
        Y, C, keep = rig.planes(m)
        mY, mC = rig.model(m, lv, w)
        drew = int((Y != m['Y']).sum())
        if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep and drew > 0):
            bad.append((f, t[:5], lv, fmt, w, int((Y != mY).sum()), int((C != mC).sum()), drew))
        n27 += 1
    rig.clear()                                          # 没有工作区：只有字芯、没有光晕（模型 work_ok = False）
    rig.set_film(5)
    rig.time = (2026, 12, 1, 9, 5, 0, 0)
    rig.set_levels((0, 0, 1, 0))
    rig.fail_new = True
    m = rig.image(960, 640, 1, seed=790)
    rig.run([m, None, None, None])
    rig.fail_new = False
    Y, C, keep = rig.planes(m)
    mY, mC = rig.model(m, (0, 0, 1, 0), 960, work_ok=False)
    if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep and (Y != m['Y']).any()):
        bad.append(('没有工作区', int((Y != mY).sum()), int((C != mC).sum())))
    rig.set_film(film0)
    rig.time = time0
    report(not bad, f'27b. V19 日期背时间戳（{n27} 种 + 没有工作区）= 模型、都画了 {bad or ""}：')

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
        TM.halo(hY, hC, fmt, (0, 0, 960, 640), TM.halo8() if film == 10 else rig.tabs[4], *rig.tabs[5:7])   # V22：800T 用自己的门槛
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

    # 28c：V22 800T 门槛跟白点。画面白只到 232（800T 胶片曲线的白点），亮点一片顶到 232：
    #      V21 出图模型（tex_model19）一个字节都不动；V22 固件 = V22 模型，亮点周围 Cr 升高；400D 同样的画面两版都不动（门槛没变）。
    bad = []
    for film, fmt in ((10, 1), (10, 2), (36, 1)):
        rig.clear()
        rig.set_levels((0, 0, 0, 0))
        rig.set_film(film)
        m = rig.image(960, 640, fmt, seed=730 + film + fmt, ycap=232)
        assert int(m['Y'].max()) == 232
        rig.run([m, None, None, None])
        Y, C, keep = rig.planes(m)
        mY, mC = rig.model(m, (0, 0, 0, 0), 960)
        oY, oC = m['Y'].copy(), m['C'].copy()
        TM21.process(oY, oC, fmt, (0, 0, 0, 0, 0), rig.time, 256, TM.seed_of(rig.time), rig.tabs, film=film)
        v21_same = np.array_equal(oY, m['Y']) and np.array_equal(oC, m['C'])
        dcr = C[:, 1::2].astype(int) - m['C'][:, 1::2].astype(int)
        if not (np.array_equal(Y, mY) and np.array_equal(C, mC) and keep):
            bad.append((film, fmt, '和 V22 模型不同', int((Y != mY).sum()), int((C != mC).sum())))
        if not v21_same:
            bad.append((film, fmt, 'V21 模型动了（应一点不动）'))
        if film == 10 and (dcr.max() < 8 or dcr.min() < 0):
            bad.append((film, fmt, '800T 没出红晕或方向不对', int(dcr.min()), int(dcr.max())))
        if film == 36 and not rig.unchanged(m):
            bad.append((film, fmt, '400D 白 232 的画面被动了（门槛应没变）'))
        if film == 10:
            print(f'    （28c 800T fmt{fmt}：V21 红晕像素 0；V22 Cr 最多 +{int(dcr.max())}，变了 {int((dcr != 0).sum())} 个色度样本）')
    rig.set_film(0)
    report(not bad, f'28c. V22 800T 白只到 232 也出红晕（V21 不出）= 模型；400D 同画面不动{bad or ""}：')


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


def expo_fmt_checks(report):
    """31. 曝光读数（计划 22.9）：原厂三个格式化函数真跑（APEX 浮点 → 原机取景的写法），参数顺序同 src/v13_roll.s exp_update；
    输出的每个字符都在片边字形表里（tools/make_roll13.py GL_CHARS）"""
    import make_roll18 as RL
    from emu import Emu
    e = Emu(verbose=False, auto_map=True, cpu=A.UC_CPU_ARM_CORTEX_A15)   # 原厂里有 udiv；前端单例没构造 → 读到 0 页 = 普通快门模式、不隐藏
    buf = e.alloc(64)

    def run(fn, v, r2=0, r3=0, sarg=0):
        e.uc.mem_write(buf, bytes(16))
        e.uc.reg_write(A.UC_ARM_REG_S0, struct.unpack('<I', struct.pack('<f', v))[0])
        e.call(fn, 0x77, buf, r2, r3, stack_args=(sarg,), limit=2_000_000)
        return e.cstr(buf)
    TV, AV, ISO = 0x532AAE20, 0x532AB0DC, 0x532AB430
    cases = [(AV, 3.0, 0, 'F2.8'), (AV, 10 / 3, 0, 'F3.2'), (AV, 5.0, 0, 'F5.6'), (AV, 7.0, 0, 'F11'), (AV, 8.0, 0, 'F16'),
             (AV, 3.0, 1, ''), (TV, 8.0, 0, '1/250'), (TV, 12.0, 0, '1/4000'), (TV, 6.0, 0, '1/60'), (TV, 3.0, 0, '1/8'),
             (TV, 1.0, 0, '0.5"'), (TV, 0.0, 0, '1"'), (TV, -5.0, 0, '30"'), (ISO, 5.0, 0, '100'), (ISO, 7.0, 0, '400'),
             (ISO, 10.0, 0, '3200'), (ISO, 7.0, 1, '')]
    res = []
    for fn, v, hide, want in cases:
        got = run(fn, v, hide) if fn != TV else run(fn, v)
        res.append((hex(fn), v, got, got == want))
    auto = run(ISO, 7.0, 0, 1, 1)
    res.append(('ISO：A 且 B → AUTO 字', auto, auto == 'AUTO'))
    aiso = run(ISO, 9.0, 0, 0, 0)               # 自动 ISO（B = 0，src/v13_roll.s exp_update 的自动标志）：原厂照常出测光的数字
    res.append(('自动 ISO（B = 0）出数字', aiso, aiso == '1600'))
    chars = set(''.join(str(x[2]) for x in res[:-2]) + auto + aiso + 'BT')
    miss = sorted(c for c in chars if c not in RL.GL_CHARS)
    report(all(x[-1] for x in res) and not miss, f'31. 曝光读数 · 原厂格式化真跑 {res} 缺字形 {miss}：')


def main():
    ok = [True]

    def report(cond, msg):
        print(msg, '通过' if cond else '失败', flush=True)
        ok[0] &= bool(cond)
    syms, finfo = ui_checks(report)
    expo_fmt_checks(report)
    if '--ui' not in sys.argv:
        tex_checks(report, full='--quick' not in sys.argv)
        tone_checks(report, finfo)
    print('全部通过' if ok[0] else '有失败')
    return ok[0]


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
