@ V8（2026-11-27，按 V7 真机结果改，方案见 reports/v8-plan.md）。以 V7 为底：
@   · 胶片 / 收藏页 OK = 装卷 / 卸卷（选用 / 取消这一卷），菜单不关；卷图右上角标签：已装卷绿底、未装卷灰底；DISP 退出；
@   · 质感只剩四项：颗粒、HDF 柔光、时间戳、画幅（漏光不做了）；质感 / 关于页 OK 不再关菜单，统一 DISP 退出；
@   · 页面整套重新排版（tools/design_v8.py）：页码在顶栏右侧，卡上页面自带顶栏和底栏，固件只盖动态的部分；
@   · 去掉 V7 借原厂 DIGITAL_FILTER 的颗粒 / HDF 挂钩（真机证实不生效）；
@   · 半按 / 全按快门、MENU、PLAY：先关掉菜单再交给原厂（挂在原厂"消息 → 控制器"查找 0x5316F3B8 的入口）；
@   · 诊断一：谁把菜单藏起来的。原厂 SetVisible 0x533AD3C0 入口挂一下：不是我们自己在关、却把我们的视图设成不可见时，
@     记下次数和调用者（lr、再上一层的 lr）；打开时把视图挪到根视图子表最后（画在最上层）；
@   · 质感出图：JPEG 编码前（0x535048E4，GRLife 也挂在这里）直接改主图和同比例的预览图（YCbCr）：画幅黑边、HDF 柔光、
@     时间戳、颗粒。计算部分是 src/tex_fx.c（tools/build_tex.py 编成 src/tex_fx.inc 并进来），参数和参考模型在
@     tools/tex_model.py；这里只负责挂点、档位、本地时间、HDF 工作区、刷缓存回调和诊断。回放里重新编码的图（RAW 显影、
@     调整、旋转等）原厂会在拍摄属性里置"编辑"标志，tex_fx.c 看到就不动。
@     诊断数字显示在 关于 → 本机信息 的信息框下面（次数、结果、耗时、主图描述符）。
    .syntax unified
    .arm
    .text

    .equ BASE,          0x540B5600
    .equ OP_NEW,        0x536AF2A8
    .equ GROUPVIEW_CTOR,0x53393CB4
    .equ SET_VISIBLE,   0x533AD3C0
    .equ VIEW_DRAW,     0x533AB9BC
    .equ NEEDS_DISPLAY, 0x533AD308
    .equ LIVE_HANDLER,  0x5320C844
    .equ LVC_SLOT,      0x55063918
    .equ ROOT_OFF,      0x15C
    .equ KIDS_BEGIN,    0xC
    .equ KIDS_END,      0x10
    .equ VISIBLE_OFF,   0x9E
    .equ RES_GET,       0x53627BDC
    .equ EXISTS,        0x5362E684
    .equ TRY_LOAD,      0x5362DAA0
    .equ FREE_BYTES,    0x5362D478
    .equ USERDATA_GET,  0x5320B31C
    .equ TONE_STORE0,   0x5327B394
    .equ RESET_SHOOT,   0x5326CC40
    .equ PAGE_W,        720
    .equ PAGE_H,        480
    .include "awww8_pages.inc"
    .include "awww8_overlay.inc"
    .equ AWP_MAGIC,     0x31505741      @ "AWP1"
    .equ AWP_DATA,      4 + 256 * 4

    .equ ACT_DISP,      0x36
    .equ ACT_DISP_UP,   0x37
    .equ ACT_DISP_LONG, 0x38
    .equ ACT_OK,        0x32
    .equ ACT_OK_LONG1,  0x33
    .equ ACT_OK_LONG2,  0x34
    .equ ACT_OK_UP,     0x35
    .equ ACT_UP,        0x1A
    .equ ACT_DOWN,      0x1D
    .equ ACT_LEFT,      0x20
    .equ ACT_RIGHT,     0x23
    .equ ACT_ADJ_L,     0x0B
    .equ ACT_ADJ_P,     0x0E
    .equ ACT_ADJ_R,     0x10

    @ 视图对象：GroupView（0xF0）+ 我们的字段
    .equ OBJ_SIZE,      0x160
    .equ PAGE_PTR,      0xF0            @ 卡上读来的页面 / HINT_PAGE / FAV_PAGE / 0
    .equ V_TAB,         0xF4
    .equ V_POS,         0xF8            @ 胶片显示位置 0..FILMS-1
    .equ V_ITEM,        0xFC            @ 质感页当前项目 0..TEX_ITEMS-1
    .equ V_ABOUT,       0x100           @ 关于页当前条目 0..2
    .equ D_HIDES,       0x104           @ 诊断：别人把我们设成不可见的次数（开机以来）
    .equ D_LR1,         0x108           @   最后一次的调用者
    .equ D_LR2,         0x10C           @   再上一层（APCS 帧 [fp-4]；读不到 = 0）
    .equ D_MSG,         0x110           @ 诊断：菜单开着时路由里看到的最后一个快门消息
    .equ J_CNT,         0x114           @ 诊断：关菜单以后质感出图进来的次数（至少一项开着、拍照）
    .equ J_FLAG,        0x118           @   最近一次：tex_run 的结果（低字节 A0/A1 处理了（A1 = HDF 工作区有）、E1 档位或配置不对、
                                        @   E2 拍摄属性不对、E3 回放编辑的图、E4 主图描述符不对、E5 不是写 JPEG 文件的那次编码；次字节 = 处理了几张）
                                        @   | 耗时毫秒 << 16
    .equ J_A,           0x11C           @   第一次：主图描述符 +0..+0x14 六个字 + 结果
    .equ J_B,           0x138           @   最近一次：同上
    .equ HINT_PAGE,     1
    .equ FAV_PAGE,      2
    .equ TAB_FAV,       0
    .equ TAB_FILM,      1
    .equ TAB_TEX,       2
    .equ TAB_ABOUT,     3
    .equ FILMS,         52              @ V8：加 GR1 V49 新增 17 卷（36–52）
    .equ TEX_ITEMS,     4
    .equ ABOUT_ITEMS,   3

    @ 主记录空位（tools/rec_spare_scan.py：原厂读档修正和恢复设置都不碰）
    .equ FILM_OFF,      5               @ +5/+6/+7 三组的胶片号
    .equ FILM_MAGIC_OFF,0xD
    .equ FILM_SUM_OFF,  0xE
    .equ SEL_FLAG_OFF,  0xF             @ = SEL_FLAG：我们自己在写色调，钩子不清胶片号
    .equ SEL_FLAG,      0x5A
    .equ FILM_MAGIC,    0xA7
    .equ FILM_SALT,     0x3C
    .equ EAT_OFF,       0x2F
    .equ EAT_DISP,      0xE7
    .equ EAT_OK,        0xE8
    .equ FAV_MAGIC_OFF, 0x37            @ 收藏：+0x1D/1E/1F/35/36/3E/3F = 52 卷的星（V7 只有前 5 个字节、35 卷），+0x37 标志，+0x3D 校验
    .equ FAV_BYTES,     7               @   +0x3E/+0x3F 是 V4D / V5D 诊断用过的空位（diag_bytes），V7 起一直是 0，所以 V7 存的星和校验原样有效
    .equ FAV_SUM_OFF,   0x3D
    .equ FAV_MAGIC,     0x5F
    .equ FAV_SALT,      0x6B
    .equ TEX_MAGIC_OFF, 0x63            @ 质感：+0x55/56/61/62 = 四项的档位（颗粒、HDF、时间戳、画幅），+0x63 标志，+0x69 校验
    .equ TEX_SUM_OFF,   0x69
    .equ TEX_MAGIC,     0x3E
    .equ TEX_SALT,      0x51
    .equ USER_REC_PTR,  0x55063F34      @ 主记录指针（同 film_tone.s）
    .equ VIS_CONT,      0x533AD3C4      @ 原厂 SetVisible 第二条
    .equ ROUTE_CONT,    0x5316F3BC      @ 原厂消息路由第二条
    .equ L1_TABLE,      0x53004000      @ 一级页表（静态，TTBR0）
    .equ DRAM_INST,     0x536BBC30      @ 原厂：取 DramController 实例
    .equ CACHE_FLUSH,   0x536BBC3C      @ 原厂：DataCacheFlushAddr（实例, 地址, 长度）= 写回 + 作废（c7,c14,1；超过 256KB 原厂改刷整个缓存）
    .equ OP_DELETE,     0x536AF2E4      @ 原厂 operator delete
    .equ DT_INST,       0x536BD838      @ 原厂：日期时间服务（对象 +4 = 时钟）；Exif 写修改时间时也是这样取
    .equ LOCAL_TIME,    0x536B6510      @ 原厂：取本地时间（时钟, 时间结构）：+0 年 u16、+2 月、+3 日、+4 时、+5 分、+6 秒、+8 毫秒 u16
    .equ NOW_MS,        0x536AFBE4      @ 原厂：当前时刻（u64 毫秒写到 r0 指的地方），用来量出图耗时
    .equ WORK_LEN,      98304           @ HDF 工作区（tex_fx.c 的 WORK_LEN）
    @ tex_fx.c 的 job_t（偏移在 C 里有 _Static_assert）
    .equ JOB_CFG,       0x00
    .equ JOB_GRAIN,     0x04            @ +0x04 颗粒、+0x08 HDF、+0x0C 时间戳、+0x10 画幅
    .equ JOB_HDF,       0x08
    .equ JOB_YEAR,      0x14            @ +0x14 年、月、日、时、分、秒、毫秒（各一个字）
    .equ JOB_TAB,       0x30
    .equ JOB_WORK,      0x34
    .equ JOB_FLUSH,     0x38
    .equ JOB_RES,       0x3C
    .equ JOB_DESC,      0x40
    .equ JOB_SIZE,      0x58
    .equ JOB_TM,        JOB_SIZE        @ 后面跟 16 字节的时间结构、两个 u64 时刻
    .equ JOB_T0,        JOB_SIZE + 16
    .equ JOB_T1,        JOB_SIZE + 24
    .equ JOB_ALL,       JOB_SIZE + 32
    .equ MSG_S1,        0x0101          @ 消息低 16 位 = 0x100 + 开关序号（S1 半按 1、S2 全按 2、MENU 4、PLAY 27）
    .equ MSG_S2,        0x0102
    .equ MSG_MENU,      0x0104
    .equ MSG_PLAY,      0x011B
    .equ DIAG_MAGIC_OFF,0x76            @ V4D / V5D 的诊断记录标志
    .equ DIAG_MAGIC,    0xD4
    .equ TONE_STD,      11
    .equ TONE_KICK,     12
    .equ TONE_POSITIVE, 17
    .equ TONE_NEGATIVE, 22
    .equ TONE_HICON,    16

