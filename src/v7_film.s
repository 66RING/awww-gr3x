@ V7：完整 AWWW 菜单（2026-11-26，机主要求把剩下的功能一起做完、统一上机测）。
@ 以真机验证过的 V5D 为底（OK 入口、主记录存状态、DISP 关卡后吞掉松开），并入仿真里做过的完整菜单（src/awww_view.s）：
@   · 顶部四个标签：收藏 / 胶片 / 质感 / 关于，ADJ 左 = 上一个、ADJ 右 / 按 = 下一个（循环）；
@   · 胶片：← → 按显示顺序换卷（35 卷，循环），↑ 加星 / 去星，OK = 选用这卷并关闭（已经是当前这卷 = 取消，回标准）；
@   · 收藏：只在加了星的卷之间翻，页码"第几卷 / 收藏几卷"；一卷都没有 → 收藏空页；
@   · 质感：↑ ↓ 选项目（颗粒、HDF 柔光、漏光、时间戳、画幅），← → 换档（存进主记录，开关机保留），OK 关闭；
@     这一版只存设置、显示对应的状态页；出图效果另外接（见 reports/texture-research.md）；
@   · 关于：↑ ↓ 换条目（本机信息、免责协议、开发目的）；
@   · DISP 关闭；打开时其余按键全部吞掉。
@ 整页图在卡上 C:\AWWW\（RnnA / SnnX / AnnA.AWP，tools/make_pages.py），按需读一张、换页时释放；卡上没有就显示固件里的提示页。
@ 和 awww_view.s 的区别：真机代码区只读（2026-11-26 页表核实：0x51600000–0x55000000 只读），所以没有可写全局变量：
@   界面状态放在我们自己的视图对象里（堆上），文件路径在栈上拼，"正在选胶片"标志和"吞掉松开"标志在主记录空位里。
@ 去掉 V4D / V5D 的诊断记录；主记录里还留着诊断数据（+0x76 = 0xD4）就先整组清零——它和收藏、质感占用的空位重叠。
@ 关闭时记下"吞掉这次按键随后的松开 / 长按"：DISP → 0x37 / 0x38，OK → 0x33 / 0x34 / 0x35（真机每按一次都是按下 + 松开）。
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
    .include "awww_pages.inc"
    .include "awww_overlay.inc"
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
    .equ OBJ_SIZE,      0x120
    .equ PAGE_PTR,      0xF0            @ 卡上读来的页面 / HINT_PAGE / FAV_PAGE / 0
    .equ V_TAB,         0xF4
    .equ V_POS,         0xF8            @ 胶片显示位置 0..FILMS-1
    .equ V_ITEM,        0xFC            @ 质感页当前项目 0..TEX_ITEMS-1
    .equ V_ABOUT,       0x100           @ 关于页当前条目 0..2
    .equ HINT_PAGE,     1
    .equ FAV_PAGE,      2
    .equ TAB_FAV,       0
    .equ TAB_FILM,      1
    .equ TAB_TEX,       2
    .equ TAB_ABOUT,     3
    .equ FILMS,         35
    .equ TEX_ITEMS,     5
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
    .equ FAV_MAGIC_OFF, 0x37            @ 收藏：+0x1D/1E/1F/35/36 = 35 卷的星，+0x37 标志，+0x3D 校验
    .equ FAV_SUM_OFF,   0x3D
    .equ FAV_MAGIC,     0x5F
    .equ FAV_SALT,      0x6B
    .equ TEX_MAGIC_OFF, 0x63            @ 质感：+0x55/56/57/61/62 = 五项的档位，+0x63 标志，+0x69 校验
    .equ TEX_SUM_OFF,   0x69
    .equ TEX_MAGIC,     0x3E
    .equ TEX_SALT,      0x51
    .equ USER_REC_PTR,  0x55063F34      @ 主记录指针（同 film_tone.s）
    .equ TUNE_PARAM,    0x536DB7D8      @ 原厂：按色调定 R2Y 参数（标准色调把颗粒写 0）
    .equ NEED_DF_CONT,  0x535131C4      @ 原厂：是否跑 DIGITAL_FILTER 的第二条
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
    cmp     r0, #FAV_PAGE               @ 收藏空页：OK 关闭，其余不动
    bne     3f
    cmp     r5, #ACT_OK
    beq     98f
    b       99f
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

55: ldr     r0, [r4, #V_POS]            @ OK：选用这一卷（已经是当前这卷 = 取消），然后关闭
    bl      film_at
    mov     r7, r0
    bl      cur_film
    cmp     r0, r7
    bne     56f
    bl      deselect_film
    b       98f
56: mov     r0, r7
    bl      select_film
    b       98f

60: cmp     r5, #ACT_OK                 @ 质感页
    beq     98f
    ldr     r7, [r4, #V_ITEM]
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

70: cmp     r5, #ACT_OK                 @ 关于页
    beq     98f
    ldr     r7, [r4, #V_ABOUT]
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

@ cur_film() -> r0 = 当前组选中的胶片号 1..35 / 0。
@ 拟合胶片：当前组色调 = 标准且影子胶片号有效；理光正片 / 负片 / 高反差黑白：当前组色调就是原厂那个模式。
cur_film:
    push    {r4, lr}
    bl      user_rec
    subs    r4, r0, #0
    beq     8f
    ldrb    r0, [r4, #0x44]             @ 录像：不管
    cmp     r0, #0
    bne     8f
    ldrb    r1, [r4, #0x1C0]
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

@ select_film(r0 = 胶片号 1..35)：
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

@ fav_sum(r4 = 主记录) -> r0 = 五个字节异或 ^ FAV_SALT。只改 r0–r2、ip。
fav_sum:
    mov     r0, #FAV_SALT
    ldr     r1, =BASE + (fav_offs - blob_start)
    mov     r2, #5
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
    mov     r2, #5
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

@ tex_sum(r4 = 主记录) -> r0 = 五项档位异或 ^ TEX_SALT。只改 r0–r2、ip。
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
@ 质感出图：颗粒 + HDF 柔光（借原厂拍照后端的 DIGITAL_FILTER 工序，见 reports/texture-research.md）
@ 颗粒档位 = 拍摄属性 +0x795（0 关，1 强，2 中，3 弱）；清晰度 = +0x794（0..8 = -4..+4），HDF 用负清晰度近似。
@ 原厂 0x536DB7D8 对标准色调把颗粒写 0；0x535131C0 决定跑不跑 DIGITAL_FILTER，标准色调不看颗粒。

@ tex_fx() -> r0 = 原厂颗粒档位（0 = 不改），r1 = 清晰度档位（0xFF = 不改）。主记录直接读 [USER_REC]（拍照线程里不调用户设置函数）。
@ 录像、设置无效 → 都不改。只改 r0–r3、ip。
tex_fx:
    push    {r4, lr}
    ldr     r4, =USER_REC_PTR
    ldr     r4, [r4]
    cmp     r4, #0
    beq     8f
    ldrb    r0, [r4, #0x44]             @ 0 = 拍照
    cmp     r0, #0
    bne     8f
    bl      tex_valid
    cmp     r0, #0
    beq     8f
    ldrb    r0, [r4, #0x55]             @ 颗粒 0 关 / 1 弱 / 2 中 / 3 强
    ldrb    r1, [r4, #0x56]             @ HDF  0 关 / 1 弱 / 2 中 / 3 强
    cmp     r0, #4
    movhs   r0, #0
    cmp     r1, #4
    movhs   r1, #0
    ldr     r2, =BASE + (fx_grain - blob_start)
    ldrb    r0, [r2, r0]
    ldr     r2, =BASE + (fx_hdf - blob_start)
    ldrb    r1, [r2, r1]
    pop     {r4, pc}
8:  mov     r0, #0
    mov     r1, #0xFF
    pop     {r4, pc}

@ tex_tune_wrap(r0 = R2Y 参数块, r1 = info)：代替原厂 3 处 bl 0x536DB7D8；原函数跑完再按质感覆盖。
tex_tune_wrap:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    ldr     ip, =TUNE_PARAM
    blx     ip
    mov     r6, r0
    add     r3, r5, #0x8000
    ldrb    r2, [r3, #0x2AC]            @ 1 = 拍照
    cmp     r2, #0
    beq     8f
    ldr     r5, [r3, #0x2D0]
    add     r5, r5, #0x71000
    add     r5, r5, #0x248              @ 拍摄属性（同原函数的算法）
    bl      tex_fx
    add     r3, r4, #0x1F0
    cmp     r0, #0
    strbne  r0, [r5, #0x795]
    strhne  r0, [r3, #8]                @ R2Y 块 +0x1F8
    cmp     r1, #0xFF
    strbne  r1, [r5, #0x794]
    strhne  r1, [r3, #6]                @ R2Y 块 +0x1F6
8:  mov     r0, r6
    pop     {r4, r5, r6, pc}

@ 0x535131C0 第一条（ldrb r3,[r1,#0x77c]）改成 b tex_need_df。r0 = 请求配置（+0x24 = 跑 DIGITAL_FILTER），r1 = 属性。
tex_need_df:
    push    {r0, r1, r2, lr}
    bl      tex_fx
    cmp     r0, #0
    cmpeq   r1, #0xFF
    pop     {r0, r1, r2, lr}
    movne   r3, #1
    strbne  r3, [r0, #0x24]
    bxne    lr
    ldrb    r3, [r1, #0x77C]            @ 原指令
    ldr     pc, =NEED_DF_CONT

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

@ ov_blit(r0 = 第几块, r1 = 画布像素, r2 = 一行字节数)：整块不透明地画到它自己的位置（src/awww_overlay.bin）。
ov_blit:
    push    {r4, r5, r6, r7, r8, r9, r10, lr}
    cmp     r0, #OV_COUNT
    bhs     9f
    ldr     r4, =BASE + (ov_data - blob_start)
    add     r3, r4, #1024
    ldr     r3, [r3, r0, lsl #2]
    add     r3, r4, r3
    ldrh    r5, [r3]
    ldrh    r6, [r3, #2]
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

@ ov_page(r0 = 画布像素, r1 = 行字节数, r2 = 视图)：卡上的页画完之后盖的。
@ 所有页：四标签顶栏（当前标签亮）。胶片 / 收藏：再盖底栏和星；收藏：再盖页码。质感、关于用页面自己的底栏。
ov_page:
    push    {r4, r5, r6, r7, r8, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r6, r2
    ldr     r7, [r6, #V_TAB]
    cmp     r7, #TAB_ABOUT
    movhi   r7, #TAB_FILM
    ldr     r0, =BASE + (tab_ov - blob_start)
    ldrb    r0, [r0, r7]
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    cmp     r7, #TAB_TEX
    bhs     9f
    mov     r0, #OV_BOTTOM
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    ldr     r0, [r6, #V_POS]
    bl      film_at
    bl      fav_test
    cmp     r0, #0
    moveq   r0, #OV_STAR_OFF
    movne   r0, #OV_STAR_ON
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    cmp     r7, #TAB_FAV
    bne     9f
    ldr     r0, [r6, #V_POS]
    bl      fav_count
    mov     r8, r0
    mov     r0, r1
    mov     r1, #OV_DIG
    bl      ov_two
    mov     r0, r8
    mov     r1, #OV_DIG + 20
    bl      ov_two
9:  pop     {r4, r5, r6, r7, r8, pc}

@ ov_empty(r0 = 画布像素, r1 = 行字节数)：收藏空页
ov_empty:
    push    {r4, r5, r6, lr}
    mov     r4, r0
    mov     r5, r1
    mov     r0, #OV_TAB_FAV
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    mov     r0, #OV_FAV_EMPTY
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    mov     r0, #OV_BOT_EMPTY
    mov     r1, r4
    mov     r2, r5
    bl      ov_blit
    pop     {r4, r5, r6, pc}

    .ltorg

@ ---------------------------------------------------------------------------
@ 只读数据
film_order:                             @ 35 卷的显示顺序（胶片号），和 tools/film_order.py 一致
    .byte   1, 2, 31, 29, 30, 13, 12, 20, 28, 16, 19, 15, 5, 21, 6, 8
    .byte   11, 3, 35, 9, 4, 22, 23, 27, 17, 7, 26, 14, 10, 24, 25, 18
    .byte   32, 33, 34
fav_offs:
    .byte   0x1D, 0x1E, 0x1F, 0x35, 0x36
tex_offs:                               @ 颗粒、HDF 柔光、漏光、时间戳、画幅
    .byte   0x55, 0x56, 0x57, 0x61, 0x62
tex_levels:                             @ 每项几档（和卡上 S01A–D、S02A–D、S03A–C、S04A–C、S05A–H 对应）
    .byte   4, 4, 3, 3, 8
fx_grain:                               @ 颗粒 关/弱/中/强 → 原厂档位（1 最强）
    .byte   0, 3, 2, 1
fx_hdf:                                 @ HDF 关/弱/中/强 → 清晰度 -1/-2/-4（0xFF = 不改）
    .byte   0xFF, 3, 2, 0
tab_ov:
    .byte   OV_TAB_FAV, OV_TAB_FILM, OV_TAB_TEX, OV_TAB_ABOUT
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
    .incbin "awww_overlay.bin"
    .align 2