blob_start:

@ ---------------------------------------------------------------------------
@ awww_on_action(r0 = ActionModel, r1 = 动作号) -> r0（1 = 已处理）
awww_on_action:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    bl      user_rec
    subs    r6, r0, #0
    beq     5f
    bl      diag_clear
    ldrb    r1, [r6, #EAT_OFF]          @ 刚关了卡：吞掉这次按键随后的长按 / 松开；别的动作先清标志再照常处理
    cmp     r1, #EAT_DISP
    beq     2f
    cmp     r1, #EAT_OK
    bne     5f
    cmp     r5, #ACT_OK_LONG1
    cmpne   r5, #ACT_OK_LONG2
    beq     4f
    mov     r1, #0
    strb    r1, [r6, #EAT_OFF]
    cmp     r5, #ACT_OK_UP
    beq     4f
    b       5f
2:  cmp     r5, #ACT_DISP_LONG
    beq     4f
    mov     r1, #0
    strb    r1, [r6, #EAT_OFF]
    cmp     r5, #ACT_DISP_UP
    bne     5f
4:  mov     r0, #1
    pop     {r4, r5, r6, r7, r8, pc}

5:  bl      find_view
    subs    r6, r0, #0
    beq     10f
    ldrb    r0, [r6, #VISIBLE_OFF]
    cmp     r0, #0
    beq     10f
    mov     r0, r6                      @ 打开中
    mov     r1, r5
    bl      on_key
    b       30f

10: cmp     r5, #ACT_OK                 @ 没打开：只认 OK（取景画面原厂对 OK 无动作）
    bne     90f
    cmp     r6, #0
    bne     12f
    bl      find_view
    subs    r0, r1, #0
    beq     90f
    bl      attach
    subs    r6, r0, #0
    beq     90f
12: mov     r0, r6
    bl      open_view
30: mov     r0, #1
    pop     {r4, r5, r6, r7, r8, pc}

90: mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, lr}
    ldr     pc, =LIVE_HANDLER

@ open_view(r0 = 视图)：跳到当前选中的那一卷（没有就停在上次的位置），按当前标签读页，显示。
open_view:
    push    {r4, lr}
    mov     r4, r0
    bl      cur_film
    cmp     r0, #0
    beq     1f
    bl      pos_of
    cmp     r0, #0
    strge   r0, [r4, #V_POS]
1:  mov     r0, r4
    bl      show_tab
    mov     r0, r4
    bl      bring_top
    mov     r0, r4
    mov     r1, #1
    ldr     r3, =SET_VISIBLE
    blx     r3
    pop     {r4, pc}

@ close_view(r0 = 视图, r1 = 吞键标志 EAT_DISP / EAT_OK)：隐藏，摘下并释放页面，记下吞键标志。
close_view:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r6, r1
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
    mov     r0, r4
    mov     r1, #0
    bl      set_page
    mov     r0, #0                      @ 诊断二从关菜单以后重新记
    str     r0, [r4, #J_CNT]
    str     r0, [r4, #J_FLAG]
    bl      user_rec
    cmp     r0, #0
    strbne  r6, [r0, #EAT_OFF]
    pop     {r4, r5, r6, pc}

@ on_key(r0 = 视图, r1 = 动作号)：打开中的按键。
on_key:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    cmp     r5, #ACT_DISP
    bne     1f
    mov     r1, #EAT_DISP
    bl      close_view
    b       99f
1:  ldr     r0, [r4, #PAGE_PTR]
    cmp     r0, #HINT_PAGE              @ 提示页（卡上没有 AWWW 文件）：只认 OK / DISP 关闭
    bne     2f
    cmp     r5, #ACT_OK
    bne     99f
    b       98f
2:  cmp     r5, #ACT_ADJ_L
    beq     40f
    cmp     r5, #ACT_ADJ_P
    cmpne   r5, #ACT_ADJ_R
    beq     41f
    ldr     r6, [r4, #V_TAB]
    cmp     r6, #TAB_TEX
    beq     60f
    cmp     r6, #TAB_ABOUT
    beq     70f
    ldr     r0, [r4, #PAGE_PTR]         @ 胶片 / 收藏
    cmp     r0, #FAV_PAGE               @ 收藏空页：只认 ADJ / DISP（上面已处理）
    beq     99f
3:  cmp     r5, #ACT_UP
    beq     50f
    cmp     r5, #ACT_OK
    beq     55f
    cmp     r5, #ACT_RIGHT
    moveq   r7, #1
    beq     45f
    cmp     r5, #ACT_LEFT
    moveq   r7, #FILMS - 1              @ 往回一格 = 往前 FILMS-1 格
    beq     45f
    b       99f

40: ldr     r0, [r4, #V_TAB]            @ ADJ 左：上一个标签
    add     r0, r0, #3
    b       42f
41: ldr     r0, [r4, #V_TAB]            @ ADJ 右 / 按：下一个标签
    add     r0, r0, #1
42: and     r0, r0, #3
    str     r0, [r4, #V_TAB]
    mov     r0, r4
    bl      show_tab
    b       99f

45: cmp     r6, #TAB_FAV
    beq     47f
    ldr     r1, [r4, #V_POS]            @ 胶片页：新位置 = (位置 + r7) mod FILMS；读不到就停在原页
    add     r1, r1, r7
    cmp     r1, #FILMS
    subhs   r1, r1, #FILMS
    mov     r0, r4
    bl      goto_pos
    b       99f
47: ldr     r0, [r4, #V_POS]            @ 收藏页：往这个方向找下一卷有星的
    mov     r1, r7
    bl      fav_next
    cmp     r0, #0
    blt     48f
    ldr     r1, [r4, #V_POS]
    cmp     r0, r1
    beq     99f
    mov     r1, r0
    mov     r0, r4
    bl      goto_pos
    b       99f
48: mov     r0, r4                      @ 一卷有星的都没有了 → show_tab 给收藏空页
    bl      show_tab
    b       99f

50: ldr     r0, [r4, #V_POS]            @ ↑：加星 / 去星，只重画
    bl      film_at
    bl      fav_toggle
    mov     r0, r4
    ldr     r3, =NEEDS_DISPLAY
    blx     r3
    b       99f

55: ldr     r0, [r4, #V_POS]            @ OK：装卷（选用这一卷）/ 卸卷（已经是当前这卷 = 取消），菜单不关，只重画标签
    bl      film_at
    mov     r7, r0
    bl      cur_film
    cmp     r0, r7
    bne     56f
    bl      deselect_film
    b       57f
56: mov     r0, r7
    bl      select_film
57: mov     r0, r4
    ldr     r3, =NEEDS_DISPLAY
    blx     r3
    b       99f

60: ldr     r7, [r4, #V_ITEM]           @ 质感页（OK 不关菜单）
    cmp     r5, #ACT_UP
    bne     62f
    subs    r7, r7, #1
    movlt   r7, #TEX_ITEMS - 1
    b       64f
62: cmp     r5, #ACT_DOWN
    bne     63f
    add     r7, r7, #1
    cmp     r7, #TEX_ITEMS
    movhs   r7, #0
    b       64f
63: cmp     r5, #ACT_RIGHT
    moveq   r1, #1
    beq     65f
    cmp     r5, #ACT_LEFT
    bne     99f
    mvn     r1, #0
65: mov     r0, r7
    bl      tex_step
    b       66f
64: str     r7, [r4, #V_ITEM]
66: mov     r0, r4
    bl      show_tab
    b       99f

70: ldr     r7, [r4, #V_ABOUT]          @ 关于页（OK 不关菜单）
    cmp     r5, #ACT_UP
    bne     72f
    subs    r7, r7, #1
    movlt   r7, #ABOUT_ITEMS - 1
    b       73f
72: cmp     r5, #ACT_DOWN
    bne     99f
    add     r7, r7, #1
    cmp     r7, #ABOUT_ITEMS
    movhs   r7, #0
73: str     r7, [r4, #V_ABOUT]
    mov     r0, r4
    bl      show_tab
    b       99f

98: mov     r0, r4                      @ OK 关闭
    mov     r1, #EAT_OK
    bl      close_view
99: pop     {r4, r5, r6, r7, r8, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 页面

@ show_tab(r0 = 视图)：按当前标签和位置读页、换上。
show_tab:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r0, [r4, #V_TAB]
    cmp     r0, #TAB_FAV
    beq     10f
    cmp     r0, #TAB_TEX
    beq     20f
    cmp     r0, #TAB_ABOUT
    beq     30f
    ldr     r0, [r4, #V_POS]            @ 胶片
    bl      film_name
    b       50f
10: ldr     r0, [r4, #V_POS]            @ 收藏：当前这卷没星就往后找；一卷都没有 → 收藏空页
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    bne     11f
    ldr     r0, [r4, #V_POS]
    mov     r1, #1
    bl      fav_next
    cmp     r0, #0
    movlt   r0, #FAV_PAGE
    blt     60f
    str     r0, [r4, #V_POS]
11: ldr     r0, [r4, #V_POS]
    bl      film_name
    b       50f
20: ldr     r5, [r4, #V_ITEM]           @ 质感：S0<项目+1><档位 A..>
    mov     r0, r5
    bl      tex_get
    add     r0, r0, #'A'
    lsl     r0, r0, #24
    add     r1, r5, #'1'
    orr     r0, r0, r1, lsl #16
    ldr     r1, =('S' | ('0' << 8))
    orr     r0, r0, r1
    b       50f
30: ldr     r0, [r4, #V_ABOUT]          @ 关于：A0<条目+1>A
    add     r0, r0, #'1'
    lsl     r0, r0, #16
    ldr     r1, =('A' | ('0' << 8) | ('A' << 24))
    orr     r0, r0, r1
50: bl      load_page
    cmp     r0, #0
    moveq   r0, #HINT_PAGE              @ 卡上没有或读失败：提示页
60: mov     r1, r0
    mov     r0, r4
    bl      set_page
    pop     {r4, r5, r6, pc}

@ goto_pos(r0 = 视图, r1 = 胶片显示位置)：读到了才换页、记位置；读不到停在原页。
goto_pos:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, r5
    bl      film_name
    bl      load_page
    cmp     r0, #0
    beq     9f
    mov     r1, r0
    mov     r0, r4
    bl      set_page
    str     r5, [r4, #V_POS]
9:  pop     {r4, r5, r6, pc}

@ film_name(r0 = 显示位置) -> r0 = 文件名 4 个字符 "Rnn" + "A"（小端拼成一个字）
film_name:
    push    {r4, lr}
    bl      film_at
    mov     r1, #'0'
1:  cmp     r0, #10
    subhs   r0, r0, #10
    addhs   r1, r1, #1
    bhs     1b
    add     r0, r0, #'0'
    lsl     r0, r0, #16
    orr     r0, r0, r1, lsl #8
    orr     r0, r0, #'R'
    orr     r0, r0, #('A' << 24)
    pop     {r4, pc}

@ load_page(r0 = 文件名 4 个字符) -> r0 = 页面缓冲 / 0。路径 "C:\AWWW\xxxx.AWP" 在栈上拼（代码区只读）。
@ 先 Exists（第三个参数 0 = 不打日志），再 TryLoadBytes 定长 PAGE_FILE。
load_page:
    push    {r4, r5, r6, lr}
    sub     sp, sp, #24
    ldr     r1, =0x415C3A43             @ "C:\A"
    str     r1, [sp]
    ldr     r1, =0x5C575757             @ "WWW\"
    str     r1, [sp, #4]
    str     r0, [sp, #8]
    ldr     r1, =0x5057412E             @ ".AWP"
    str     r1, [sp, #12]
    mov     r1, #0
    str     r1, [sp, #16]
    bl      res_get
    subs    r5, r0, #0
    beq     8f
    mov     r1, sp
    mov     r2, #0
    ldr     r3, =EXISTS
    blx     r3
    cmp     r0, #0
    beq     8f
    mov     r0, r5
    mov     r1, sp
    ldr     r2, =PAGE_FILE
    ldr     r3, =TRY_LOAD
    blx     r3
    b       9f
8:  mov     r0, #0
9:  add     sp, sp, #24
    pop     {r4, r5, r6, pc}

@ set_page(r0 = 视图, r1 = 新页面 / 特殊值 / 0)：换上、标脏重画，最后释放旧页（特殊值不释放；新旧相同不释放）。
set_page:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    ldr     r5, [r4, #PAGE_PTR]
    str     r1, [r4, #PAGE_PTR]
    cmp     r1, r5
    moveq   r5, #0
    ldr     r3, =NEEDS_DISPLAY
    blx     r3
    cmp     r5, #FAV_PAGE
    bls     9f
    bl      res_get
    cmp     r0, #0
    beq     9f
    mov     r1, r5
    ldr     r3, =FREE_BYTES
    blx     r3
9:  pop     {r4, r5, r6, pc}

@ res_get() -> r0 = Resource 对象（[单例 + 4]），可能为 0
res_get:
    push    {r4, lr}
    ldr     r3, =RES_GET
    blx     r3
    cmp     r0, #0
    ldrne   r0, [r0, #4]
    pop     {r4, pc}

@ ---------------------------------------------------------------------------
@ 视图

@ find_view() -> r0 = 根视图子视图表里虚表是我们的那一个 / 0，r1 = 根视图 / 0
find_view:
    ldr     r1, =LVC_SLOT
    ldr     r1, [r1]
    cmp     r1, #0
    beq     8f
    ldr     r1, [r1, #ROOT_OFF]
    cmp     r1, #0
    beq     8f
    ldr     r2, [r1, #KIDS_BEGIN]
    ldr     r3, [r1, #KIDS_END]
    cmp     r2, #0
    beq     9f
    ldr     ip, =BASE + (awww_vtable - blob_start)
1:  cmp     r2, r3
    bhs     9f
    ldr     r0, [r2], #4
    cmp     r0, #0
    beq     1b
    ldr     r0, [r0]
    cmp     r0, ip
    bne     1b
    ldr     r0, [r2, #-4]
    bx      lr
8:  mov     r1, #0
9:  mov     r0, #0
    bx      lr

@ attach(r0 = 根视图) -> r0 = 新视图（隐藏，字段初始化：胶片标签、第 0 卷）/ 0
attach:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r0, #OBJ_SIZE
    ldr     r3, =OP_NEW
    blx     r3
    subs    r6, r0, #0
    beq     9f
    sub     sp, sp, #8
    ldr     r3, =PAGE_H
    str     r3, [sp]
    mov     r0, r6
    mov     r1, #0
    mov     r2, #0
    ldr     r3, =PAGE_W
    ldr     ip, =GROUPVIEW_CTOR
    blx     ip
    add     sp, sp, #8
    ldr     r0, =BASE + (awww_vtable - blob_start)
    str     r0, [r6]
    mov     r0, #0
    str     r0, [r6, #PAGE_PTR]
    str     r0, [r6, #V_POS]
    str     r0, [r6, #V_ITEM]
    str     r0, [r6, #V_ABOUT]
    mov     r0, #TAB_FILM
    str     r0, [r6, #V_TAB]
    mov     r0, #0                      @ V8 诊断字段清零
    add     r1, r6, #D_HIDES
    add     r2, r6, #OBJ_SIZE
1:  str     r0, [r1], #4
    cmp     r1, r2
    blo     1b
    mov     r0, r4                      @ 根视图->AddChild(视图)：加在最上层
    mov     r1, r6
    ldr     r3, [r4]
    ldr     r3, [r3, #0x30]
    blx     r3
    mov     r0, r6
    mov     r1, #0
    ldr     r3, =SET_VISIBLE
    blx     r3
9:  mov     r0, r6
    pop     {r4, r5, r6, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 主记录

@ user_rec() -> r0 = 主记录 / 0，r1 = 用户设置对象
user_rec:
    push    {r4, lr}
    ldr     r3, =USERDATA_GET
    blx     r3
    mov     r1, r0
    cmp     r0, #0
    ldrne   r0, [r0, #4]
    pop     {r4, pc}

@ diag_clear(r0 = 主记录)：V4D / V5D 留下的诊断记录整组清零（标志最后清）。只改 r1–r3。
diag_clear:
    ldrb    r1, [r0, #DIAG_MAGIC_OFF]
    cmp     r1, #DIAG_MAGIC
    bxne    lr
    ldr     r1, =BASE + (diag_bytes - blob_start)
    mov     r2, #0
1:  ldrb    r3, [r1], #1
    cmp     r3, #0
    bxeq    lr
    strb    r2, [r0, r3]
    b       1b

@ cur_film() -> r0 = 当前组选中的胶片号 1..FILMS / 0。
@ 拟合胶片：当前组色调 = 标准且影子胶片号有效；理光正片 / 负片 / 高反差黑白：当前组色调就是原厂那个模式。
cur_film:
    push    {r4, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    ldrb    r1, [r4, #0x1C0]            @ V8：录像也用胶片色，这里不再排除录像（选 / 取消在录像里仍然不动）
    cmp     r1, #2
    bhi     8f
    add     r2, r4, r1, lsl #1
    ldrb    r2, [r2, #0x1C2]
    mov     r0, #1
    cmp     r2, #TONE_POSITIVE
    popeq   {r4, pc}
    mov     r0, #2
    cmp     r2, #TONE_NEGATIVE
    popeq   {r4, pc}
    mov     r0, #31
    cmp     r2, #TONE_HICON
    popeq   {r4, pc}
    cmp     r2, #TONE_STD
    bne     8f
    bl      film_valid
    cmp     r0, #0
    beq     8f
    add     r2, r4, r1
    ldrb    r0, [r2, #FILM_OFF]
    cmp     r0, #3
    blo     8f
    cmp     r0, #FILMS
    bhi     8f
    cmp     r0, #31
    popne   {r4, pc}
8:  mov     r0, #0
    pop     {r4, pc}

@ film_valid(r4 = 主记录) -> r0 = 1 / 0。只改 r0、r3。
film_valid:
    ldrb    r0, [r4, #FILM_MAGIC_OFF]
    cmp     r0, #FILM_MAGIC
    bne     8f
    ldrb    r0, [r4, #FILM_OFF]
    ldrb    r3, [r4, #FILM_OFF + 1]
    eor     r0, r0, r3
    ldrb    r3, [r4, #FILM_OFF + 2]
    eor     r0, r0, r3
    eor     r0, r0, #FILM_SALT
    ldrb    r3, [r4, #FILM_SUM_OFF]
    cmp     r0, r3
    moveq   r0, #1
    bxeq    lr
8:  mov     r0, #0
    bx      lr

@ film_seal(r4 = 主记录)：写标志字节和校验。只改 r0、r3。
film_seal:
    mov     r0, #FILM_MAGIC
    strb    r0, [r4, #FILM_MAGIC_OFF]
    ldrb    r0, [r4, #FILM_OFF]
    ldrb    r3, [r4, #FILM_OFF + 1]
    eor     r0, r0, r3
    ldrb    r3, [r4, #FILM_OFF + 2]
    eor     r0, r0, r3
    eor     r0, r0, #FILM_SALT
    strb    r0, [r4, #FILM_SUM_OFF]
    bx      lr

@ film_init(r4 = 主记录)：标志或校验不对（出厂时空位里是残留）就把三组胶片号清零再封好。只改 r0、r3。
film_init:
    push    {lr}
    bl      film_valid
    cmp     r0, #0
    popne   {pc}
    strb    r0, [r4, #FILM_OFF]
    strb    r0, [r4, #FILM_OFF + 1]
    strb    r0, [r4, #FILM_OFF + 2]
    bl      film_seal
    pop     {pc}

@ select_film(r0 = 胶片号 1..FILMS)：
@ 理光正片 / 负片 / 高反差黑白 → 当前组色调写成原厂的 17 / 22 / 16（写函数的钩子顺带清掉这一组的胶片号）；
@ 拟合胶片 → 记上新胶片号，在"正在选胶片"标志下写 鲜艳 12 → 标准 11（V2–V5D 真机验证过的做法）。
select_film:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r5, r0
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r6, r1
    ldrb    r0, [r4, #0x44]
    cmp     r0, #0
    bne     9f
    ldrb    r8, [r4, #0x1C0]
    cmp     r8, #2
    bhi     9f
    ldr     r7, =TONE_STORE0
    add     r7, r7, r8, lsl #5
    mov     r1, #TONE_STD
    cmp     r5, #1
    moveq   r1, #TONE_POSITIVE
    cmp     r5, #2
    moveq   r1, #TONE_NEGATIVE
    cmp     r5, #31
    moveq   r1, #TONE_HICON
    cmp     r1, #TONE_STD
    beq     5f
    mov     r0, r6
    blx     r7
    b       9f
5:  bl      film_init                   @ 和 V5D 一样（真机验证过）：先记胶片号、置标志，再写 12 → 11
    add     r0, r4, r8
    strb    r5, [r0, #FILM_OFF]
    bl      film_seal
    mov     r0, #SEL_FLAG
    strb    r0, [r4, #SEL_FLAG_OFF]
    mov     r0, r6
    mov     r1, #TONE_KICK
    blx     r7
    mov     r0, r6
    mov     r1, #TONE_STD
    blx     r7
    bl      user_rec
    cmp     r0, #0
    movne   r1, #0
    strbne  r1, [r0, #SEL_FLAG_OFF]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ deselect_film()：回到标准、不带胶片。当前是拟合胶片：写 鲜艳 12 → 标准 11（钩子照常清胶片号）；原厂模式：直接写标准。
deselect_film:
    push    {r4, r5, r6, r7, r8, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    mov     r6, r1
    ldrb    r0, [r4, #0x44]
    cmp     r0, #0
    bne     9f
    ldrb    r8, [r4, #0x1C0]
    cmp     r8, #2
    bhi     9f
    ldr     r7, =TONE_STORE0
    add     r7, r7, r8, lsl #5
    mov     r0, #0
    strb    r0, [r4, #SEL_FLAG_OFF]
    add     r2, r4, r8, lsl #1
    ldrb    r2, [r2, #0x1C2]
    cmp     r2, #TONE_STD
    bne     5f
    mov     r0, r6
    mov     r1, #TONE_KICK
    blx     r7
5:  mov     r0, r6
    mov     r1, #TONE_STD
    blx     r7
9:  pop     {r4, r5, r6, r7, r8, pc}

@ 原厂改色调时清掉这一组的胶片号（0x5327B3A4 / B3C4 / B3E4 的 strb r1,[r3,#0x1c2/4/6] → bl tone_store_hookN）。
@ 进 r3 = 主记录、r1 = 新色调；原样写色调；主记录 +0xF = 0x5A（我们自己在选）就不清。除记录字节外寄存器全部保持。
tone_store_hook0:
    strb    r1, [r3, #0x1C2]
    push    {r0, r2, r3, r4, lr}
    mov     r2, #0
    b       1f
tone_store_hook1:
    strb    r1, [r3, #0x1C4]
    push    {r0, r2, r3, r4, lr}
    mov     r2, #1
    b       1f
tone_store_hook2:
    strb    r1, [r3, #0x1C6]
    push    {r0, r2, r3, r4, lr}
    mov     r2, #2
1:  ldrb    r0, [r3, #SEL_FLAG_OFF]
    cmp     r0, #SEL_FLAG
    popeq   {r0, r2, r3, r4, pc}
    mov     r4, r3
    bl      film_init
    add     r3, r4, r2
    mov     r0, #0
    strb    r0, [r3, #FILM_OFF]
    bl      film_seal
    pop     {r0, r2, r3, r4, pc}

@ 恢复设置（拍摄设置部分）：0x5327A0FC 的 bl RESET_SHOOT → bl reset_hook。先跑原厂，再把 8 份记录的胶片号作废。
@ 收藏和质感设置不清（和 GR1 一样，恢复设置只管拍摄参数）。
reset_hook:
    push    {r4, r5, r6, lr}
    mov     r6, r0
    ldr     r3, =RESET_SHOOT
    blx     r3
    mov     r5, #4
1:  ldr     r4, [r6, r5]
    cmp     r4, #0
    movne   r0, #0
    strbne  r0, [r4, #FILM_MAGIC_OFF]
    strbne  r0, [r4, #SEL_FLAG_OFF]
    add     r5, r5, #4
    cmp     r5, #0x24
    blo     1b
    pop     {r4, r5, r6, pc}

@ ---------------------------------------------------------------------------
@ 胶片顺序和收藏

@ film_at(r0 = 显示位置) -> r0 = 胶片号。只改 r0、r1。
film_at:
    ldr     r1, =BASE + (film_order - blob_start)
    ldrb    r0, [r1, r0]
    bx      lr

@ pos_of(r0 = 胶片号) -> r0 = 显示位置 / -1。只改 r0–r2。
pos_of:
    ldr     r1, =BASE + (film_order - blob_start)
    mov     r2, #0
1:  ldrb    r3, [r1, r2]
    cmp     r3, r0
    moveq   r0, r2
    bxeq    lr
    add     r2, r2, #1
    cmp     r2, #FILMS
    blo     1b
    mvn     r0, #0
    bx      lr

@ fav_valid(r4 = 主记录) -> r0 = 1 / 0。只改 r0–r2、ip。
fav_valid:
    ldrb    r0, [r4, #FAV_MAGIC_OFF]
    cmp     r0, #FAV_MAGIC
    movne   r0, #0
    bxne    lr
    push    {lr}
    bl      fav_sum
    ldrb    r1, [r4, #FAV_SUM_OFF]
    cmp     r0, r1
    moveq   r0, #1
    movne   r0, #0
    pop     {pc}

@ fav_sum(r4 = 主记录) -> r0 = 七个字节异或 ^ FAV_SALT。只改 r0–r2、ip。
fav_sum:
    mov     r0, #FAV_SALT
    ldr     r1, =BASE + (fav_offs - blob_start)
    mov     r2, #FAV_BYTES
1:  ldrb    ip, [r1], #1
    ldrb    ip, [r4, ip]
    eor     r0, r0, ip
    subs    r2, r2, #1
    bne     1b
    bx      lr

@ fav_test(r0 = 胶片号) -> r0 = 1 有星 / 0
fav_test:
    push    {r4, r5, r6, lr}
    sub     r5, r0, #1
    cmp     r5, #FILMS
    bhs     8f
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    bl      fav_valid
    cmp     r0, #0
    beq     8f
    ldr     r1, =BASE + (fav_offs - blob_start)
    ldrb    r1, [r1, r5, lsr #3]
    ldrb    r1, [r4, r1]
    and     r2, r5, #7
    lsr     r1, r1, r2
    and     r0, r1, #1
    pop     {r4, r5, r6, pc}
8:  mov     r0, #0
    pop     {r4, r5, r6, pc}

@ fav_toggle(r0 = 胶片号)：加星 / 去星。空位里是残留（标志或校验不对）就先清零。
fav_toggle:
    push    {r4, r5, r6, lr}
    sub     r5, r0, #1
    cmp     r5, #FILMS
    bhs     9f
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    bl      fav_valid
    cmp     r0, #0
    bne     2f
    ldr     r1, =BASE + (fav_offs - blob_start)
    mov     r2, #FAV_BYTES
1:  ldrb    r3, [r1], #1
    strb    r0, [r4, r3]
    subs    r2, r2, #1
    bne     1b
2:  ldr     r1, =BASE + (fav_offs - blob_start)
    ldrb    r1, [r1, r5, lsr #3]
    ldrb    r3, [r4, r1]
    and     r2, r5, #7
    mov     r0, #1
    eor     r3, r3, r0, lsl r2
    strb    r3, [r4, r1]
    mov     r0, #FAV_MAGIC
    strb    r0, [r4, #FAV_MAGIC_OFF]
    bl      fav_sum
    strb    r0, [r4, #FAV_SUM_OFF]
9:  pop     {r4, r5, r6, pc}

@ fav_next(r0 = 起点位置, r1 = 步长 1 / FILMS-1) -> r0 = 往这个方向第一卷有星的位置（最后才回到起点自己）/ -1
fav_next:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, #FILMS
1:  add     r4, r4, r5
    cmp     r4, #FILMS
    subhs   r4, r4, #FILMS
    mov     r0, r4
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    movne   r0, r4
    popne   {r4, r5, r6, pc}
    subs    r6, r6, #1
    bne     1b
    mvn     r0, #0
    pop     {r4, r5, r6, pc}

@ fav_count(r0 = 当前位置) -> r0 = 收藏几卷，r1 = 当前是第几卷（按显示顺序；当前没星 → 0）
fav_count:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, #0
    mov     r6, #0
    mov     r7, #0
    mov     r8, #0
1:  mov     r0, r5
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    beq     2f
    add     r6, r6, #1
    cmp     r5, r4
    addls   r7, r7, #1
    moveq   r8, #1
2:  add     r5, r5, #1
    cmp     r5, #FILMS
    blo     1b
    mov     r0, r6
    cmp     r8, #0
    movne   r1, r7
    moveq   r1, #0
    pop     {r4, r5, r6, r7, r8, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 质感设置

@ tex_valid(r4 = 主记录) -> r0 = 1 / 0。只改 r0–r2、ip。
tex_valid:
    ldrb    r0, [r4, #TEX_MAGIC_OFF]
    cmp     r0, #TEX_MAGIC
    movne   r0, #0
    bxne    lr
    push    {lr}
    bl      tex_sum
    ldrb    r1, [r4, #TEX_SUM_OFF]
    cmp     r0, r1
    moveq   r0, #1
    movne   r0, #0
    pop     {pc}

@ tex_sum(r4 = 主记录) -> r0 = 四项档位异或 ^ TEX_SALT。只改 r0–r2、ip。
tex_sum:
    mov     r0, #TEX_SALT
    ldr     r1, =BASE + (tex_offs - blob_start)
    mov     r2, #TEX_ITEMS
1:  ldrb    ip, [r1], #1
    ldrb    ip, [r4, ip]
    eor     r0, r0, ip
    subs    r2, r2, #1
    bne     1b
    bx      lr

@ tex_get(r0 = 项目) -> r0 = 档位（设置无效或越界 → 0 = 关 / 3:2）
tex_get:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    bl      tex_valid
    cmp     r0, #0
    beq     8f
    ldr     r1, =BASE + (tex_offs - blob_start)
    ldrb    r1, [r1, r5]
    ldrb    r0, [r4, r1]
    ldr     r2, =BASE + (tex_levels - blob_start)
    ldrb    r2, [r2, r5]
    cmp     r0, r2
    movhs   r0, #0
    pop     {r4, r5, r6, pc}
8:  mov     r0, #0
    pop     {r4, r5, r6, pc}

@ tex_step(r0 = 项目, r1 = +1 / -1)：这一项换到下一档 / 上一档（循环），写回主记录并封好。
tex_step:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r5, r0
    mov     r6, r1
    bl      user_rec
    subs    r4, r0, #0
    beq     9f
    bl      tex_valid
    cmp     r0, #0
    bne     2f
    ldr     r1, =BASE + (tex_offs - blob_start)
    mov     r2, #TEX_ITEMS
1:  ldrb    r3, [r1], #1
    strb    r0, [r4, r3]
    subs    r2, r2, #1
    bne     1b
2:  ldr     r1, =BASE + (tex_offs - blob_start)
    ldrb    r7, [r1, r5]
    ldrb    r0, [r4, r7]
    ldr     r2, =BASE + (tex_levels - blob_start)
    ldrb    r2, [r2, r5]
    cmp     r0, r2
    movhs   r0, #0
    adds    r0, r0, r6
    submi   r0, r2, #1
    cmp     r0, r2
    movhs   r0, #0
    strb    r0, [r4, r7]
    mov     r0, #TEX_MAGIC
    strb    r0, [r4, #TEX_MAGIC_OFF]
    bl      tex_sum
    strb    r0, [r4, #TEX_SUM_OFF]
9:  pop     {r4, r5, r6, r7, r8, pc}

@ ---------------------------------------------------------------------------
@ V8 挂点和诊断

@ l1_ok(r0 = 地址, r1 = 要写？) -> r0 = 1 / 0。查一级页表：段映射、可访问（要写的再查 APX = 0）。
@ 一级页表是静态的（0x53004000），粗页表（不是段）一律当不行。只改 r0–r3。
l1_ok:
    ldr     r2, =L1_TABLE
    lsr     r3, r0, #20
    ldr     r2, [r2, r3, lsl #2]
    and     r3, r2, #3
    cmp     r3, #2
    bne     8f
    ubfx    r3, r2, #10, #2             @ AP
    cmp     r3, #0
    beq     8f
    cmp     r1, #0
    beq     7f
    tst     r2, #0x8000                 @ APX = 1：只读
    bne     8f
7:  mov     r0, #1
    bx      lr
8:  mov     r0, #0
    bx      lr

@ vis_hook：原厂 SetVisible(视图, 可见) 入口（0x533AD3C0 的 ldrb r2,[r0,#0x9e] → b vis_hook）。
@ 对象是我们的视图、要设成不可见、现在可见、调用者不在我们自己的代码里 → 记次数和调用者。
@ 入口时 r2、r3、ip 原厂没用（第一条就把 r2 覆盖了）；别的寄存器原样交回。
vis_hook:
    ldr     r2, [r0]
    ldr     r3, =BASE + (awww_vtable - blob_start)
    cmp     r2, r3
    bne     9f
    cmp     r1, #0
    bne     9f
    ldrb    r2, [r0, #VISIBLE_OFF]
    cmp     r2, #0
    beq     9f
    ldr     r3, =BASE
    cmp     lr, r3
    blo     1f
    ldr     r3, =BASE + (blob_end - blob_start)
    cmp     lr, r3
    blo     9f                          @ 我们自己在关
1:  push    {r0, r1, r4, lr}
    mov     r4, r0
    ldr     r2, [r4, #D_HIDES]
    add     r2, r2, #1
    str     r2, [r4, #D_HIDES]
    str     lr, [r4, #D_LR1]
    mov     r2, #0
    str     r2, [r4, #D_LR2]
    tst     fp, #3
    bne     2f
    sub     r0, fp, #4
    mov     r1, #0
    bl      l1_ok
    cmp     r0, #0
    ldrne   r2, [fp, #-4]
    strne   r2, [r4, #D_LR2]
2:  pop     {r0, r1, r4, lr}
9:  ldrb    r2, [r0, #VISIBLE_OFF]      @ 原厂第一条
    ldr     pc, =VIS_CONT

@ route_hook：原厂消息路由 0x5316F3B8(仓库, 消息) 入口（movw r3,#0x13b → b route_hook）。
@ 菜单开着时按下 半按 / 全按快门、MENU、PLAY：先关菜单，消息照常交给原厂（半按照常对焦，和原厂菜单一样）。寄存器原样交回。
route_hook:
    push    {r0, r1, r2, r3, ip, lr}
    mov     r0, r1
    bl      route_check
    pop     {r0, r1, r2, r3, ip, lr}
    movw    r3, #0x13b                  @ 原厂第一条
    ldr     pc, =ROUTE_CONT

route_check:
    push    {r4, r5, r6, lr}
    mov     r5, r0
    lsr     r0, r5, #24
    cmp     r0, #2                      @ 只认按下
    bne     9f
    bic     r6, r5, #0xFF000000
    sub     r6, r6, #0x100              @ 开关序号
    cmp     r6, #MSG_S1 - 0x100
    cmpne   r6, #MSG_S2 - 0x100
    cmpne   r6, #MSG_MENU - 0x100
    cmpne   r6, #MSG_PLAY - 0x100
    bne     9f
    bl      find_view
    subs    r4, r0, #0
    beq     9f
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     9f
    str     r5, [r4, #D_MSG]
    mov     r0, r4
    mov     r1, #0
    bl      close_view
9:  pop     {r4, r5, r6, pc}

@ bring_top(r0 = 视图)：把视图挪到根视图子视图表的最后（最后加的画在最上层）。
bring_top:
    push    {r4, lr}
    mov     r4, r0
    bl      find_view
    cmp     r0, r4
    bne     9f
    ldr     r2, [r1, #KIDS_BEGIN]
    ldr     r3, [r1, #KIDS_END]
1:  cmp     r2, r3
    bhs     9f
    ldr     r0, [r2], #4
    cmp     r0, r4
    bne     1b
2:  cmp     r2, r3                      @ r2 = 我们后面那一格：后面的往前挪一格
    bhs     3f
    ldr     r0, [r2]
    str     r0, [r2, #-4]
    add     r2, r2, #4
    b       2b
3:  str     r4, [r3, #-4]
9:  pop     {r4, pc}

@ jpeg_hook：JpegEncodeMacroProcess::Execute 发编码请求前（0x535048E4 的 add r1,r1,#0xf8 → bl jpeg_hook）。
@ r4 = 编码配置。全部寄存器和标志原样交回，再做原厂那条 add。
jpeg_hook:
    push    {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
    mrs     r5, apsr
    push    {r5, r6}
    mov     r0, r4
    bl      jpeg_tex
    pop     {r5, r6}
    msr     APSR_nzcvq, r5
    pop     {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
    add     r1, r1, #0xF8               @ 原厂这一条
    bx      lr

@ jpeg_tex(r0 = 编码配置)：拍照（不是录像）、质感设置有效、至少一项不是"关 / 3:2"时：
@   job ← 配置、四项档位、本地时间、表、刷缓存回调、HDF 工作区（HDF 开着才申请，用完释放）→ tex_run（src/tex_fx.c）；
@   诊断：J_CNT 加一，J_FLAG = 结果 | 耗时毫秒 << 16，J_B = 主图描述符 + 结果，第一次时 J_A 也写。
jpeg_tex:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r10, sp
    sub     sp, sp, #JOB_ALL
    bic     sp, sp, #7
    mov     r4, sp
    mov     r5, r0
    bl      user_rec
    cmp     r0, #0
    beq     99f
    ldrb    r0, [r0, #0x44]             @ 录像不管
    cmp     r0, #0
    bne     99f
    mov     r0, #0
    mov     r1, #0
1:  str     r0, [r4, r1]
    add     r1, r1, #4
    cmp     r1, #JOB_ALL
    blo     1b
    str     r5, [r4, #JOB_CFG]
    mov     r6, #0                      @ r6 = 四项档位或起来
    mov     r7, #0
2:  mov     r0, r7
    bl      tex_get
    add     r1, r4, #JOB_GRAIN
    str     r0, [r1, r7, lsl #2]
    orr     r6, r6, r0
    add     r7, r7, #1
    cmp     r7, #TEX_ITEMS
    blo     2b
    cmp     r6, #0
    beq     99f
    ldr     r3, =DT_INST                @ 本地时间
    blx     r3
    ldr     r0, [r0, #4]
    add     r1, r4, #JOB_TM
    ldr     r3, =LOCAL_TIME
    blx     r3
    add     r1, r4, #JOB_TM
    add     r2, r4, #JOB_YEAR
    ldrh    r0, [r1]
    str     r0, [r2]
    ldrb    r0, [r1, #2]
    str     r0, [r2, #4]
    ldrb    r0, [r1, #3]
    str     r0, [r2, #8]
    ldrb    r0, [r1, #4]
    str     r0, [r2, #12]
    ldrb    r0, [r1, #5]
    str     r0, [r2, #16]
    ldrb    r0, [r1, #6]
    str     r0, [r2, #20]
    ldrh    r0, [r1, #8]
    str     r0, [r2, #24]
    ldr     r0, =BASE + (tex_tables - blob_start)
    str     r0, [r4, #JOB_TAB]
    ldr     r0, =BASE + (tex_flush - blob_start)
    str     r0, [r4, #JOB_FLUSH]
    ldr     r0, [r4, #JOB_HDF]
    cmp     r0, #0
    beq     3f
    ldr     r0, =WORK_LEN
    ldr     r3, =OP_NEW
    blx     r3
    str     r0, [r4, #JOB_WORK]
3:  add     r0, r4, #JOB_T0
    ldr     r3, =NOW_MS
    blx     r3
    mov     r0, r4
    bl      tex_run
    add     r0, r4, #JOB_T1
    ldr     r3, =NOW_MS
    blx     r3
    ldr     r0, [r4, #JOB_WORK]
    cmp     r0, #0
    beq     4f
    ldr     r3, =OP_DELETE
    blx     r3
4:  bl      find_view
    subs    r7, r0, #0
    beq     99f
    ldr     r0, [r7, #J_CNT]
    add     r0, r0, #1
    str     r0, [r7, #J_CNT]
    ldr     r1, [r4, #JOB_T1]
    ldr     r2, [r4, #JOB_T0]
    sub     r1, r1, r2
    ldr     r2, =0xFFFF
    cmp     r1, r2
    movhi   r1, r2
    ldr     r2, [r4, #JOB_RES]
    bic     r2, r2, #0xFF000000
    bic     r2, r2, #0x00FF0000
    orr     r2, r2, r1, lsl #16
    str     r2, [r7, #J_FLAG]
    add     r0, r7, #J_B
    bl      jt_rec
    ldr     r0, [r7, #J_CNT]
    cmp     r0, #1
    bne     99f
    add     r0, r7, #J_A
    bl      jt_rec
99: mov     sp, r10
    pop     {r4, r5, r6, r7, r8, r9, r10, pc}

@ jt_rec(r0 = 目的)：r4 = job；主图描述符 6 个字 + 结果
jt_rec:
    mov     r1, #0
    add     r2, r4, #JOB_DESC
1:  ldr     r3, [r2, r1]
    str     r3, [r0, r1]
    add     r1, r1, #4
    cmp     r1, #24
    blo     1b
    ldr     r3, [r4, #JOB_RES]
    str     r3, [r0, #24]
    bx      lr

@ tex_flush(r0 = 地址, r1 = 长度)：原厂 DataCacheFlushAddr（写回 + 作废）。tex_fx.c 读像素前、写完后各刷一遍。
tex_flush:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     r3, =DRAM_INST
    blx     r3
    mov     r1, r4
    mov     r2, r5
    ldr     r3, =CACHE_FLUSH
    blx     r3
    pop     {r4, r5, r6, pc}

    .ltorg

@ hex_put(r0 = 数, r1 = x | y << 16, r4 = 画布, r5 = 行字节数)：8 位十六进制
hex_put:
    push    {r6, r7, r8, lr}
    mov     r6, r0
    mov     r7, r1
    mov     r8, #28
1:  lsr     r0, r6, r8
    and     r0, r0, #15
    add     r0, r0, #OV_HEX
    mov     r1, r4
    mov     r2, r5
    mov     r3, r7
    bl      ov_blit_at
    add     r7, r7, #HEX_W
    subs    r8, r8, #4
    bpl     1b
    pop     {r6, r7, r8, pc}

@ diag_draw(r0 = 画布像素, r1 = 行字节数, r2 = 视图)：关于 → 本机信息 的信息框下面，4 行 x 4 个字（顺序见 diag_offs）。
    .equ DIAG_X,        252
    .equ DIAG_Y,        328
    .equ DIAG_DX,       8 * HEX_W + 12
    .equ DIAG_DY,       20
diag_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, r2
    ldr     r7, =BASE + (diag_offs - blob_start)
    mov     r8, #0
1:  lsl     r0, r8, #1
    ldrh    r0, [r7, r0]
    ldr     r0, [r6, r0]
    and     r1, r8, #3
    mov     r2, #DIAG_DX
    mul     r1, r1, r2
    add     r1, r1, #DIAG_X
    lsr     r2, r8, #2
    mov     r3, #DIAG_DY
    mul     r2, r2, r3
    add     r2, r2, #DIAG_Y
    orr     r1, r1, r2, lsl #16
    bl      hex_put
    add     r8, r8, #1
    cmp     r8, #16
    blo     1b
    pop     {r4, r5, r6, r7, r8, r9, r10, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ awww_draw(r0 = 视图, r1 = 画布)：虚表 +0x4C。可见、画布至少 720x480、32 位时，把页面游程直接解到画布上，再盖叠加图；最后调基类 Draw。
@ 卡上的文件可能坏：开头不是 "AWP1" 就不画；每一对都查边界，不满足就停，只会少画，不会写出画布。
awww_draw:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     r4, r0
    mov     r5, r1
    ldrb    r0, [r4, #VISIBLE_OFF]
    cmp     r0, #0
    beq     8f
    ldr     r6, [r4, #PAGE_PTR]
    cmp     r6, #0
    beq     8f
    ldrb    r0, [r5, #2]
    cmp     r0, #5
    bne     8f
    ldrh    r0, [r5, #0x1C]
    ldr     r2, =PAGE_W
    cmp     r0, r2
    blo     8f
    ldrh    r0, [r5, #0x1E]
    cmp     r0, #PAGE_H
    blo     8f
    ldr     r7, [r5, #8]
    cmp     r7, #0
    beq     8f
    ldrh    r8, [r5, #0x18]
    lsl     r8, r8, #2
    cmp     r6, #FAV_PAGE
    beq     30f
    cmp     r6, #HINT_PAGE
    beq     10f
    ldr     r0, [r6]
    ldr     r1, =AWP_MAGIC
    cmp     r0, r1
    bne     8f
    add     r0, r6, #4
    add     r1, r0, #AWP_DATA - 4
    ldr     ip, =PAGE_FILE
    add     ip, r6, ip
    b       20f
10: ldr     r0, =BASE + (hint_data - blob_start)
    add     r1, r0, #64
    ldr     ip, =BASE + (hint_end - blob_start)
20: mov     r9, #PAGE_H
21: mov     r2, r7
    ldr     r3, =PAGE_W
22: add     r6, r1, #2
    cmp     r6, ip
    bhi     8f
    ldrb    r6, [r1], #1
    ldrb    r10, [r1], #1
    cmp     r6, #0
    beq     8f
    cmp     r6, r3
    bhi     8f
    ldr     r10, [r0, r10, lsl #2]
    sub     r3, r3, r6
23: str     r10, [r2], #4
    subs    r6, r6, #1
    bne     23b
    cmp     r3, #0
    bne     22b
    add     r7, r7, r8
    subs    r9, r9, #1
    bne     21b
    ldr     r6, [r4, #PAGE_PTR]
    cmp     r6, #HINT_PAGE
    beq     8f
    ldr     r0, [r5, #8]
    mov     r1, r8
    mov     r2, r4
    bl      ov_page
    b       8f
30: ldr     r0, [r5, #8]
    mov     r1, r8
    bl      ov_empty
8:  mov     r0, r4
    mov     r1, r5
    pop     {r4, r5, r6, r7, r8, r9, r10, lr}
    ldr     pc, =VIEW_DRAW

@ ov_blit(r0 = 第几块, r1 = 画布像素, r2 = 一行字节数)：整块不透明地画到它自己的位置（src/awww8_overlay.bin）。
@ ov_blit_at：同上，r3 = x | y << 16 指定位置（-1 = 用块自己的位置）。
ov_blit:
    mvn     r3, #0
ov_blit_at:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    mov     lr, r3
    cmp     r0, #OV_COUNT
    bhs     9f
    ldr     r4, =BASE + (ov_data - blob_start)
    add     r3, r4, #1024
    ldr     r3, [r3, r0, lsl #2]
    add     r3, r4, r3
    ldrh    r5, [r3]
    ldrh    r6, [r3, #2]
    cmn     lr, #1
    uxthne  r5, lr
    lsrne   r6, lr, #16
    ldrh    r7, [r3, #4]
    ldrh    r8, [r3, #6]
    add     r3, r3, #8
    mla     r9, r6, r2, r1
    add     r9, r9, r5, lsl #2
1:  mov     r10, r9
    mov     r5, r7
2:  ldrb    r6, [r3], #1
    ldrb    ip, [r3], #1
    cmp     r6, #0
    beq     9f
    cmp     r6, r5
    bhi     9f
    ldr     ip, [r4, ip, lsl #2]
    sub     r5, r5, r6
3:  str     ip, [r10], #4
    subs    r6, r6, #1
    bne     3b
    cmp     r5, #0
    bne     2b
    add     r9, r9, r2
    subs    r8, r8, #1
    bne     1b
9:  pop     {r4, r5, r6, r7, r8, r9, r10, pc}

@ ov_two(r0 = 0..99, r1 = 十位那组的第一块，r4 = 画布，r5 = 行字节数)
ov_two:
    push    {r6, r7, r8, lr}
    mov     r7, #0
1:  cmp     r0, #10
    subhs   r0, r0, #10
    addhs   r7, r7, #1
    bhs     1b
    mov     r6, r0
    add     r8, r1, #10
    add     r0, r1, r7
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    add     r0, r8, r6
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    pop     {r6, r7, r8, pc}

@ ov_page(r0 = 画布像素, r1 = 行字节数, r2 = 视图)：卡上的页画完之后盖的（页面自带顶栏、底栏和胶片页的页码）。
@ 收藏：盖收藏顶栏（收藏标签亮）和页码 kk / mm。胶片 / 收藏：星标、装卷标签（当前这卷 = 已装卷绿底，否则未装卷灰底）。
@ 关于 → 本机信息：信息框下面盖诊断数字。
ov_page:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, r2
    ldr     r7, [r6, #V_TAB]
    cmp     r7, #TAB_FAV
    bne     2f
    mov     r0, #OV_TAB_FAV
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    ldr     r0, [r6, #V_POS]
    bl      fav_count
    mov     r8, r0
    mov     r0, r1
    mov     r1, #OV_DIG
    bl      ov_two
    mov     r0, r8
    mov     r1, #OV_DIG + 20
    bl      ov_two
2:  cmp     r7, #TAB_FILM
    bhi     5f
    ldr     r0, [r6, #V_POS]
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    moveq   r0, #OV_STAR_OFF
    movne   r0, #OV_STAR_ON
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    ldr     r0, [r6, #V_POS]
    bl      film_at
    mov     r8, r0
    bl      cur_film
    cmp     r0, r8
    moveq   r0, #OV_BADGE_ON
    movne   r0, #OV_BADGE_OFF
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    b       9f
5:  cmp     r7, #TAB_ABOUT
    bne     9f
    ldr     r0, [r6, #V_ABOUT]
    cmp     r0, #0
    bne     9f
    mov     r0, r4
    mov     r1, r5
    mov     r2, r6
    bl      diag_draw
9:  pop     {r4, r5, r6, r7, r8, pc}

@ ov_empty(r0 = 画布像素, r1 = 行字节数)：收藏空页（整页一块）
ov_empty:
    push    {r4, lr}
    mov     r2, r1
    mov     r1, r0
    mov     r0, #OV_FAV_EMPTY
    bl      ov_blit
    pop     {r4, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 质感出图的计算部分：src/tex_fx.c 编出来的（tools/build_tex.py 生成 src/tex_fx.inc，别手改）
    .p2align 4
    .include "tex_fx.inc"
    .p2align 2

@ ---------------------------------------------------------------------------
@ 只读数据
film_order:                             @ 52 卷的显示顺序（胶片号），tools/build_v8.py 核对和 tools/film_order.py 的 ORDER8 一致
    .byte   1, 2, 31, 29, 30, 13, 12, 20, 28, 16, 19, 15, 5, 21, 6, 8
    .byte   11, 3, 35, 9, 4, 22, 23, 27, 17, 38, 47, 39, 36, 48, 49, 37
    .byte   46, 7, 26, 14, 10, 40, 41, 24, 25, 18, 52, 32, 33, 34, 43, 44
    .byte   45, 42, 50, 51
fav_offs:
    .byte   0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x3E, 0x3F
tex_offs:                               @ 颗粒、HDF 柔光、时间戳、画幅（V8 去掉漏光，+0x57 空出来）
    .byte   0x55, 0x56, 0x61, 0x62
tex_levels:                             @ 每项几档（和卡上 S01A–D、S02A–D、S03A–C、S04A–H 对应）
    .byte   4, 4, 3, 8
diag_offs:                              @ 诊断显示：4 行 x 4 个字（视图里的偏移）
    .hword  D_HIDES, D_LR1, D_LR2, D_MSG
    .hword  J_CNT, J_FLAG, J_A + 0x00, J_A + 0x04
    .hword  J_A + 0x08, J_A + 0x0C, J_A + 0x10, J_A + 0x14
    .hword  J_A + 0x18, J_B + 0x04, J_B + 0x10, J_B + 0x14
diag_bytes:                             @ V4D / V5D 诊断记录占的字节；标志 +0x76 放最后
    .byte   0x1D, 0x1E, 0x1F, 0x35, 0x36, 0x37, 0x3D, 0x3E, 0x3F, 0x55, 0x56, 0x57
    .byte   0x61, 0x62, 0x63, 0x69, 0x6A, 0x6B, 0x75, 0x77, 0x76, 0

@ 虚表：GroupView（0x53C0A160）的 22 项拷贝，前面带 offset-to-top 和 typeinfo，+0x4C 换成 awww_draw。
    .align 2
    .word   0
    .word   0x53C0A1B8
awww_vtable:
    .word   0x53393C30, 0x53393C58, 0x533AC888, 0x533AD634
    .word   0x533AB3C4, 0x53390C2C, 0x533AB548, 0x533AD318
    .word   0x533AB3CC, 0x533AB4D4, 0x533AB5D8, 0x533AC120
    .word   0x533ABA64, 0x53393BE8, 0x533AB46C, 0x533ACE44
    .word   0x533AB484, 0x53393C88, 0x533AB48C
    .word   BASE + (awww_draw - blob_start)
    .word   0x533AB4CC, 0x533AB7D4

    .align 2
hint_data:
    .incbin "awww_hint.bin"
hint_end:
    .align 2
ov_data:
    .incbin "awww8_overlay.bin"
    .p2align 4
tex_tables:                             @ 颗粒纹理 + 查找表（tools/tex_model.py 生成）
    .incbin "tex_tables.bin"
    .align 2
blob_end:
